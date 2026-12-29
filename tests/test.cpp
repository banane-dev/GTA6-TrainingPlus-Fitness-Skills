#include "vice.hpp"
#include "configuration.hpp"
#include <array>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>

namespace {
using namespace fit;
int checks;
void check(bool good,int line) {
    ++checks;
    if (!good) { std::fprintf(stderr,"Test failed at line %d\n",line); std::exit(1); }
}
#define REQUIRE(x) check((x),__LINE__)

std::string configMessage;
void capture(const char* line) { configMessage = line; }

void configuration() {
    namespace fs = std::filesystem;
    const auto directory = fs::absolute("build");
    const Settings quiet{}, keep{Mode::keep,true}, max{Mode::maximum,false};
    REQUIRE(quiet.mode == Mode::keep && !quiet.closing);
    auto verify = [&](const char* contents, Settings expected, const char* error = nullptr) {
        wchar_t file[MAX_PATH]{};
        REQUIRE(GetTempFileNameW(directory.c_str(),L"tpi",0,file) != 0);
        const fs::path path(file);
        if (contents) {
            std::ofstream ini(path,std::ios::binary);
            ini << contents;
            REQUIRE(ini.good());
        } else {
            REQUIRE(fs::remove(path));
        }
        configMessage.clear();
        Settings result{Mode::maximum,false};
        const bool ok = loadSettings(file,result,capture);
        REQUIRE(ok == (error == nullptr));
        if (error) {
            REQUIRE(configMessage.find(error) != std::string::npos);
            REQUIRE(result.mode == Mode::maximum && !result.closing);
        } else {
            REQUIRE(configMessage.empty());
            REQUIRE(result.mode == expected.mode && result.closing == expected.closing);
        }
        std::ifstream saved(path,std::ios::binary);
        const std::string data{std::istreambuf_iterator<char>(saved),{}};
        REQUIRE(data == (contents ? contents : defaultIni));
        saved.close();
        REQUIRE(fs::remove(path));
    };
    verify(nullptr,quiet);
    verify(defaultIni,quiet);
    verify("[Training]\nMode=KeepProgress\n",quiet);
    verify("[Training]\nMode=KeepProgress\nShowWindowClosingWarning=1\n",keep);
    verify("[Training]\nMode=Maximum\nShowWindowClosingWarning=1\n",{Mode::maximum,true});
    verify("[Training]\nMode=KeepProgress\nShowWindowClosingWarning=0\n",quiet);
    verify("[Training]\nMode=Maximum\n",max);
    verify("[training]\nmode=maximum\nshowwindowclosingwarning=0\n",{Mode::maximum,false});
    verify("[Training]\nModus=Behalten\nFensterSchliesstMelden=0\n",quiet);
    verify("[Training]\nModus=Maximum\nFensterSchliesstMelden=1\n",{Mode::maximum,true});
    verify("[Training]\nModus=Maximum\nMode=KeepProgress\nFensterSchliesstMelden=1\nShowWindowClosingWarning=0\n",quiet);
    verify("[Training]\nMode=Maximum\nModus=Behalten\nShowWindowClosingWarning=1\nFensterSchliesstMelden=0\n",{Mode::maximum,true});
    verify("[Training]\nMode=KeepProgress\nFensterSchliesstMelden=0\n",quiet);
    verify("[Training]\nMode=Wrong\nModus=Maximum\n",keep,"Mode");
    verify("[Training]\nMode=Maximum\nShowWindowClosingWarning=2\n",keep,"ShowWindowClosingWarning");
    verify("[Training]\nShowWindowClosingWarning=1\n",keep,"Mode");
}

void events() {
    const Settings keep{Mode::keep,true}, quiet{}, all{Mode::maximum,true};
    for (int i = -1; i < 32; ++i) {
        const bool loss = i == 2 || i == 12 || i == 22 || i == 23;
        const bool workout = (i >= 0 && i < 8) || (i >= 10 && i < 24) || i == 26;
        REQUIRE(hide(keep,i) == loss);
        REQUIRE(hide(quiet,i) == (loss || i == 3 || i == 13));
        REQUIRE(hide(all,i) == workout);
    }
    // Both timer handlers have the same relative control flow. Check the
    // landing addresses independently against the two function listings.
    REQUIRE(0x25646e + 2 + branch26.displacement == 0x25648a);
    REQUIRE(0x25649c + 2 + branch641.displacement == 0x25671f);
    REQUIRE(0x25676e + 2 + branch26.displacement == 0x25678a);
    REQUIRE(0x25679c + 2 + branch530.displacement == 0x2569b0);
    REQUIRE(0x256c55 + 2 + branch124.displacement == 0x256cd3);
    REQUIRE(0x26469f + 2 + branch26.displacement == 0x2646bb);
    REQUIRE(0x2646cd + 2 + branch641.displacement == 0x264950);
    REQUIRE(0x26499f + 2 + branch26.displacement == 0x2649bb);
    REQUIRE(0x2649cd + 2 + branch530.displacement == 0x264be1);
    REQUIRE(0x264e86 + 2 + branch124.displacement == 0x264f04);
    REQUIRE(0x2d944d + 2 + 8 == 0x2d9457);
    REQUIRE(branch641.source.size == 6 && branch530.source.size == 6);
    REQUIRE(branch26.source.size == 3 && branch124.source.size == 3);
}
void closingFilters() {
    // Both character scripts call the same two kinds of workout warning.
    // Preserve the owner on the stack, then set the normal one-shot flag.
    constexpr U32 starts[]{0x1f8923,0x1f8f3a,0x223b06,0x22411d};
    constexpr U32 resume[]{0x1f893a,0x1f8f51,0x223b1d,0x224134};
    for (unsigned i = 0; i < std::size(starts); ++i) {
        REQUIRE(closingSenders[i].offset + 16 == starts[i]);
        REQUIRE(starts[i] + 2 + branch21.displacement == resume[i]);
        REQUIRE(starts[i] + 5 + branch18.displacement == resume[i]);
        REQUIRE(resume[i] + 7 == closingSenders[i].offset + closingSenders[i].size);
    }
    REQUIRE(closingCards[0].offset == 0x2da362 && closingCards[1].offset == 0x2da474);
    REQUIRE(3*done.source.size == 6);
    REQUIRE(cardKey.source.size + closingKey.source.size + showOther.source.size +
            nextCard.source.size == 0x2c0fa7 - 0x2c0f95);
    REQUIRE(0x2c0f9e + 2 + showOther.displacement == 0x2c0fac);
    REQUIRE(0x2c0fa4 + 2 + nextCard.displacement == 0x2c0f4c);
    REQUIRE(cardSlots.source.size == 4);
    for (const Settings cfg : {Settings{},Settings{Mode::keep,true},Settings{Mode::maximum,true},Settings{Mode::maximum,false}}) {
        const bool quiet = cfg.mode == Mode::maximum || !cfg.closing;
        REQUIRE(hide(cfg,3) == quiet && hide(cfg,13) == quiet);
        REQUIRE(hide(cfg,6) == (cfg.mode == Mode::maximum));
        REQUIRE(hide(cfg,16) == (cfg.mode == Mode::maximum));
        unsigned required = 14 + (cfg.mode == Mode::maximum ? 13 : 5);
        if (quiet) required += 15;
        for (int i=0; i<27; ++i) if (hide(cfg,i)) ++required;
        REQUIRE(required <= Transaction::capacity);
    }
    // Use no game data. With no valid map even an early empty scan must
    // finish in the first tick. Later retries must stay bounded.
    constexpr Addr bytes = 14*1024*1024;
    void* pool = VirtualAlloc(nullptr,bytes,MEM_COMMIT | MEM_RESERVE,PAGE_READWRITE);
    REQUIRE(pool != nullptr);
    std::array<Addr,8> image{};
    image[0] = reinterpret_cast<Addr>(pool);
    image[7] = bytes;
    const Addr base = reinterpret_cast<Addr>(image.data()) - 0xabce178;
    Locator locator{};
    Pair pair{};
    REQUIRE(!locator.poll(base,1,pair));
    REQUIRE(locator.arena.size == bytes && !locator.initial && !locator.bound && !locator.offset);
    REQUIRE(!locator.poll(base,2,pair) && locator.offset == 1024*1024);
    REQUIRE(VirtualFree(pool,0,MEM_RELEASE) != 0);
    REQUIRE(!locator.poll(base,3,pair) && !locator.arena.start);
}
void transactions() {
    auto* bytes = static_cast<U32*>(VirtualAlloc(nullptr,4096,MEM_COMMIT | MEM_RESERVE,PAGE_READWRITE));
    REQUIRE(bytes != nullptr);
    bytes[0] = 3; bytes[1] = 5; bytes[2] = 42;
    const Addr a = reinterpret_cast<Addr>(bytes);
    const U32 value = 99;
    Transaction edits{};
    REQUIRE(!edits.add(0,&value,4));
    REQUIRE(edits.add(a,&value,4));
    REQUIRE(!edits.add(a+2,&value,4));
    REQUIRE(edits.add(a+4,&value,4));
    bytes[1] = 4;
    REQUIRE(!edits.commit());
    REQUIRE(bytes[0] == 3 && bytes[1] == 4 && bytes[2] == 42);
    bytes[1] = 5;
    REQUIRE(edits.commit() && edits.intact());
    REQUIRE(bytes[0] == 99 && bytes[1] == 99 && bytes[2] == 42);
    REQUIRE(edits.undo());
    REQUIRE(bytes[0] == 3 && bytes[1] == 5 && bytes[2] == 42);
    REQUIRE(edits.commit());
    bytes[0] = 100;
    REQUIRE(!edits.intact());
    REQUIRE(!edits.undo());
    REQUIRE(bytes[0] == 100 && bytes[1] == 5 && bytes[2] == 42);
    REQUIRE(VirtualFree(bytes,0,MEM_RELEASE) != 0);
    REQUIRE(!dataPages(a,4));
    REQUIRE(!gameImage(0));
    REQUIRE(!Program{}.valid());
}

int attrs[3], refuse;
U64 fakeId, fakeArgs[4], fakeResult;
int arity;
void bindFakeRanks() {
    hook.start = [](U64 fn) { fakeId = fn; arity = 0; };
    hook.push = [](U64 x) { if (arity < 4) fakeArgs[arity++] = x; };
    hook.call = []() -> U64* {
        if (fakeId == native::charId) fakeResult = 1;
        else {
            const int which = static_cast<int>(fakeArgs[1])-29;
            if (which < 0 || which >= 3 || fakeArgs[0] != 1) std::abort();
            if (fakeId == native::setRank && which != refuse) attrs[which] = static_cast<int>(fakeArgs[2]);
            if (fakeId != native::setRank && fakeId != native::getRank) std::abort();
            fakeResult = attrs[which];
        }
        return &fakeResult;
    };
}
void levels() {
    bindFakeRanks();
    refuse = -1;
    for (int who = 0; who < 2; ++who) {
        const int cap = who ? 4 : 3;
        REQUIRE(lastStrength(who) == cap);
        for (int i = 0; i <= cap; ++i) for (int j = 0; j <= 3; ++j) for (int k = 0; k <= 3; ++k) {
            Record r{}; r.hash = character[who]; r.strength = i; r.cardio = j; r.focus = k;
            r.strengthWorkouts = 2; r.cardioWorkouts = 3; r.focusPoints = 32;
            REQUIRE(r.ok(who) && !r.ok(1-who));
            attrs[0] = 40; attrs[1] = 100 + (i > 3 ? 30 : i * 10); attrs[2] = 85 + j * 10;
            Ranks delta{};
            REQUIRE(delta.prepare(who,r) && delta.apply());
            REQUIRE(attrs[0] == 100 && attrs[1] == 130 && attrs[2] == 115);
            r.strength = cap; r.cardio = 3; r.focus = 3;
            REQUIRE(delta.prepare(who,r) && delta.apply());
            REQUIRE(attrs[1] == 130 && attrs[2] == 115);
            r.strength = cap + 1; REQUIRE(!r.ok(who));
            r.strength = cap; r.cardioWorkouts = 4; REQUIRE(!r.ok(who));
            r.cardioWorkouts = 3; r.focusPoints = -1; REQUIRE(!r.ok(who));
        }
        for (int weight = 0; weight <= 3; ++weight)
            REQUIRE(shape(who,weight) == (who ? 16 : 12+weight));
    }
    attrs[0] = 60; attrs[1] = 100; attrs[2] = 100;
    Ranks bad{};
    refuse = 2;
    REQUIRE(bad.prepare(0,Record{}) && !bad.apply());
    REQUIRE(attrs[0] == 60 && attrs[1] == 100 && attrs[2] == 100);
    attrs[1] = 0; REQUIRE(!bad.prepare(0,Record{}));
    attrs[1] = 995; REQUIRE(!bad.prepare(0,Record{}));
}
}
int main() {
    configuration();
    events();
    closingFilters();
    transactions();
    levels();
    std::printf("TrainingPlus: %d offline checks passed.\n",checks);
}
