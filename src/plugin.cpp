#include "vice.hpp"
#include "configuration.hpp"
#include <cwchar>
#include <iterator>

namespace fit {
static HMODULE self{};
static Workouts workouts{};
static Locator index{};
static Settings settings{};
static Player previous{};
static bool reported{}, synchronized[2]{};
static U64 nextWarn{}, started{};
static unsigned stable{};

static bool configuration() {
    wchar_t file[1024]{};
    const DWORD n = GetModuleFileNameW(self,file,static_cast<DWORD>(std::size(file)));
    wchar_t* name = n && n < std::size(file) ? std::wcsrchr(file,L'\\') : nullptr;
    if (!name || wcscpy_s(name+1,std::size(file)-static_cast<size_t>(name+1-file),L"TrainingPlus.ini")) {
        hook.log("TrainingPlus: could not locate TrainingPlus.ini next to the plugin. Stopping.");
        return false;
    }
    return loadSettings(file,settings,hook.log);
}
static void resetPlayer() {
    previous = {};
    stable = 0;
    synchronized[0] = synchronized[1] = false;
}
static DWORD update(Addr base, U64 now) {
    if (hook.build() != buildStamp || reinterpret_cast<Addr>(hook.image()) != base) {
        workouts.remove();
        return INFINITE;
    }
    Pair pair{};
    if (!index.poll(base,now,pair) || !pair.program.sharedCode()) {
        resetPlayer();
        if (!reported && now >= nextWarn) {
            hook.log("TrainingPlus: waiting for verified Jason and Lucia story records.");
            reported = true;
        }
        return index.offset || now < started + 2000 ? 0 : 250;
    }
    if (workouts.edits.committed && (workouts.program != pair.program ||
        workouts.shared != pair.program.sharedCode())) {
        workouts.remove();
        resetPlayer();
    }
    if (workouts.edits.committed && !workouts.edits.intact()) {
        // A save reload may put the unchanged stock scripts at the same
        // addresses. Only re-activate when the entire original matches.
        if (!workouts.checkOriginal(settings)) {
            workouts.remove();
            hook.log("TrainingPlus: another change detected. Stopping.");
            return INFINITE;
        }
        workouts = {};
        resetPlayer();
    }
    if (!workouts.edits.committed) {
        if (!workouts.install(pair.program,settings)) {
            char msg[152];
            std::snprintf(msg,sizeof(msg),"TrainingPlus: incompatible GameModes data at +%X. No changes.",workouts.failure);
            hook.log(msg);
            return INFINITE;
        }
        hook.log(settings.mode == Mode::keep ?
            (settings.closing ? "TrainingPlus: KeepProgress active, window closing warnings on." :
                                "TrainingPlus: KeepProgress active, window closing warnings off.") :
            "TrainingPlus: Maximum active, workout notices off.");
        if (hide(settings,3)) {
            char msg[152];
            std::snprintf(msg,sizeof(msg),
                "TrainingPlus: closing filter active at 4 sources, 2 card handlers and HUD queue after %llu ms.",
                GetTickCount64() - started);
            hook.log(msg);
        }
    }
    if (settings.mode == Mode::keep) return 600;
    const Player active = playing();
    if (active.ped.empty() || active != previous) {
        resetPlayer();
        previous = active;
        return 200;
    }
    if (stable < 2) { ++stable; return 200; }
    for (int who = 0; who < 2; ++who) {
        synchronized[who] = maximize(base,index,pair,active,who,!synchronized[who]);
    }
    if ((!synchronized[0] || !synchronized[1]) && now >= nextWarn) {
        hook.log("TrainingPlus: waiting for character attributes or stats. Will retry.");
        nextWarn = now + 30000;
    }
    return 350;
}
static DWORD tick(Addr image) {
    __try { return update(image,GetTickCount64()); }
    __except (EXCEPTION_EXECUTE_HANDLER) {
        workouts.remove();
        hook.log("TrainingPlus: unexpected VM state. Stopping.");
        return INFINITE;
    }
}
static void mainScript() {
    bool run = configuration();
    const Addr image = reinterpret_cast<Addr>(hook.image());
    if (run && (hook.build() != buildStamp || !gameImage(image))) {
        hook.log("TrainingPlus: only GTA VI 1.0.2.1 (1794606036) is supported.");
        run = false;
    }
    if (run && settings.mode == Mode::maximum && !native::supported()) {
        hook.log("TrainingPlus: required ViceHook natives unavailable. Stopping.");
        run = false;
    }
    started = GetTickCount64();
    nextWarn = started + 12000;
    if (run) hook.log("TrainingPlus 1.0: verified build 1794606036, waiting for Story Mode.");
    for (;;) {
        const DWORD delay = run ? tick(image) : INFINITE;
        if (delay == INFINITE) run = false;
        hook.wait(run ? delay : 5000);
    }
}
} // namespace fit

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID terminating) {
    if (reason == DLL_PROCESS_ATTACH) {
        if (!fit::hook.bind()) return FALSE;
        fit::self = module;
        fit::hook.reg(module,fit::mainScript);
    } else if (reason == DLL_PROCESS_DETACH && !terminating && fit::hook.unreg) {
        fit::hook.unreg(module);
        fit::workouts.remove();
    }
    return TRUE;
}
