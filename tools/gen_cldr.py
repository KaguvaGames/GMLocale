"""Makes GMLocale's built-in CLDR data (the fallback that gives the same results on every platform).

    python tools/gen_cldr.py <folder with the unpacked CLDR JSON packages>

The folder holds cldr-core, cldr-numbers-full, cldr-dates-full, cldr-misc-full and cldr-localenames-full (version 49.1.0, from
the npm registry, each unpacked into a folder of its own name). Writes src/core/lc_data.inc (a byte array) and prints the size.
Options: --locales en,fr,ar-EG   only these locales (and their parents), for a smaller library.

The data is text: one block per locale, "@tag<TAB>parent", then "key<TAB>value" lines. A locale keeps only the values that differ
from its parent's, so regional locales (en-GB, es-MX, ar-EG) cost little. The block "@@" holds the data that isn't per locale:
plural rules, digits of numbering systems, currency digits, the currency, first weekday, measurement system and hour cycle of
each region, and likely subtags.
"""
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
OUT = os.path.join(ROOT, "source", "GMLocale_gml", "extensions", "GMLocale", "source", "src", "core", "lc_data.inc")
SEP = "\x1f"  # between the parts of one value

SKELETONS = ["d", "E", "Ed", "h", "H", "hm", "Hm", "hms", "Hms", "ms", "M", "Md", "MEd", "MMM", "MMMd", "MMMEd", "MMMMd",
             "MMMMEd", "y", "yM", "yMd", "yMEd", "yMMM", "yMMMd", "yMMMEd", "yMMMM", "yMMMMd", "yMMMMEd", "Ehm", "EHm", "Ehms",
             "EHms"]
UNITS = ["year", "month", "week", "day", "hour", "minute", "second"]
WIDTHS = {"long": "", "short": "-short"}  # narrow: mostly the same as short, and costs 150 KB
COUNTS = ["zero", "one", "two", "few", "many", "other"]


def load(path):
    with open(path, encoding="utf-8") as f:
        return json.load(f)


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    only = None
    for a in sys.argv[1:]:
        if a.startswith("--locales="):
            only = set(a.split("=", 1)[1].split(","))
    src = args[0] if args else r"C:\gmwork\gmlocale\x"
    P = lambda *p: os.path.join(src, *p)
    core = P("cldr-core", "package")
    cov = load(os.path.join(core, "coverageLevels.json"))["effectiveCoverageLevels"]
    locales = sorted(k for k, v in cov.items() if v == "modern" and k != "und")
    parents_tbl = load(os.path.join(core, "supplemental", "parentLocales.json"))["supplemental"]["parentLocales"]["parentLocale"]
    avail = set(os.listdir(P("cldr-numbers-full", "package", "main")))

    def parent_of(tag):
        if tag in parents_tbl:
            p = parents_tbl[tag]
            return "root" if p in ("root", "und") else p
        if "-" in tag:
            return tag.rsplit("-", 1)[0]
        return "root"

    if only:
        want = set()
        for t in only:
            while t not in ("root", None) and t not in want:
                want.add(t)
                t = parent_of(t)
        want.discard("und")
        locales = [t for t in locales if t in want] + sorted(t for t in want if t not in locales and t in avail)
    # a parent that isn't in the list (for example "en-001" of "en-GB" is in, "az-Latn" is in) must be there
    changed = True
    while changed:
        changed = False
        for t in list(locales):
            p = parent_of(t)
            if p != "root" and p not in locales and p in avail:
                locales.append(p)
                changed = True
    locales = sorted(set(locales))

    names_en = load(P("cldr-localenames-full", "package", "main", "en", "languages.json"))["main"]["en"]["localeDisplayNames"]["languages"]

    def resolved(tag):
        d = {}
        num = load(P("cldr-numbers-full", "package", "main", tag, "numbers.json"))["main"][tag]["numbers"]
        ns = num["defaultNumberingSystem"]
        d["ns"] = ns
        d["mgd"] = str(num.get("minimumGroupingDigits", "1"))
        systems = [ns] + (["latn"] if ns != "latn" else [])
        for s in systems:
            sym = num.get("symbols-numberSystem-" + s)
            if not sym:
                continue
            d["sym." + s] = SEP.join(sym.get(k, "") for k in
                                     ["decimal", "group", "percentSign", "plusSign", "minusSign", "exponential", "perMille",
                                      "infinity", "nan", "approximatelySign", "timeSeparator"])
            dec = num["decimalFormats-numberSystem-" + s]
            d["dec." + s] = dec["standard"]
            for width, key in (("short", "cs."), ("long", "cl.")):
                tbl = dec.get(width, {}).get("decimalFormat", {})
                parts = []
                for k, v in tbl.items():
                    if "-alt-" in k:
                        continue
                    mag, _, cnt = k.split("-")
                    parts.append("%d.%s=%s" % (len(mag) - 1, cnt, v))
                d[key + s] = SEP.join(parts)
            d["pct." + s] = num["percentFormats-numberSystem-" + s]["standard"]
            cur = num["currencyFormats-numberSystem-" + s]
            d["cur." + s] = cur["standard"]
            d["acc." + s] = cur.get("accounting", cur["standard"])
            if "standard-alphaNextToNumber" in cur:
                d["cura." + s] = cur["standard-alphaNextToNumber"]
            misc = num.get("miscPatterns-numberSystem-" + s, {})
            if "approximately" in misc:
                d["approx." + s] = misc["approximately"]
        curs = load(P("cldr-numbers-full", "package", "main", tag, "currencies.json"))["main"][tag]["numbers"]["currencies"]
        for code, c in curs.items():
            sym = c.get("symbol", code)
            nar = c.get("symbol-alt-narrow", sym)
            d["c." + code] = sym if nar == sym else sym + SEP + nar
        g = load(P("cldr-dates-full", "package", "main", tag, "ca-gregorian.json"))["main"][tag]["dates"]["calendars"]["gregorian"]
        for ctx, c in (("format", "f"), ("stand-alone", "s")):
            for width, w in (("abbreviated", "a"), ("wide", "w"), ("narrow", "n")):
                d["M.%s.%s" % (c, w)] = SEP.join(g["months"][ctx][width][str(i)] for i in range(1, 13))
            for width, w in (("abbreviated", "a"), ("wide", "w"), ("narrow", "n"), ("short", "s")):
                d["D.%s.%s" % (c, w)] = SEP.join(g["days"][ctx][width][k] for k in ["sun", "mon", "tue", "wed", "thu", "fri", "sat"])
        dp = g["dayPeriods"]["format"]["abbreviated"]
        d["ap"] = dp["am"] + SEP + dp["pm"]
        d["era"] = g["eras"]["eraAbbr"]["0"] + SEP + g["eras"]["eraAbbr"]["1"]
        for st in ("full", "long", "medium", "short"):
            d["df." + st] = g["dateFormats"][st]
            d["tf." + st] = g["timeFormats"][st]
            d["dtf." + st] = g["dateTimeFormats"][st]
        av = g["dateTimeFormats"]["availableFormats"]
        for sk in SKELETONS:
            if sk in av:
                d["sk." + sk] = av[sk]
        fields = load(P("cldr-dates-full", "package", "main", tag, "dateFields.json"))["main"][tag]["dates"]["fields"]
        for u in UNITS:
            for width, suf in WIDTHS.items():
                f = fields.get(u + suf)
                if not f:
                    continue
                parts = []
                for dirn, key in (("f", "relativeTime-type-future"), ("p", "relativeTime-type-past")):
                    for n in COUNTS:
                        v = f.get(key, {}).get("relativeTimePattern-count-" + n)
                        if v is not None:
                            parts.append("%s.%s=%s" % (dirn, n, v))
                for off in ("-2", "-1", "0", "1", "2"):
                    v = f.get("relative-type-" + off)
                    if v is not None:
                        parts.append("%s=%s" % (off, v))
                if "displayName" in f:
                    parts.append("name=" + f["displayName"])
                d["r.%s.%s" % (u, width)] = SEP.join(parts)
        lp = load(P("cldr-misc-full", "package", "main", tag, "listPatterns.json"))["main"][tag]["listPatterns"]
        for kind in ("standard", "or", "unit", "standard-short"):
            p = lp.get("listPattern-type-" + kind)
            if p:
                d["l." + kind] = SEP.join(p[k] for k in ("start", "middle", "end", "2"))
        lay = load(P("cldr-misc-full", "package", "main", tag, "layout.json"))["main"][tag]["layout"]["orientation"]
        d["rtl"] = "1" if lay["characterOrder"] == "right-to-left" else "0"
        ln = P("cldr-localenames-full", "package", "main", tag)
        if os.path.isdir(ln):
            langs = load(os.path.join(ln, "languages.json"))["main"][tag]["localeDisplayNames"]["languages"]
            terr = load(os.path.join(ln, "territories.json"))["main"][tag]["localeDisplayNames"]["territories"]
            scr = load(os.path.join(ln, "scripts.json"))["main"][tag]["localeDisplayNames"]["scripts"]
            ldn = load(os.path.join(ln, "localeDisplayNames.json"))["main"][tag]["localeDisplayNames"]
            pat = ldn["localeDisplayPattern"]["localePattern"]
            parts = tag.split("-")
            lang = parts[0]
            name = langs.get(lang, lang)  # standard names as ICU gives them: "español (México)", not "español de México"
            extra = []
            for p in parts[1:]:
                if len(p) == 4 and p.isalpha():
                    extra.append(scr.get(p, p))
                elif (len(p) == 2 and p.isalpha()) or (len(p) == 3 and p.isdigit()):
                    extra.append(terr.get(p, p))
                else:
                    extra.append(p)
            if extra:
                sepr = ldn["localeDisplayPattern"]["localeSeparator"]
                joined = extra[0]
                for e in extra[1:]:
                    joined = sepr.replace("{0}", joined).replace("{1}", e)
                name = pat.replace("{0}", name).replace("{1}", joined)
            d["name"] = name
        return d

    data = {}
    for t in locales:
        data[t] = resolved(t)
    # the root: the values of "en" for keys every locale needs, so a lookup always ends with something
    root_like = dict(data["en"])

    def full_chain(tag):
        chain = []
        while tag != "root":
            chain.append(tag)
            tag = parent_of(tag)
            if tag not in data:
                break
        return chain

    out = []
    # global block
    supp = os.path.join(core, "supplemental")
    G = {}
    for kind, file, key in (("plural", "plurals.json", "plurals-type-cardinal"), ("ordinal", "ordinals.json", "plurals-type-ordinal")):
        tbl = load(os.path.join(supp, file))["supplemental"][key]
        for lang, rules in tbl.items():
            parts = []
            for k, v in rules.items():
                cat = k.replace("pluralRule-count-", "")
                if cat == "other":
                    continue
                cond = v.split("@")[0].strip()
                parts.append("%s:%s" % (cat, cond))
            G["%s.%s" % (kind, lang)] = ";".join(parts)
    nsys = load(os.path.join(supp, "numberingSystems.json"))["supplemental"]["numberingSystems"]
    used_ns = set()
    for t in data.values():
        used_ns.add(t["ns"])
    for k, v in nsys.items():
        if v.get("_type") == "numeric" and (k in used_ns or k in ("latn", "arab", "arabext", "deva", "beng", "thai", "mymr", "tibt", "hanidec", "fullwide", "olck", "mtei", "adlm", "cakm", "nkoo", "rohg")):
            G["digits." + k] = v["_digits"]
    cd = load(os.path.join(supp, "currencyData.json"))["supplemental"]["currencyData"]
    for code, f in cd["fractions"].items():
        if code == "DEFAULT":
            continue
        dig = f.get("_digits", "2")
        cash = f.get("_cashDigits", dig)
        rnd = f.get("_cashRounding", "0")
        if dig != "2" or cash != dig or rnd != "0":
            G["curdig." + code] = "%s,%s,%s" % (dig, cash, rnd)
    for region, lst in cd["region"].items():
        cur = None
        for entry in lst:
            for code, info in entry.items():
                if "_to" not in info and info.get("_tender", "true") != "false":
                    cur = code
        if cur:
            G["regcur." + region] = cur
    wd = load(os.path.join(supp, "weekData.json"))["supplemental"]["weekData"]
    days = {"sun": "0", "mon": "1", "tue": "2", "wed": "3", "thu": "4", "fri": "5", "sat": "6"}
    for region, day in wd["firstDay"].items():
        if "-alt-" not in region:
            G["firstday." + region] = days[day]
    for region, n in wd["minDays"].items():
        G["mindays." + region] = n
    md = load(os.path.join(supp, "measurementData.json"))["supplemental"]["measurementData"]["measurementSystem"]
    for region, v in md.items():
        if "-alt-" not in region and v != "metric":
            G["measure." + region] = v
    td = load(os.path.join(supp, "timeData.json"))["supplemental"]["timeData"]
    for k, v in td.items():
        region = k.split("_")[-1] if "_" in k else k
        if "_" in k:
            continue  # language-specific entries (ca_ES): the region's is enough
        G["hour." + region] = v["_preferred"]
    likely = load(os.path.join(supp, "likelySubtags.json"))["supplemental"]["likelySubtags"]
    langs_we_have = set(t.split("-")[0] for t in data)
    for k, v in likely.items():
        lang = k.split("-")[0]
        if lang in langs_we_have or lang == "und":
            G["likely." + k] = v
    for lang in langs_we_have:
        if lang in names_en:
            G["en." + lang] = names_en[lang]
    G["version"] = load(os.path.join(core, "package.json"))["version"]

    def block(tag, parent, kv):
        lines = ["@%s\t%s" % (tag, parent)]
        for k in sorted(kv):
            v = kv[k]
            assert "\t" not in v and "\n" not in v, (tag, k, v)
            lines.append("%s\t%s" % (k, v))
        return "\n".join(lines)

    out.append(block("@", "", G))
    out.append(block("root", "", root_like))
    for t in locales:
        p = parent_of(t)
        if p not in data:
            p = "root"
        base = data[p] if p != "root" else root_like
        # values that differ from the (fully resolved) parent; a key the parent lacks but root has must be compared to root
        kv = {}
        for k, v in data[t].items():
            pv = base.get(k)
            if pv is None and p != "root":
                # the parent may inherit it from further up
                q = parent_of(p)
                while pv is None and q != "root" and q in data:
                    pv = data[q].get(k)
                    q = parent_of(q)
                if pv is None:
                    pv = root_like.get(k)
            if v != pv:
                kv[k] = v
        out.append(block(t, p, kv))
    blob = ("\n".join(out) + "\n").encode("utf-8")
    with open(OUT, "w", newline="\n") as f:
        f.write("// Made by tools/gen_cldr.py from CLDR %s (Unicode licence). Do not edit.\n" % G["version"])
        f.write("static const unsigned int kLcDataSize = %d;\n" % len(blob))
        f.write("static const unsigned char kLcData[] = {\n")
        for i in range(0, len(blob), 40):
            f.write(",".join(str(b) for b in blob[i:i + 40]) + ",\n")
        f.write("0};\n")
    import zlib
    print("locales %d, data %d bytes, deflated %d bytes" % (len(locales), len(blob), len(zlib.compress(blob, 9))))
    with open(os.path.join(src, "lc_data.txt"), "wb") as f:
        f.write(blob)


if __name__ == "__main__":
    main()
