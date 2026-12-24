// [Appearance] The look from the box (transmog) and Hide the helmet (hide_helmet): the armor in the first five places
// of one page of the equipment box (transmog_page, the 15th unless set) is what this console's hunter looks like, whatever is worn; a head piece there is the head's look, a chest
// piece the chest's, and so on, in any order, and a part with no piece there keeps the worn one's look. Hide the helmet
// shows the hunter's face and hair with any head piece worn. Off: the game's own.
//
// The game (USA v1.3.0 addresses; the others through config/port_addresses.txt and the maps). An equipment record is
// 0x1c bytes: +0 its type (1 chest, 2 arms, 3 waist, 4 legs, 5 head, 6 talisman, 7.. weapons; its slot is type - 1),
// +2 its number in that type's table (u16; 0 none). A hunter's state ([hunter + 0xe30]) has the worn records at
// +0x70 + slot * 0x1c, the ones set and not yet taken at +0x118 + slot * 0x1c (+0x230 a bit a slot), the model numbers
// shown at +0x1f8 + part * 4 (parts 0 to 4 are the slots 0 to 4; 5 the hair, 6 the face), the ones asked for at
// +0x214 + part * 4 (+0x232 a bit a part), +0x34 bit 0 the sex and +0x35 the inner wear.
//   0x00b0ab40(hunter, record): every change of a piece: the record into the pending ones, its model number from
//     0x002f4238(sEquip, record, sex, inner wear) (the armor table's row, its male or female model; none: the inner
//     wear's for the chest, arms and legs, 0 for the waist and head), and that number asked for when it isn't the one
//     shown.
//   0x0065fc80(loader, hunter): from every set-up and from the hunter's own step: nothing with no bit set; else each
//     part's asked model to the loader (0x0065e5e4: 0 loads nothing, the game's own bare part), the pending records
//     taken, and the colours put again from the worn records.
// The models shown are a number apart from the records, so only that number is changed here: before 0x0065fc80 reads
// them, each armor part's asked model is set to the look's (0 for a hidden helmet), by the same rule as 0x00b0ab40's
// (asked for when it isn't the one shown). The records, and so the stats, the skills, the colours (the worn piece's
// pigment on the look's model) and the appearance sent to the other hunters (from the save's worn records,
// 0x00c25cf8), stay the worn armor's: the others see the worn armor.
// Only this console's hunter (0x00d04f6c), and only a part whose record is the save's worn one: a piece tried on in a
// menu shows as itself. The save's data ([0x00fcf7ec] + 0x5c): the worn records at +0x5c + slot *
// 0x1c, the equipment box at +0x173e, 0x1c a place, 100 places a page (place = (page - 1) * 100 + row * 10 + column),
// 1100 places and 200 more for each of +0xf220's bits 0x40 and 0x80.
//
// A quest's hunter is loaded another way (found in the memory of a quest, 2026-12-22: the loader above holds no
// hunter there and the state's model numbers stay 0). The quest is set up from this console's hunter as sGameControl
// has it ([0x00fb6b7c] + 0xa8: the sex at +0, the inner wear at +4, the armor records at +0x4e + slot * 0x1c; another
// hunter's, and one a quest dresses itself, are other blocks: 0x002b3644), in two steps that both ask 0x002f4238 for
// each record's model number:
//   0x00bc147c, the quest's loading: the archive of each part's model ("data\pl_f_body%03d" and so on), the armor's
//     sounds, and the voice (the head piece's model picks it for a few head pieces).
//   0x00af93b8, sPlayer making the hunter: each part's model asked of sPlayer's own loader (0x00af685c, 0x00af7a38),
//     which takes the model's files out of those archives; a model whose archive wasn't loaded gives no model at
//     all, and a hunter with no chest model has no skeleton and can't move (the first try, 2026-12-23: the numbers
//     asked of the loader changed after the loading).
// So here the answer of 0x002f4238 itself is changed, for the records of that block: both steps get the look's
// number. The options are taken as the last town step saw them, so that the answer can't change between the two
// steps; a change made in a quest shows from the next quest. The voice is also looked up from the hunter's own
// records while the quest runs (0x00bc07a8), so a head whose look would give another voice than the worn piece's
// keeps its own model.
#include "transmog.h"

#include "game_addr.h"

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <string>
#include <vector>
#include <fmt/format.h>

extern "C" {
#include "recomp.h"
}

namespace Port::Transmog {

namespace {

// (game addresses: GameAddr, port/src/game_addr.h and config/port_addresses.txt; USA v1.3.0's values)
GameAddr SAVE{0x00fcf7ec};            // the save's object*
GameAddr SEQUIP{0x00f3ed1c};          // the equipment tables' object*: the first argument of its functions
GameAddr ARMOR_ROWS{0x00f3fc38};      // u32[type]: how many rows each armor table has (types 1 to 6)
GameAddr FRAME_COUNTER{0x010571d4};   // u32: the game's frame counter (the trace's lines: the runner's fN)
GameAddr FN_MODEL_NO{0x002f4238};     // (sEquip, record, sex, inner wear): the record's model number (s16)
GameAddr FN_IS_LOCAL{0x00d04f6c};     // (hunter): nonzero for this console's hunter
GameAddr GAME_CONTROL{0x00fb6b7c};    // sGameControl*

constexpr u32 SAVE_DATA = 0x5c;       // the character's data in the save's object

// sGameControl
constexpr u32 GC_APPEARANCE = 0xa8;   // this console's hunter as a quest is set up from it
constexpr u32 AP_RECORDS = 0x4e;      // its armor records by slot

constexpr u32 DATA_WORN = 0x5c;       // the worn armor's records by slot (chest, arms, waist, legs, head)
constexpr u32 DATA_BOX = 0x173e;      // the equipment box
constexpr u32 DATA_BOX_BITS = 0xf220; // bits 0x40 and 0x80: 200 more places each
constexpr u32 RECORD = 0x1c, REC_TYPE = 0, REC_ID = 2;
constexpr u32 BOX_PLACES = 1100, BOX_MORE = 200, PAGE_PLACES = 100;
constexpr u32 HUNTER_STATE = 0xe30;   // the hunter's state*
constexpr u32 ST_KIND = 0x30;         // u8: what the hunter is (1 to 5)
constexpr u32 ST_LOADER_SLOT = 0x33;  // u8: its place in the model loader
constexpr u32 ST_SEX = 0x34;          // u8: bit 0
constexpr u32 ST_INNER = 0x35;        // u8: the inner wear
constexpr u32 ST_RECORDS = 0x70;      // the worn records by slot
constexpr u32 ST_PENDING = 0x118;     // the records set and not yet taken
constexpr u32 ST_MODELS = 0x1f8;      // s32[part]: the model numbers shown
constexpr u32 ST_ASKED = 0x214;       // s32[part]: the ones asked for
constexpr u32 ST_PENDING_BITS = 0x230;  // u16: a bit a slot
constexpr u32 ST_ASKED_BITS = 0x232;    // u16: a bit a part
constexpr u32 SLOTS = 5;              // chest, arms, waist, legs, head: slot = part = type - 1
constexpr u32 HEAD = 4;
constexpr int PAGE_DEFAULT = 15, PAGE_MAX = 15;

const char* const PART_NAMES[SLOTS] = {"chest", "arms", "waist", "legs", "head"};
const GameAddr* const FUNCTIONS[] = {&FN_MODEL_NO, &FN_IS_LOCAL};
const GameAddr* const TABLES[] = {&SAVE, &SEQUIP, &ARMOR_ROWS, &GAME_CONTROL};

bool transmog = false;       // the options
bool hide_helmet = false;
int page = PAGE_DEFAULT;
bool trace = false;          // transmog_trace
bool usable = true;          // the code library has the game's functions it calls (Check); off, nothing is done
void (*log_line)(const std::string&) = nullptr;

// The hunters whose asked models were changed here, with a bit for each part that shows another model than its worn
// piece's: those are put back when the options go off (a handful at most: the town's or the quest's hunter).
struct Changed {
    u32 hunter = 0;
    u32 parts = 0;
};
std::vector<Changed> changed;
constexpr std::size_t CHANGED_MAX = 8;

// The trace's own: the last model wanted for each part, and how often the game asks
s32 traced_want[SLOTS] = {-2, -2, -2, -2, -2};
u32 traced_hunter = 0;

// A quest's set-up (the file's head): the options as the last town step saw them, this module's own question to
// 0x002f4238 (its hook lets that one through), and the last answer logged for each part
bool quest_transmog = false, quest_hide = false;
int quest_page = PAGE_DEFAULT;
bool asking = false;
s32 quest_logged[SLOTS] = {-2, -2, -2, -2, -2};
u32 calls_local = 0, calls_since = 0;
bool page_missing_logged = false;
bool box_traced = false;

void Log(const std::string& line) {
    if (log_line) log_line(line);
}

bool HeapPointer(u32 p) {
    return p >= 0x08000000 && p < 0x10000000 && (p & 3) == 0;
}

/// Calls a game function with up to four arguments, the caller's registers and flags kept; returns its r0 (as
/// hooks.cpp's CallGame).
u32 CallGame(RCtx* ctx, u32 function, std::initializer_list<u32> args) {
    u32 regs[16];
    std::memcpy(regs, ctx->r, sizeof regs);
    const u32 flags[4] = {ctx->fn, ctx->fz, ctx->fc, ctx->fv};
    const u32 expect_next = ctx->expect_next;
    ctx->expect_next = 0;
    int i = 0;
    for (const u32 a : args) ctx->r[i++] = a;
    ctx->r[14] = function;  // (any address: the call ends when the function returns)
    rc_call(ctx, function);
    const u32 result = ctx->r[0];
    std::memcpy(ctx->r, regs, sizeof regs);
    ctx->fn = flags[0], ctx->fz = flags[1], ctx->fc = flags[2], ctx->fv = flags[3];
    ctx->expect_next = expect_next;
    return result;
}

/// An armor record the game's tables have a row for: its type (1 to 5), or 0.
u32 ArmorType(RCtx* ctx, u32 record) {
    const u32 type = rd8(ctx, record + REC_TYPE), id = rd16(ctx, record + REC_ID);
    return type >= 1 && type <= SLOTS && id != 0 && id < rd32(ctx, ARMOR_ROWS + 4 * type) ? type : 0;
}

/// 0x002f4238's own answer for a record (r0 as the game returns it): this module's question, which the hook on that
/// function leaves alone.
u32 AskModel(RCtx* ctx, u32 record, u32 sex, u32 inner) {
    const bool was = asking;
    asking = true;
    const u32 r0 = CallGame(ctx, FN_MODEL_NO, {rd32(ctx, SEQUIP), record, sex, inner});
    asking = was;
    return r0;
}

/// The model number the game shows a record with on this hunter (0x002f4238, as 0x00b0ab40 calls it).
s32 ModelOf(RCtx* ctx, u32 state, u32 record) {
    const u32 r0 = AskModel(ctx, record, rd8(ctx, state + ST_SEX) & 1, rd8(ctx, state + ST_INNER));
    return static_cast<s32>(static_cast<s16>(r0 & 0xffff));
}

/// The voice a head piece's model gives the hunter in a quest, 0 for the hunter's own (0x00bc147c and 0x00bc07a8:
/// the same list in both).
u32 VoiceOf(s32 model) {
    switch (model) {
    case 0x4f: return 0x14;
    case 0x43: return 0x15;
    case 0x23b: return 0x17;
    case 0x23d: case 0x23e: case 0x23f: return 0x18;
    case 0x240: return 0x1b;
    case 0x241: return 0x1c;
    case 0x243: return 0x1d;
    case 0x244: return 0x1e;
    default: return 0;
    }
}

u32* ChangedParts(u32 hunter, bool make) {
    for (Changed& c : changed)
        if (c.hunter == hunter) return &c.parts;
    if (!make) return nullptr;
    if (changed.size() >= CHANGED_MAX) changed.erase(changed.begin());
    changed.push_back({hunter, 0});
    return &changed.back().parts;
}

/// The trace's picture of the box: each page's first row (type:number a place), once a boot.
void TraceBox(RCtx* ctx, u32 data) {
    const u32 bits = rd32(ctx, data + DATA_BOX_BITS);
    const u32 places = BOX_PLACES + ((bits & 0x40) ? BOX_MORE : 0) + ((bits & 0x80) ? BOX_MORE : 0);
    std::string worn;
    for (u32 s = 0; s < SLOTS; ++s) {
        const u32 record = data + DATA_WORN + s * RECORD;
        worn += fmt::format(" {}:{:04X}", rd8(ctx, record + REC_TYPE), rd16(ctx, record + REC_ID));
    }
    Log(fmt::format("transmog: the box has {} places; the save's worn armor (type:number){}", places, worn));
    for (u32 first = 0; first + 10 <= places; first += PAGE_PLACES) {
        std::string row;
        for (u32 c = 0; c < 10; ++c) {
            const u32 record = data + DATA_BOX + (first + c) * RECORD;
            row += fmt::format(" {}:{:04X}", rd8(ctx, record + REC_TYPE), rd16(ctx, record + REC_ID));
        }
        Log(fmt::format("transmog: page {} first row:{}", first / PAGE_PLACES + 1, row));
    }
}

/// The look's records by slot: the armor in the page's first five places, the first of each type; 0 where none.
void LookRecords(RCtx* ctx, u32 data, u32 look[SLOTS], bool on, int from_page) {
    std::fill(look, look + SLOTS, 0u);
    if (!on) return;
    const u32 bits = rd32(ctx, data + DATA_BOX_BITS);
    const u32 places = BOX_PLACES + ((bits & 0x40) ? BOX_MORE : 0) + ((bits & 0x80) ? BOX_MORE : 0);
    const u32 first = static_cast<u32>(from_page - 1) * PAGE_PLACES;
    if (first + SLOTS > places) {
        if (!page_missing_logged) {
            page_missing_logged = true;
            Log(fmt::format("the look from the box: this save's box has no page {} ({} pages): nothing changed", from_page,
                            places / PAGE_PLACES));
        }
        return;
    }
    for (u32 c = 0; c < SLOTS; ++c) {
        const u32 record = data + DATA_BOX + (first + c) * RECORD;
        const u32 type = ArmorType(ctx, record);
        if (type && !look[type - 1]) look[type - 1] = record;
    }
}

}  // namespace

bool SetOption(const std::string& key, const std::string& value) {
    auto on = [&] { return value == "on" || value == "1" || value == "true" || value == "yes"; };
    if (key == "transmog") {
        transmog = on();
    } else if (key == "transmog_page") {
        const long n = std::strtol(value.c_str(), nullptr, 10);
        page = n >= 1 && n <= PAGE_MAX ? static_cast<int>(n) : PAGE_DEFAULT;
        page_missing_logged = false;
    } else if (key == "hide_helmet") {
        hide_helmet = on();
    } else if (key == "transmog_trace") {
        trace = on();
    } else {
        return false;
    }
    return true;
}

void Reset() {
    transmog = hide_helmet = trace = false;
    page = PAGE_DEFAULT;
    box_traced = false;
    usable = true;
    changed.clear();
    std::fill(traced_want, traced_want + SLOTS, -2);
    traced_hunter = 0;
    quest_transmog = quest_hide = false;
    quest_page = PAGE_DEFAULT;
    asking = false;
    std::fill(quest_logged, quest_logged + SLOTS, -2);
    calls_local = calls_since = 0;
    page_missing_logged = false;
}

std::string Check(const RCodeInfo& info) {
    // (as gather.cpp's: a call to an address that isn't one of the library's functions runs whatever is there)
    usable = true;
    for (const GameAddr* t : TABLES) {
        if (!t->Known()) {
            usable = false;
            return fmt::format("the look from the box: off with this code library: no address of this version for the "
                               "game's data (USA v1.3.0's {:08X})", t->Usa());
        }
    }
    for (const GameAddr* f : FUNCTIONS) {
        const u32 address = *f;
        const RFuncEntry* first = info.table;
        const RFuncEntry* last = info.table ? info.table + info.count : nullptr;
        const RFuncEntry* it = std::lower_bound(first, last, address,
                                                [](const RFuncEntry& e, u32 a) { return e.addr < a; });
        if (!f->Known() || it == last || it->addr != address || it->mode != 0) {
            usable = false;
            return fmt::format("the look from the box: off with this code library: {} (USA v1.3.0's {:08X})",
                               f->Known() ? fmt::format("it has no function at {:08X}", address)
                                          : std::string("no address of this version for a game function"),
                               f->Usa());
        }
    }
    return {};
}

void Describe(std::vector<std::string>& log) {
    if (transmog) log.push_back(fmt::format("the look from the box: on (the equipment box's page {})", page));
    if (hide_helmet) log.push_back("hide the helmet: on");
}

void SetLog(void (*log)(const std::string& line)) {
    log_line = log;
}

void BeforeModels(RCtx* ctx, u32 hunter) {
    // (a town's step: what the next quest is set up with)
    quest_transmog = transmog, quest_hide = hide_helmet, quest_page = page;
    if (!usable || (!transmog && !hide_helmet && !trace && changed.empty())) return;
    if (!HeapPointer(hunter)) return;
    const u32 state = rd32(ctx, hunter + HUNTER_STATE);
    const u32 save = rd32(ctx, SAVE);
    if (!HeapPointer(state) || !HeapPointer(save) || !HeapPointer(rd32(ctx, SEQUIP))) return;
    if (CallGame(ctx, FN_IS_LOCAL, {hunter}) == 0) return;
    const u32 data = save + SAVE_DATA;
    u32* const parts = ChangedParts(hunter, transmog || hide_helmet);
    if (trace) {
        ++calls_local;
        const u32 frame = rd32(ctx, FRAME_COUNTER);
        if (traced_hunter != hunter) {
            traced_hunter = hunter;
            std::fill(traced_want, traced_want + SLOTS, -2);
            Log(fmt::format("transmog: f{} this console's hunter {:08X}: kind {}, loader slot {}", frame, hunter,
                            rd8(ctx, state + ST_KIND), rd8(ctx, state + ST_LOADER_SLOT)));
        }
        if (!box_traced) {
            box_traced = true;
            TraceBox(ctx, data);
        }
        if (frame - calls_since >= 600) {
            Log(fmt::format("transmog: f{} asked {} times in the last {} frames", frame, calls_local, frame - calls_since));
            calls_local = 0, calls_since = frame;
        }
    }
    if (!parts && !trace) return;

    u32 look[SLOTS];
    LookRecords(ctx, data, look, transmog, page);
    for (u32 s = 0; s < SLOTS; ++s) {
        const u32 bit = 1u << s;
        const bool pending = (rd16(ctx, state + ST_PENDING_BITS) & bit) != 0;
        const u32 record = state + (pending ? ST_PENDING : ST_RECORDS) + s * RECORD;
        const u32 worn = data + DATA_WORN + s * RECORD;
        const u32 type = rd8(ctx, record + REC_TYPE), id = rd16(ctx, record + REC_ID);
        // (a piece tried on in a menu, or another set: the game's own)
        if (type != s + 1 || rd8(ctx, worn + REC_TYPE) != type || rd16(ctx, worn + REC_ID) != id) continue;
        if (id != 0 && id >= rd32(ctx, ARMOR_ROWS + 4 * type)) continue;
        const s32 real = ModelOf(ctx, state, record);
        s32 want = real;
        if (s == HEAD && hide_helmet) {
            want = 0;
        } else if (look[s]) {
            want = ModelOf(ctx, state, look[s]);
        }
        if (trace && traced_want[s] != want) {
            traced_want[s] = want;
            Log(fmt::format("transmog: f{} {}: worn {:04X} model {}, {}: model {} (shown {})", rd32(ctx, FRAME_COUNTER),
                            PART_NAMES[s], id, real,
                            s == HEAD && hide_helmet ? std::string("hidden")
                            : look[s] ? fmt::format("the box's {:04X}", rd16(ctx, look[s] + REC_ID))
                                      : std::string("its own"),
                            want, static_cast<s32>(rd32(ctx, state + ST_MODELS + 4 * s))));
        }
        if (!parts) continue;
        if (want == real && !(*parts & bit)) continue;  // (nothing of this module's on the part: the game's own)
        // 0x00b0ab40's rule, with the look's model: asked for when it isn't the one shown
        u32 asked_bits = rd16(ctx, state + ST_ASKED_BITS);
        if (static_cast<s32>(rd32(ctx, state + ST_MODELS + 4 * s)) == want) {
            asked_bits &= ~bit;
        } else {
            wr32(ctx, state + ST_ASKED + 4 * s, static_cast<u32>(want));
            asked_bits |= bit;
        }
        wr16(ctx, state + ST_ASKED_BITS, asked_bits);
        if (want != real) {
            *parts |= bit;
        } else {
            *parts &= ~bit;
        }
    }
    // (the options off and every part its own again: nothing more to do for this hunter)
    if (!transmog && !hide_helmet && parts && *parts == 0) {
        changed.erase(std::remove_if(changed.begin(), changed.end(), [&](const Changed& c) { return c.hunter == hunter; }),
                      changed.end());
    }
}

void AfterModelNumber(RCtx* ctx, u32 record, u32 sex, u32 inner) {
    if (asking || !usable || (!quest_transmog && !quest_hide)) return;
    const u32 control = rd32(ctx, GAME_CONTROL), save = rd32(ctx, SAVE);
    if (control < 0x00100000 || control >= 0x10000000 || !HeapPointer(save)) return;
    const u32 first = control + GC_APPEARANCE + AP_RECORDS;
    if (record < first || record >= first + SLOTS * RECORD || (record - first) % RECORD != 0) return;
    const u32 s = (record - first) / RECORD;
    const u32 data = save + SAVE_DATA, worn = data + DATA_WORN + s * RECORD;
    const u32 type = rd8(ctx, record + REC_TYPE), id = rd16(ctx, record + REC_ID);
    // (only the save's worn piece, as in the towns)
    if (type != s + 1 || rd8(ctx, worn + REC_TYPE) != type || rd16(ctx, worn + REC_ID) != id) return;
    if (id != 0 && id >= rd32(ctx, ARMOR_ROWS + 4 * type)) return;
    const s32 real = static_cast<s32>(static_cast<s16>(ctx->r[0] & 0xffff));
    u32 answer = ctx->r[0];
    s32 want = real;
    std::string from = "its own";
    if (s == HEAD && quest_hide) {
        answer = 0, want = 0;
        from = "hidden";
    } else {
        u32 look[SLOTS];
        LookRecords(ctx, data, look, quest_transmog, quest_page);
        if (look[s]) {
            answer = AskModel(ctx, look[s], sex, inner);
            want = static_cast<s32>(static_cast<s16>(answer & 0xffff));
            from = fmt::format("the box's {:04X}", rd16(ctx, look[s] + REC_ID));
        }
    }
    if (s == HEAD && VoiceOf(real) != VoiceOf(want)) {
        from += fmt::format(", but model {} would change the voice: its own", want);
        want = real;
    }
    if (quest_logged[s] != want) {
        quest_logged[s] = want;
        Log(fmt::format("the look from the box: a quest's {}: worn {:04X} model {}, {}: model {}", PART_NAMES[s], id, real,
                        from, want));
    }
    if (want != real) ctx->r[0] = answer;
}

}  // namespace Port::Transmog
