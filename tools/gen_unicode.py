"""Makes src/core/lc_unicode.inc: the small Unicode tables of GMLocale's own sorting and Arabic joining, from Python's unicodedata.

    python tools/gen_unicode.py

- kFold: letters with accents, cases and widths -> base letter (lower case), accent marks, and a tertiary class
  (1 upper case, 2 small kana / katakana, 4 full width / compatibility). Covers Latin, Greek, Cyrillic, kana and full width forms.
- kArabic: the joined forms of each Arabic letter (isolated, final, initial, medial; 0 = none), from the presentation forms.
- kLamAlef: lam + alef ligatures.
"""
import os
import sys
import unicodedata as ud

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "source", "GMLocale_gml", "extensions", "GMLocale", "source", "src", "core", "lc_unicode.inc")

RANGES = [(0xC0, 0x24F), (0x370, 0x3FF), (0x400, 0x52F), (0x1E00, 0x1EFF), (0x1F00, 0x1FFF), (0x3040, 0x30FF), (0xFF01, 0xFF5E),
          (0xFF66, 0xFF9F), (0x2160, 0x217F), (0x24B6, 0x24E9), (0xFB00, 0xFB06), (0x2070, 0x209F), (0xA0, 0xBF)]
MARK = lambda c: ud.category(c) in ("Mn", "Me")


def fold(cp):
    ch = chr(cp)
    tert = 0
    s = ud.normalize("NFD", ch)
    if ud.normalize("NFKD", ch) != s:
        tert |= 4
        s = ud.normalize("NFKD", ch)
    base = "".join(c for c in s if not MARK(c))
    marks = [ord(c) for c in s if MARK(c)]
    if not base:
        return None
    if base != base.lower() or (len(base) == 1 and ud.category(base) == "Lu"):
        tert |= 1
    low = base.lower()
    # kana: katakana sort with hiragana; small kana with their big ones
    out = []
    for c in low:
        o = ord(c)
        if 0x30A1 <= o <= 0x30F6:
            o -= 0x60
            tert |= 2
        out.append(o)
    small = {0x3041: 0x3042, 0x3043: 0x3044, 0x3045: 0x3046, 0x3047: 0x3048, 0x3049: 0x304A, 0x3063: 0x3064, 0x3083: 0x3084,
             0x3085: 0x3086, 0x3087: 0x3088, 0x308E: 0x308F, 0x3095: 0x304B, 0x3096: 0x3051}
    out2 = []
    for o in out:
        if o in small:
            o = small[o]
            tert |= 2
        out2.append(o)
    out = out2
    if len(out) > 3:
        return None
    if out == [cp] and not marks and tert == 0:
        return None
    return out, marks[:3], tert


def main():
    rows = []
    for a, b in RANGES:
        for cp in range(a, b + 1):
            try:
                ch = chr(cp)
                ud.name(ch)
            except ValueError:
                continue
            if MARK(ch):
                continue
            f = fold(cp)
            if f is None:
                continue
            base, marks, tert = f
            base = (base + [0, 0, 0])[:3]
            marks = (marks + [0, 0, 0])[:3]
            rows.append((cp, base, marks, tert))
    # a few letters CLDR's root sorts as expansions or as their own letters
    extra = {0xDF: ([0x73, 0x73, 0], [0, 0, 0], 4), 0xE6: ([0x61, 0x65, 0], [0, 0, 0], 4), 0xC6: ([0x61, 0x65, 0], [0, 0, 0], 5),
             0x153: ([0x6F, 0x65, 0], [0, 0, 0], 4), 0x152: ([0x6F, 0x65, 0], [0, 0, 0], 5), 0xF8: ([0x6F, 0, 0], [0x338, 0, 0], 0),
             0xD8: ([0x6F, 0, 0], [0x338, 0, 0], 1), 0x142: ([0x6C, 0, 0], [0x335, 0, 0], 0), 0x141: ([0x6C, 0, 0], [0x335, 0, 0], 1),
             0x111: ([0x64, 0, 0], [0x335, 0, 0], 0), 0x110: ([0x64, 0, 0], [0x335, 0, 0], 1), 0x127: ([0x68, 0, 0], [0x335, 0, 0], 0),
             0x126: ([0x68, 0, 0], [0x335, 0, 0], 1), 0x131: ([0x69, 0, 0], [0x307, 0, 0], 0), 0x3C2: ([0x3C3, 0, 0], [0, 0, 0], 2),
             0x1E9E: ([0x73, 0x73, 0], [0, 0, 0], 5)}
    rows = [r for r in rows if r[0] not in extra]
    for cp, (b, m, t) in extra.items():
        rows.append((cp, b, m, t))
    rows.sort()
    # Arabic presentation forms
    forms = {}
    lamalef = {}
    for cp in list(range(0xFB50, 0xFE00)) + list(range(0xFE70, 0xFF00)):
        try:
            d = ud.decomposition(chr(cp))
        except ValueError:
            continue
        if not d.startswith("<"):
            continue
        kind, *chars = d.split()
        chars = [int(c, 16) for c in chars]
        idx = {"<isolated>": 0, "<final>": 1, "<initial>": 2, "<medial>": 3}.get(kind)
        if idx is None:
            continue
        if len(chars) == 1:
            forms.setdefault(chars[0], [0, 0, 0, 0])
            if forms[chars[0]][idx] == 0:
                forms[chars[0]][idx] = cp
        elif len(chars) == 2 and chars[0] == 0x644 and chars[1] in (0x622, 0x623, 0x625, 0x627):
            lamalef.setdefault(chars[1], [0, 0])
            if idx in (0, 1):
                lamalef[chars[1]][idx] = cp
    ar = sorted((k, v) for k, v in forms.items() if 0x600 <= k <= 0x6FF or k == 0x200D)
    with open(OUT, "w", newline="\n") as f:
        f.write("// Made by tools/gen_unicode.py from Python %s's Unicode %s data. Do not edit.\n" % (sys.version.split()[0], ud.unidata_version))
        f.write("struct FoldRow { unsigned int cp; unsigned short base[3]; unsigned short marks[3]; unsigned char tert; };\n")
        f.write("static const FoldRow kFold[] = {\n")
        for cp, b, m, t in rows:
            f.write("{0x%X,{0x%X,0x%X,0x%X},{0x%X,0x%X,0x%X},%d},\n" % (cp, b[0], b[1], b[2], m[0], m[1], m[2], t))
        f.write("};\n")
        f.write("struct ArabicRow { unsigned short cp; unsigned short form[4]; };\n")
        f.write("static const ArabicRow kArabic[] = {\n")
        for cp, v in ar:
            f.write("{0x%X,{0x%X,0x%X,0x%X,0x%X}},\n" % (cp, v[0], v[1], v[2], v[3]))
        f.write("};\n")
        f.write("struct LamAlefRow { unsigned short alef; unsigned short form[2]; };\n")
        f.write("static const LamAlefRow kLamAlef[] = {\n")
        for cp, v in sorted(lamalef.items()):
            f.write("{0x%X,{0x%X,0x%X}},\n" % (cp, v[0], v[1]))
        f.write("};\n")
    print("fold %d, arabic %d, lam-alef %d" % (len(rows), len(ar), len(lamalef)))


if __name__ == "__main__":
    main()
