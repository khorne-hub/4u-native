// The interface's words in Korean and Japanese: locale_cjk.h. The tables are locale_ko_table.inc and locale_ja_table.inc,
// one {English, translation} a line, written by l10n/build_tables.py (never by hand: fix the translation's .tsv and run
// it again).
#include "locale_cjk.h"

#include <atomic>
#include <cstddef>
#include <string_view>
#include <unordered_map>

namespace {
std::atomic<Cjk> g_language{Cjk::Off};
struct Pair {
    const char *en, *own;
};
const Pair KOREAN[] = {
#include "locale_ko_table.inc"
};
const Pair JAPANESE[] = {
#include "locale_ja_table.inc"
};

// (by the text itself, not its pointer: the same English is written in more than one place)
using Map = std::unordered_map<std::string_view, const char*>;
template <std::size_t N>
Map make(const Pair (&table)[N]) {
    Map m;
    m.reserve(N);
    for (const Pair& p : table) m.emplace(std::string_view(p.en), p.own);
    return m;
}
}  // namespace

void cjk_set(Cjk language) { g_language.store(language, std::memory_order_relaxed); }

const char* cjk_of(const char* english) {
    const Cjk language = g_language.load(std::memory_order_relaxed);
    if (language == Cjk::Off || english == nullptr || *english == '\0') return nullptr;
    static const Map korean = make(KOREAN), japanese = make(JAPANESE);
    const Map& map = language == Cjk::Korean ? korean : japanese;
    const auto it = map.find(std::string_view(english));
    return it == map.end() ? nullptr : it->second;
}

const char* cjk_en(const char* english) {
    const char* own = cjk_of(english);
    return own != nullptr ? own : english;
}

std::string cjk_en(const std::string& english) {
    const char* own = cjk_of(english.c_str());
    return own != nullptr ? std::string(own) : english;
}
