#pragma once
#include "workouts.hpp"
#include <cstdio>

namespace fit {
// Small subset shared by ViceHook 0.3.4 (MangoMenu) and the public SDK.
// Resolve only existing exports. Never load a second copy of the hook.
struct Hook {
    void (*reg)(HMODULE,void(*)()){};
    void (*unreg)(HMODULE){};
    void (*wait)(DWORD){};
    void (*log)(const char*){};
    U32 (*build)(){};
    void* (*image)(){};
    BOOL (*exists)(U64){};
    void (*start)(U64){};
    void (*push)(U64){};
    U64* (*call)(){};
    template<class T> static bool load(HMODULE dll, const char* name, T& out) {
        const auto fn = GetProcAddress(dll,name);
        static_assert(sizeof(out) == sizeof(fn));
        std::memcpy(&out,&fn,sizeof(fn));
        return out != nullptr;
    }
    bool bind() {
        HMODULE dll = GetModuleHandleW(L"ViceHook.dll");
        return dll && load(dll,"scriptRegister",reg) && load(dll,"scriptUnregister",unreg) &&
            load(dll,"scriptWait",wait) && load(dll,"logLine",log) &&
            load(dll,"getGameVersion",build) && load(dll,"getGameBase",image) &&
            load(dll,"nativeExists",exists) && load(dll,"nativeInit",start) &&
            load(dll,"nativePush64",push) && load(dll,"nativeCall",call);
    }
    template<class R=int, class... A> R invoke(U64 id, A... args) const {
        start(id);
        (push(static_cast<U64>(args)), ...);
        const U64* cells = call();
        R result{};
        if (cells) std::memcpy(&result,cells,sizeof(result));
        return result;
    }
    template<class... A> void set(U64 id, A... args) const {
        start(id);
        (push(static_cast<U64>(args)), ...);
        call();
    }
};
inline Hook hook;

struct Ped {
    U64 a{}, b{};
    bool empty() const { return !(a | b); }
    bool operator==(const Ped&) const = default;
};
static_assert(sizeof(Ped) == 16);
namespace native {
constexpr U64 switching = 0xad6886e212df34e0, black = 0x20d007b80ab8d37f;
constexpr U64 pedId = 0x6471f11ff69d8a77, entityExists = 0xd1f0e9882bd42914;
constexpr U64 playerIndex = 0x26a8372bb81c7a4f, playerHash = 0x6bb683fc651cce47;
constexpr U64 charId = 0x0cde8acb5d22736d, getRank = 0x5bea2e0b99571f5a, setRank = 0xc9441974e6fa0bd7;
constexpr U64 getPedRank = 0xd6fbf21f5b371dc1, setPedRank = 0xa2b82b1aa25ed1fd;
constexpr U64 statValid = 0xe368bc003b701e68, statRead = 0x37fd10c1898043d5, statWrite = 0x6a19a1115b220a20;
inline bool supported() {
    constexpr U64 required[] = {switching,black,pedId,entityExists,playerIndex,playerHash,
        charId,getRank,setRank,getPedRank,setPedRank,statValid,statRead,statWrite};
    for (U64 n : required) if (!hook.exists(n)) return false;
    return true;
}
} // namespace native

struct Player {
    Ped ped{};
    U32 hash{};
    bool operator==(const Player&) const = default;
};
inline Player playing() {
    if (hook.invoke(native::switching) || hook.invoke(native::black)) return {};
    const Ped p = hook.invoke<Ped>(native::pedId);
    if (p.empty() || !hook.invoke(native::entityExists,p.a,p.b)) return {};
    const int idx = hook.invoke(native::playerIndex);
    if (idx < 0) return {};
    const auto key = hook.invoke<U32>(native::playerHash,idx);
    return key == character[0] || key == character[1] ? Player{p,key} : Player{};
}

constexpr int reward(int from) { return from < 3 ? (3-from)*10 : 0; }
constexpr int shape(int who,int weight) { return who == 1 ? 16 : 12 + weight; }
inline bool synchronizeStats(int who, const int (&target)[3]) {
    constexpr U32 skills[] = {0xba36579a,0x151fa137,0xe391e9e5};
    bool ok = true;
    for (int j = 0; j < 3; ++j) {
        alignas(16) U32 field[4] = {0x29bf0dee, skills[j], scope[who], 0xffffffffu};
        alignas(16) U64 value[2]{};
        const auto key = reinterpret_cast<Addr>(field);
        if (!hook.invoke(native::statValid,key) ||
            !hook.invoke(native::statRead,key,reinterpret_cast<Addr>(value))) { ok = false; continue; }
        if (static_cast<int>(value[0]) != target[j] && !hook.invoke(native::statWrite,key,target[j])) ok = false;
    }
    return ok;
}

struct Ranks {
    int id{-1}, before[3]{}, after[3]{};
    bool prepare(int who, const Record& r) {
        id = hook.invoke(native::charId,character[who]);
        if (id < 0) return false;
        for (int j = 0; j < 3; ++j) before[j] = hook.invoke(native::getRank,id,29+j);
        after[0] = 100;
        if (before[0] < 0 || before[0] > 100 || before[1] <= 0 || before[1] > 1000 ||
            before[2] <= 0 || before[2] > 1000) return false;
        // Only regular level transitions grant a rank. The fifth strength
        // stage is a separate body shape, never another +10 health.
        after[1] = before[1] + reward(r.strength);
        after[2] = before[2] + reward(r.cardio);
        return after[1] <= 1000 && after[2] <= 1000;
    }
    bool apply() const {
        int j = 0;
        for (; j < 3; ++j) {
            if (before[j] == after[j]) continue;
            if (hook.invoke(native::getRank,id,29+j) != before[j]) break;
            hook.set(native::setRank,id,29+j,after[j]);
            if (hook.invoke(native::getRank,id,29+j) != after[j]) break;
        }
        if (j == 3) return true;
        while (j-- > 0) {
            if (before[j] != after[j] && hook.invoke(native::getRank,id,29+j) == after[j])
                hook.set(native::setRank,id,29+j,before[j]);
        }
        return false;
    }
    void spawned(Ped ped) const {
        for (int j = 0; j < 3; ++j) {
            const int actual = hook.invoke(native::getPedRank,ped.a,ped.b,29+j);
            if (actual == before[j] && actual != after[j])
                hook.set(native::setPedRank,ped.a,ped.b,29+j,after[j]);
        }
    }
};

inline bool maximize(Addr image, const Locator& index, const Pair& pair, Player active, int who, bool first) {
    const auto& lead = pair.lead[who];
    const auto& r = lead.values;
    const int target[3] = {lastStrength(who),3,3};
    const int old[3] = {r.strength,r.cardio,r.focus};
    const int body = shape(who,r.weight);
    const bool change = std::memcmp(old,target,sizeof(old)) != 0;
    if (!change && !first) return true;
    Ranks ranks{};
    if (change) {
        if (!ranks.prepare(who,r)) return false;
        // Differential updates, no cached high-water mark, no cross-save
        // transfer. Leave points, rep counts, diet, clocks and health alone.
        Transaction update{};
        constexpr U32 offsets[] = {offsetof(Record,strength),offsetof(Record,cardio),offsetof(Record,focus)};
        for (int j = 0; j < 3; ++j)
            if (old[j] != target[j] && !update.add(lead.record+offsets[j], &target[j], 4)) return false;
        if (r.strength != target[0] && body != r.body && !update.add(lead.record+4,&body,4)) return false;
        Pair fresh{};
        if (playing() != active || Arena::current(image) != index.arena ||
            !resolve(index.arena,index.bound,fresh) || fresh.program != pair.program ||
            fresh.lead[who].owner != lead.owner || fresh.lead[who].record != lead.record ||
            std::memcmp(&fresh.lead[who].values,&r,sizeof(r)) || !update.commit()) return false;
        if (!ranks.apply()) {
            update.undo();
            return false;
        }
        if (character[who] == active.hash) ranks.spawned(active.ped);
        char line[160];
        std::snprintf(line,sizeof(line),"TrainingPlus: %s %d/%d/%d -> %d/4/4 (health +%d, stamina +%d)",
            names[who],r.strength+1,r.cardio+1,r.focus+1,target[0]+1,reward(r.strength),reward(r.cardio));
        hook.log(line);
    }
    return synchronizeStats(who,target);
}
} // namespace fit
