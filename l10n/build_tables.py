"""Writes app_native/locale_ko_table.inc and locale_ja_table.inc, the {English, translation} tables locale_cjk.cpp
includes, from the translations beside this file.

  python -I l10n/build_tables.py [ko] [ja]     (both unless named; --check writes nothing)

For a language XX it reads:
  en.json, en_more.json        the English texts with their ids and their places in the source
  XX_short.tsv XX_mid.tsv XX_long.tsv XX_more.tsv
                               id<TAB>translation, a text a line (\\n, \\t and \\\\ written out)
  XX_fix.tsv                   the same; read last, so a line here replaces a translator's (review's corrections)
  XX_extra.tsv                 English<TAB>translation, for texts without an id
XX_rules.md has the language's rules and glossary. To change a word, put its id and the new text in XX_fix.tsv and run
this again. A text that is a printf format must keep its marks in the same order, or the app would read the wrong
arguments: that stops the build. The rest are warnings.
"""
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
APP = os.path.join(HERE, "..", "app_native")
PARTS = ["short", "mid", "long", "more", "fix"]
# the letters each language writes with: another sign the English texts never use may have no glyph in the fonts
LETTERS = {"ko": re.compile("[\uac00-\ud7a3]"), "ja": re.compile("[\u3000-\u30ff\u4e00-\u9fff\uff01-\uff5e]")}
SKIP_IDS = {1391, 1392, 1393}  # (pc_input.cpp's words to look for and its key for kept texts: not texts)
MARK = re.compile(r"%(?:%|[-+0#]*(?:\d+|\*)?(?:\.(?:\d+|\*))?(?:hh|h|ll|l|z|j|t|L)?[diuoxXfFeEgGaAcspn])")
# A text put in a buffer of this many bytes by the code (snprintf): its translation has to fit, with what the format adds.
FITS = {
    "Button %d": 48, "Combined button %d": 64, "On, %d of %d relays": 160, "%d min ago": 64, "%d h ago": 64,
    "Profile %d loaded: Save plays with it, Cancel goes back": 200,
    "A new layout in profile %d: Save keeps it and plays with it": 200, "Picture for: %s": 70,
    "Item wheel: where it opens": 60, "Touch area": 40, "Chat button": 50, "Quick items": 50,
    "Monster health bar": 50, "Off": 32, "(hidden)": 20, "fits": 16, "TOWN": 16,
    "Building shaders: %u of %u (%u%%). Effects may show late until they are done.": 290,
    "The layout is in use, but profile %d couldn't be saved in its folder. Is the save folder there?": 380,
    "No pictures yet: Add pictures copies yours in (PNG or JPG). They are your own responsibility.": 470,
    "Page %d of %d. The pictures you add are your own responsibility.": 450,
    "Page %d of %d. Added named %s.png, a picture goes here by itself; %s-%s.png, with that weapon only.": 380,
}


def unescape(s):
    out, i = [], 0
    while i < len(s):
        if s[i] == "\\" and i + 1 < len(s) and s[i + 1] in "nt\\":
            out.append({"n": "\n", "t": "\t", "\\": "\\"}[s[i + 1]])
            i += 2
        else:
            out.append(s[i])
            i += 1
    return "".join(out)


def c_string(s, indent):
    """A C string literal for the text, in pieces of about 100 columns (adjacent literals are one)."""
    pieces, cur = [], ""
    for ch in s:
        if ch == "\\":
            e = "\\\\"
        elif ch == '"':
            e = '\\"'
        elif ch == "\n":
            e = "\\n"
        elif ch == "\t":
            e = "\\t"
        elif ch == "\r":
            e = "\\r"
        elif ord(ch) < 32 or ord(ch) == 127:
            e = "\\%03o" % ord(ch)
        elif ch == "?" and cur.endswith("?"):
            e = "\\?"  # (no trigraph)
        else:
            e = ch
        cur += e
        if len(cur) >= 100 and ch in " \n":
            pieces.append(cur)
            cur = ""
    if cur or not pieces:
        pieces.append(cur)
    return ("\n" + indent).join('"' + p + '"' for p in pieces)


def edge(s):
    return s[:len(s) - len(s.lstrip())], s[len(s.rstrip()):]


def build(lang, check_only):
    print(lang)
    out_path = os.path.join(APP, "locale_%s_table.inc" % lang)
    items = json.load(open(os.path.join(HERE, "en.json"), encoding="utf-8"))
    more = os.path.join(HERE, "en_more.json")
    if os.path.exists(more):
        items += json.load(open(more, encoding="utf-8"))
    by_id = {e["id"]: e for e in items}
    own, errors, warns = {}, [], []
    for name in ["%s_%s.tsv" % (lang, p) for p in PARTS]:
        path = os.path.join(HERE, name)
        if not os.path.exists(path):
            print("  (no %s yet)" % name)
            continue
        n = 0
        for ln, line in enumerate(open(path, encoding="utf-8-sig").read().split("\n"), 1):
            if not line.strip() or line.startswith("#"):
                continue
            cols = line.rstrip("\r").split("\t")
            if len(cols) != 2 or not cols[0].strip().isdigit():
                errors.append("%s:%d: not id<TAB>text: %r" % (name, ln, line[:60]))
                continue
            i = int(cols[0])
            if i not in by_id:
                errors.append("%s:%d: no text has id %d" % (name, ln, i))
                continue
            own[i] = unescape(cols[1])
            n += 1
        print("  %-13s %4d lines" % (name, n))

    known = set(ch for e in items for ch in e["en"] + e.get("es", "") if ord(ch) > 126)
    table, same, missing = [], 0, []
    for e in sorted(items, key=lambda x: x["id"]):
        i, en = e["id"], e["en"]
        if i in SKIP_IDS:
            continue
        if i not in own:
            missing.append(i)
            continue
        k = own[i]
        tag = "id %d (%s)" % (i, e["where"])
        if "\ufffd" in k or not k.strip():
            errors.append("%s: empty or broken text" % tag)
            continue
        en_marks, own_marks = MARK.findall(en), MARK.findall(k)
        is_format = bool(en_marks)
        if is_format:
            if [m for m in en_marks if m != "%%"] != [m for m in own_marks if m != "%%"]:
                errors.append("%s: printf marks differ: %r / %r\n      en: %s\n      %s: %s" % (
                    tag, en_marks, own_marks, en[:150], lang, k[:150]))
                continue
            if "%" in MARK.sub("", k):
                errors.append("%s: a %% alone in a format (write %%%%): %s" % (tag, k[:150]))
                continue
        elif [m for m in own_marks if m != "%%"]:
            warns.append("%s: a printf mark the English has not: %s" % (tag, k[:100]))
        if edge(en) != edge(k):
            warns.append("%s: spaces at its ends differ: %r / %r" % (tag, en[:40], k[:40]))
        if en.count("\n") != k.count("\n"):
            warns.append("%s: %d line breaks, the English has %d" % (tag, k.count("\n"), en.count("\n")))
        for end in (":", "...", "\u2026"):
            if en.rstrip().endswith(end) and not k.rstrip().endswith((":", "...", "\u2026") if end != ":" else ":"):
                warns.append("%s: the English ends with %r: %r / %r" % (tag, end, en[-30:], k[-30:]))
        odd = sorted(set(ch for ch in k if ord(ch) > 126 and not LETTERS[lang].match(ch) and ch not in known))
        if odd:
            warns.append("%s: signs the English texts never use: %s" % (tag, " ".join("%s U+%04X" % (ch, ord(ch)) for ch in odd)))
        if re.search(r"\b(phone|Phone|tap|Tap|Wi-Fi)\b", k):
            warns.append("%s: phone / tap / Wi-Fi left in Latin letters: %s" % (tag, k[:100]))
        if en in FITS and len(k.encode("utf-8")) > FITS[en]:
            errors.append("%s: %d bytes, its buffer holds %d: %s" % (tag, len(k.encode("utf-8")), FITS[en], k))
            continue
        if is_format and len(k.encode("utf-8")) > 1200:
            warns.append("%s: a format of %d bytes (fmt()'s buffer is 1536)" % (tag, len(k.encode("utf-8"))))
        if k == en:
            same += 1
            continue
        table.append((en, k, "%d" % i))

    extra_name = "%s_extra.tsv" % lang
    extra = os.path.join(HERE, extra_name)
    if os.path.exists(extra):
        n = 0
        for ln, line in enumerate(open(extra, encoding="utf-8-sig").read().split("\n"), 1):
            if not line.strip() or line.startswith("#"):
                continue
            cols = line.rstrip("\r").split("\t")
            if len(cols) != 2:
                errors.append("%s:%d: not English<TAB>translation" % (extra_name, ln))
                continue
            en, k = unescape(cols[0]), unescape(cols[1])
            if [m for m in MARK.findall(en) if m != "%%"] != [m for m in MARK.findall(k) if m != "%%"]:
                errors.append("%s:%d: printf marks differ" % (extra_name, ln))
                continue
            table.append((en, k, "extra"))
            n += 1
        print("  %-13s %4d lines" % (extra_name, n))

    seen, uniq = set(), []
    for en, k, src in table:
        if en in seen:
            warns.append("%s: the same English twice, the first one kept: %r" % (src, en[:50]))
            continue
        seen.add(en)
        uniq.append((en, k, src))

    for w in warns:
        print("warning:", w)
    for e in errors:
        print("ERROR:", e)
    print("%d texts, %d in the table, %d the same as the English, %d not translated yet, %d warnings, %d errors" % (
        len(items) - len(SKIP_IDS), len(uniq), same, len(missing), len(warns), len(errors)))
    if missing:
        print("  not translated:", ", ".join(str(i) for i in missing[:40]) + (" ..." if len(missing) > 40 else ""))
    if errors:
        return 1
    if check_only:
        return 0
    with open(out_path, "w", encoding="utf-8", newline="\n") as f:
        f.write("// Written by l10n/build_tables.py from the translation (l10n/%s_*.tsv): not by hand. %d texts.\n" % (lang, len(uniq)))
        f.write("// {the English text as the app writes it, its translation}; locale_cjk.cpp looks a text up by its English.\n")
        for en, k, src in uniq:
            f.write("{%s,\n %s},  // %s\n" % (c_string(en, " "), c_string(k, " "), src))
    print("wrote", os.path.normpath(out_path), os.path.getsize(out_path), "bytes")
    return 0


def main():
    langs = [a for a in sys.argv[1:] if not a.startswith("-")] or list(LETTERS)
    if set(langs) - set(LETTERS):
        raise SystemExit("the languages: " + ", ".join(LETTERS))
    return max([build(lang, "--check" in sys.argv) for lang in langs])


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
    sys.exit(main())
