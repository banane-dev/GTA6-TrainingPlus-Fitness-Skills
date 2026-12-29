#pragma once
#include "story.hpp"

namespace fit {
// GameModes 17CA1D94, Xbox Series 1.0.2.1. Checksums cover the original
// instruction boundaries, guard conditions, destinations and event tables.
// The ASI contains no game program. All operations run on the script fiber.
struct Check { U32 offset, size; U64 digest; };
inline U64 checksum(const Byte* bytes, size_t n) {
    U64 h = 0xcbf29ce484222325ULL;
    for (size_t i = 0; i < n; ++i) h = (h ^ bytes[i]) * 0x100000001b3ULL;
    return h;
}
inline bool matches(Addr base, const Check& c) {
    Byte bytes[160];
    return c.size <= sizeof(bytes) && readBytes(base+c.offset, bytes, c.size) &&
           checksum(bytes, c.size) == c.digest;
}
inline constexpr Check workoutSites[] = {
    {0x25644d,0x74,0x4d459fcc6b1b0ec8ULL}, {0x25671f,0x97,0x254fbd7cffe17464ULL},
    {0x2569b0,0x3e,0x4e99d0f4abd280bbULL}, {0x256b14,0x32,0xe7a503b1fd4de7c5ULL},
    {0x256c18,0x70,0x7abd6b9c0d44fa68ULL}, {0x256cbb,0x21,0x31ce046a9ba8c9e6ULL},
    {0x26467e,0x74,0x2940d0902ac963f0ULL}, {0x264950,0x97,0x3ebdb66ca051f0ccULL},
    {0x264be1,0x3e,0x70bf96dbcbcad19aULL}, {0x264d45,0x32,0x996051a2a5db7c31ULL},
    {0x264e49,0x70,0xb09f2928d52faaf0ULL}, {0x264eec,0x21,0x181bb91f44b298fbULL},
    {0x2d9442,0x20,0x9d67dadb786d586aULL}, {0x2d9859,0x20,0xb7c4e6741c62df7aULL},
    {0x2d9d00,0x20,0x34acc67a5705c081ULL}, {0x2da183,0x20,0xc1403cc8b9bd4163ULL}
};
inline constexpr Check partnerSites[] = {
    {0x1f7514,0x67,0x7860f3fb6a0bdb5bULL}, {0x1f7600,0x67,0x7d74966c39048418ULL},
    {0x2226f7,0x67,0x7860f3fb6a0bdb5bULL}, {0x2227e3,0x67,0x7d74966c39048418ULL},
    {0x0bd743,0x65,0x4afa0c0139fcd1b9ULL}, {0x12785d,0x65,0x4afa0c0139fcd1b9ULL}
};
inline constexpr Check tables[] = {
    {0x34e4c,44,0xe55b4d7b31f0e9ffULL}, {0x34f0c,44,0xe55b4d7b31f0e9ffULL},
    {0x354d4,108,0xe5b65ae787ee4262ULL}
};
// In each character's timer update, two separate helpers emit the closing
// warning when 25% of the window remains. Each checksum includes the test,
// event ID, notification call, flag update and return.
inline constexpr Check closingSenders[] = {
    {0x1f8913,0x2e,0xe454fa62bcfcb1dbULL}, {0x1f8f2a,0x2e,0x95e73f7405700036ULL},
    {0x223af6,0x2e,0x234d4365ea75622dULL}, {0x22410d,0x2e,0xe38c678f58839b50ULL}
};
inline constexpr Check closingCards[] = {
    {0x2da362,0x38,0x9b94c85c9de9dcfcULL}, {0x2da474,0x38,0x93b701434849ae31ULL}
};
inline constexpr Check cardQueue{0x2c0f34,0x98,0xee78bfb09ec6eb34ULL};
inline constexpr Check tipSites[] = {
    {0x221f4,0x2c,0x46f0273d5a138567ULL},  // recurring workout-window advice
    {0x22104,0x2c,0x767acf1d68d2211bULL},  // Fitness app and training
    {0x229a2,0x2c,0x58fcee7acf54818dULL},  // focus exercise
    {0x600860,0x2d,0x77b65b17d7fb3913ULL}  // cardio exercise
};
// Single VM primitives already present in this build. Resolve and verify
// them in the user's own script. Offsets are relative to the 2-byte opcode.
struct Instruction { Check source; int displacement; };
inline constexpr Instruction branch18  {{0x0b5729,3,0x2b7356192bae6e28ULL},18};
inline constexpr Instruction branch21  {{0x0b5f29,3,0x2b7389192baec4d1ULL},21};
inline constexpr Instruction branch25  {{0x11dc66,3,0x2b741d192bafc04dULL},25};
inline constexpr Instruction branch26  {{0x11d0a9,3,0x2b737e192baeb220ULL},26};
inline constexpr Instruction branch28  {{0x11c964,3,0x2b734c192bae5d2aULL},28};
inline constexpr Instruction branch29  {{0x12f7f2,3,0x2b7371192bae9c09ULL},29};
inline constexpr Instruction branch641 {{0x0c45d7,6,0xe85f07d7b02ebfd9ULL},641};
inline constexpr Instruction branch530 {{0x26183d,6,0xad4c2a48513fe2beULL},530};
inline constexpr Instruction branch124 {{0x11dd4f,3,0x2b73ec192baf6d0aULL},124};
inline constexpr Instruction branch85  {{0x120c73,3,0x2b73c9192baf3191ULL},85};
inline constexpr Instruction branch88  {{0x125f54,3,0x2b73b8192baf14aeULL},88};
inline constexpr Instruction three     {{0x256b29,2,0x0a0de807b67ef9a1ULL},0};
inline constexpr Instruction done      {{0x2d9457,2,0x09424607b5d232f7ULL},0};
inline constexpr Instruction cardKey   {{0x1e7e57,3,0x05d69c1c7c56adbfULL},0}; // local15, first slot
inline constexpr Instruction closingKey{{0x2da38c,6,0x446047bdd219f3c7ULL},0}; // 0x132EAB30
inline constexpr Instruction showOther {{0x23192e,6,0xcf51073215e4c534ULL},12}; // jne_i32
inline constexpr Instruction nextCard  {{0x100830,3,0x2b737a192baeab54ULL},-90};
inline constexpr Instruction cardSlots {{0x2c0f73,4,0x35b95e9d7760ff79ULL},0}; // local15..28

inline constexpr bool hide(Settings cfg, int event) {
    // Body fat and weight changes (8/9) and the separate tired and hungry
    // messages (24/25) are unrelated to workouts. 26 is a gains advisory.
    if (event < 0 || event > 26 || event == 8 || event == 9 || event == 24 || event == 25) return false;
    if (cfg.mode == Mode::maximum) return true;
    if (event == 3 || event == 13) return !cfg.closing;
    return event == 2 || event == 12 || event == 22 || event == 23;
}

struct Change {
    Addr address{};
    Byte before[8]{}, after[8]{};
    U32 size{};
    bool containsNew() const {
        Byte current[8];
        return readBytes(address,current,size) && !std::memcmp(current,after,size);
    }
};
struct Transaction {
    static constexpr unsigned capacity = 72;
    Change items[capacity]{};
    unsigned count{}, committed{};
    bool add(Addr address, const void* replacement, U32 size) {
        if (count >= capacity || !size || size > 8 || committed || !dataPages(address, size)) return false;
        for (unsigned i = 0; i < count; ++i)
            if (address < items[i].address + items[i].size && items[i].address < address + size) return false;
        auto& item = items[count];
        if (!readBytes(address, item.before, size)) return false;
        item.address = address;
        item.size = size;
        std::memcpy(item.after, replacement, size);
        ++count;
        return true;
    }
    bool intact() const {
        if (!count || committed != count) return false;
        for (unsigned i = 0; i < count; ++i) if (!items[i].containsNew()) return false;
        return true;
    }
    bool undo() {
        bool ok = true;
        while (committed) {
            const auto& edit = items[--committed];
            // Never undo a subsequent change made by somebody else.
            if (!exchange(edit.address,edit.after,edit.before,edit.size)) ok = false;
        }
        return ok;
    }
    bool commit() {
        if (committed || !count) return false;
        while (committed < count) {
            const auto& edit = items[committed];
            if (!exchange(edit.address,edit.before,edit.after,edit.size)) {
                undo();
                return false;
            }
            ++committed;
        }
        if (intact()) return true;
        undo();
        return false;
    }
};

struct Workouts {
    Program program{};
    Addr shared{};
    Transaction edits{};
    U32 failure{};
    bool instruction(U32 at, const Instruction& op, U32 to = 0, unsigned times = 1, bool inShared = false) {
        failure = at;
        if (op.displacement && static_cast<int64_t>(at) + 2 + op.displacement != to) return false;
        Byte bytes[8]{};
        const auto n = op.source.size;
        if (!n || !times || times > sizeof(bytes)/n ||
            !readBytes(program.code + op.source.offset, bytes, n) ||
            checksum(bytes, n) != op.source.digest) return false;
        for (unsigned i = 1; i < times; ++i) std::memcpy(bytes+i*n, bytes, n);
        return edits.add((inShared ? shared : program.code) + at, bytes, n*times);
    }
    // The rotating help list is separate from workout events. Skip just the
    // selected list additions. Both sides are immediately after a list dup.
    // Two short branches fill the original 6-byte instruction exactly.
    bool skipTip(U32 from, U32 to, const Instruction& first, const Instruction& padding) {
        return instruction(from,first,to,1,true) && instruction(from+3,padding,to,1,true);
    }
    bool tips(Settings cfg) {
        if (!skipTip(0x221fc,0x2221a,branch28,branch25)) return false;
        if (cfg.mode == Mode::keep) return true;
        return skipTip(0x2210c,0x2212a,branch28,branch25) &&
               skipTip(0x600868,0x600887,branch29,branch26) &&
               instruction(0x229b3,done,0,1,true);
    }
    bool timers(U32 delta) {
        // Keep the mission/suspension checks. Expiry still removes the old
        // timer, clears its warning flag and schedules the real next window.
        // Jump over the point-history clear and the decrement/penalty only.
        // All branch endpoints are existing, empty-stack block boundaries.
        return instruction(0x25646e + delta, branch26, 0x25648a + delta) &&
               instruction(0x25649c + delta, branch641, 0x25671f + delta) &&
               instruction(0x25676e + delta, branch26, 0x25678a + delta) &&
               instruction(0x25679c + delta, branch530, 0x2569b0 + delta) &&
               // Partial strength workout: consume event 5, keep its points.
               instruction(0x256c55 + delta, branch124, 0x256cd3 + delta) &&
               // The cap on recovery must keep 3 completed workouts at 3.
               // The game's normal promotion and counter rollover stay intact.
               instruction(0x256b37 + delta, three) && instruction(0x256c3b + delta, three);
    }
    bool closingWarnings(Settings cfg) {
        if (!hide(cfg,3)) return true;
        for (const auto& site : closingSenders) {
            // The owner is already on the stack. Skip the event call and
            // its discarded result, keeping that owner for the original
            // push 1 / store_u8. The next window resets the flag normally.
            const U32 event = site.offset + 0x10;
            const U32 flag = event + 0x17;
            if (!instruction(event,branch21,flag) || !instruction(event+3,branch18,flag)) return false;
        }
        // A delayed fitness callback can already be waiting on load. Stop
        // just its two closing cases before the card is built. Keep the
        // normal table filter and leave the opening cases (6,16) alone.
        for (const auto& site : closingCards)
            if (!instruction(site.offset,done,0,3)) return false;
        // A card built before the first script tick can already be in the
        // HUD queue. The original heap pop has just completed. Compare the
        // first field of its 14-slot copy to the exact closing label. On a
        // match, recheck the count and suspension guard before another pop.
        // Other cards go straight to the original display call with the
        // same 14 slots, without the redundant local15 -> local0 copy.
        return instruction(0x2c0f95,cardKey) &&
               instruction(0x2c0f98,closingKey) &&
               instruction(0x2c0f9e,showOther,0x2c0fac) &&
               instruction(0x2c0fa4,nextCard,0x2c0f4c) &&
               instruction(0x2c0fae,cardSlots);
    }
    bool notifications(Settings cfg) {
        if (!closingWarnings(cfg)) return false;
        // Only this 27-way Fitness UI dispatch. Its default is a plain return.
        constexpr U32 silent = 0x2d9457 - (0x2d944d + 2);
        for (int i = 0; i < 27; ++i) {
            if (!hide(cfg,i)) continue;
            failure = 0x354d4 + 4*i;
            if (!edits.add(program.data+failure,&silent,sizeof(silent))) return false;
        }
        if (cfg.mode == Mode::keep) {
            // Events 1/11/19 mean BOTH promotion and demotion. Only their
            // negative arm returns early. Leave every positive message alone.
            return instruction(0x2d986d,done,0,3) && instruction(0x2d9d14,done,0,3) &&
                   instruction(0x2da197,done,0,3);
        }
        // Joint workouts have separate partner-completion toasts, outside
        // the Fitness dispatcher. Skip only the toast, after any training.
        return instruction(0x1f751f,branch88,0x1f7579) && instruction(0x1f760b,branch88,0x1f7665) &&
               instruction(0x222702,branch88,0x22275c) && instruction(0x2227ee,branch88,0x222848) &&
               instruction(0x0bd74e,branch85,0x0bd7a5) && instruction(0x127868,branch85,0x1278bf);
    }
    bool checkOriginal(Settings cfg) {
        if (!program.valid() || !dataPages(program.code,3071533) || !dataPages(program.data,0x99ea8)) return false;
        if (!shared || shared != program.sharedCode()) return false;
        for (const auto& c : tipSites) {
            if (!dataPages(shared+c.offset,c.size) || !matches(shared,c)) { failure=c.offset; return false; }
            if (cfg.mode == Mode::keep) break;
        }
        for (const auto& c : workoutSites) if (!matches(program.code,c)) { failure=c.offset; return false; }
        for (const auto& c : tables) if (!matches(program.data,c)) { failure=c.offset; return false; }
        if (hide(cfg,3)) {
            for (const auto& c : closingSenders) if (!matches(program.code,c)) { failure=c.offset; return false; }
            for (const auto& c : closingCards) if (!matches(program.code,c)) { failure=c.offset; return false; }
            if (!matches(program.code,cardQueue)) { failure=cardQueue.offset; return false; }
        }
        if (cfg.mode == Mode::maximum)
            for (const auto& c : partnerSites) if (!matches(program.code,c)) { failure=c.offset; return false; }
        return true;
    }
    bool install(Program p, Settings cfg) {
        if (edits.committed) return false;
        *this = {};
        program = p;
        if (!p.valid()) return false;
        shared = p.sharedCode();
        if (!checkOriginal(cfg) || !timers(0) || !timers(0x263ec7 - 0x255c96) ||
            !notifications(cfg) || !tips(cfg) || !checkOriginal(cfg)) return false;
        failure = 0;
        return edits.commit();
    }
    bool remove() {
        const bool ok = !edits.committed || (program.valid() && shared == program.sharedCode() && edits.undo());
        *this = {};
        return ok;
    }
};
} // namespace fit
