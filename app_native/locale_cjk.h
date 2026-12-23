// The interface's words in Korean and Japanese. The app writes its texts in English with the Spanish beside them (settings_locale.h, the rows' own pairs, HELP); each one is looked up here by its
// English (locale_ko_table.inc and locale_ja_table.inc, written by l10n/build_tables.py from the translations). A text
// without a translation stays in English, so a text the tables lack is never lost.
#pragma once
#include <string>

enum class Cjk { Off, Korean, Japanese };
// The interface's language: settings_panel.cpp says it every frame (the settings' Language, or Auto on a system in that
// language), and only where the interface's font has its letters (ui_hangul, ui_japanese: ui.h). Off: English or Spanish.
void cjk_set(Cjk language);

const char* cjk_of(const char* english);  // its translation while one of these languages is on; nullptr: none, or Off
// The same, or the text given where there is none (a kept pointer either way).
const char* cjk_en(const char* english);
std::string cjk_en(const std::string& english);
