// The look from the box: this console's hunter is drawn with the armor that lies in the
// first five places of one page of the equipment box, whatever the order (a head piece there is the head's look, and
// so on); a part with no piece there keeps its own look. Hide the helmet draws no head piece. Only the models change:
// the worn records, and so the stats, the skills, the colours and what the other hunters are sent, stay the worn
// armor's (transmog.cpp).
#pragma once

#include <cstdint>
#include <string>
#include <vector>

struct RCtx;
struct RCodeInfo;

namespace Port::Transmog {

/// The options (mh4u.ini, the app's menu, the runner's --set): transmog (on/off, off unless set), transmog_page (the
/// box's page, 1 to 15; 15 unless set), hide_helmet (on/off) and transmog_trace (tests: a line when a part's model
/// changes, the box's first rows, and how often the game asks). False for another key. On the emulation thread, or before the game starts.
bool SetOption(const std::string& key, const std::string& value);

/// A new boot: the options back to off and nothing remembered of the last game (hooks.cpp's LoadOptions, before the
/// options are read).
void Reset();
/// hooks.cpp's Install, once the game's addresses are this version's (game_addr.h): whether the code library has the
/// game's functions the module calls, at their addresses in the library's version, and the port an address for each
/// table it reads. If not, the options do nothing until the next boot, and the line returned says why; "" when fine.
std::string Check(const RCodeInfo& info);
/// The options that are on, for the log.
void Describe(std::vector<std::string>& log);
/// Where the module's log lines go (hooks.cpp's log).
void SetLog(void (*log)(const std::string& line));

/// hooks.cpp's hook at the entry of the game's (loader, hunter) function that turns a hunter's pending models into
/// loads: this console's hunter's pending models set to the look's, before the game reads them.
void BeforeModels(RCtx* ctx, std::uint32_t hunter);
/// hooks.cpp's hook on the game's (sEquip, record, sex, inner wear) -> model number, after the game's own: a quest
/// is set up by asking it for each piece of this console's hunter (the archives it loads, the models the hunter is
/// made with); for those records the answer (r0) is made the look's, with the options as the last town step
/// (BeforeModels) saw them.
void AfterModelNumber(RCtx* ctx, std::uint32_t record, std::uint32_t sex, std::uint32_t inner);

}  // namespace Port::Transmog
