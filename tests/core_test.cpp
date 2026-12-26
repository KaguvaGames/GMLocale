// GMLocale core test: fixed checks of the CLDR side, and (with ICU or Foundation present) the CLDR side next to the system's
// results for many locales, to see where they differ.
//    tests/run.sh            fixed checks; prints FAILED lines and a checksum of all CLDR results
//    tests/run.sh compare    also the side-by-side table (system | cldr) with the share that matches
#include "lc_core.h"
#include "lc_sys.h"

#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>

using namespace gmlc;

static int gFails = 0, gChecks = 0;
static unsigned long long gHash = 1469598103934665603ull;
static void hash(const std::string& s)
{
    for (unsigned char c : s)
    {
        gHash ^= c;
        gHash *= 1099511628211ull;
    }
    gHash ^= 0xff;
    gHash *= 1099511628211ull;
}

static void check(const char* what, const std::string& got, const std::string& want)
{
    gChecks++;
    hash(got);
    if (got != want)
    {
        gFails++;
        printf("FAILED %s: got [%s] want [%s]\n", what, got.c_str(), want.c_str());
    }
}

static std::string num(const char* tag, double v, int style = StyleDecimal, const char* opts = "")
{
    return formatNumber(loc(tag), v, parseNumOpts(style, opts));
}

static Civil day(int y, int m, int d, int h = 0, int mi = 0, int s = 0)
{
    Civil c;
    c.year = y;
    c.month = m;
    c.day = d;
    c.hour = h;
    c.minute = mi;
    c.second = s;
    return civilFromGm(gmFromCivil(c));
}

int main(int argc, char** argv)
{
    bool compare = argc > 1 && strcmp(argv[1], "compare") == 0;
    // tags
    check("canon", canonicalTag("EN_us"), "en-US");
    check("canon posix", canonicalTag("de_DE.UTF-8@euro"), "de-DE");
    check("max zh-TW", maximize("zh-TW"), "zh-Hant-TW");
    check("max sr", maximize("sr"), "sr-Cyrl-RS");
    check("min", minimize("zh-Hant-TW"), "zh-TW");
    check("min en", minimize("en-Latn-US"), "en");
    check("data zh-TW", dataLocaleFor("zh-TW"), "zh-Hant");
    check("data pt-BR", dataLocaleFor("pt-BR"), "pt");
    check("data en-XX", dataLocaleFor("en-XX"), "en");
    check("negotiate", negotiate({"pt-PT", "en"}, {"en", "pt-BR", "es"}, "en"), "pt-BR");
    check("negotiate es-AR", negotiate({"es-AR"}, {"en", "es", "es-419"}, "en"), "es-419");
    check("negotiate none", negotiate({"ja"}, {"en", "fr"}, "en"), "en");
    check("autonym", autonym("es-MX"), "español (México)");
    check("autonym de", autonym("de"), "Deutsch");
    // plurals
    check("pl en 1", pluralName(pluralOf("en", 1, false)), "one");
    check("pl en 1.0", pluralName(plural("en", "1.0", false)), "other");
    check("pl ru 3", pluralName(pluralOf("ru", 3, false)), "few");
    check("pl ru 5", pluralName(pluralOf("ru", 5, false)), "many");
    check("pl ru 21", pluralName(pluralOf("ru", 21, false)), "one");
    check("pl ru 1.5", pluralName(pluralOf("ru", 1.5, false)), "other");
    check("pl ar 0", pluralName(pluralOf("ar", 0, false)), "zero");
    check("pl ar 2", pluralName(pluralOf("ar", 2, false)), "two");
    check("pl ar 11", pluralName(pluralOf("ar", 11, false)), "many");
    check("pl ar 103", pluralName(pluralOf("ar", 103, false)), "few");
    check("pl fr 1.5", pluralName(pluralOf("fr", 1.5, false)), "one");
    check("pl fr 1e6", pluralName(pluralOf("fr", 1000000, false)), "many");
    check("pl ja", pluralName(pluralOf("ja", 1, false)), "other");
    check("pl pl 22", pluralName(pluralOf("pl", 22, false)), "few");
    check("pl cy 3", pluralName(pluralOf("cy", 3, false)), "few");
    check("ord en 1", pluralName(pluralOf("en", 1, true)), "one");
    check("ord en 2", pluralName(pluralOf("en", 22, true)), "two");
    check("ord en 13", pluralName(pluralOf("en", 13, true)), "other");
    check("ord en 23", pluralName(pluralOf("en", 23, true)), "few");
    // numbers
    check("en num", num("en", 1234567.891), "1,234,567.891");
    check("en num round", num("en", 1.0005), "1.001");
    check("en 1.005 2", num("en", 1.005, StyleDecimal, "max=2"), "1.01");
    check("en -2.5 0", num("en", -2.5, StyleDecimal, "max=0"), "-3");
    check("de num", num("de", 1234567.891), "1.234.567,891");
    check("fr num", num("fr", 1234567.891), "1\xE2\x80\xAF" "234\xE2\x80\xAF" "567,891");
    check("es 1234", num("es", 1234), "1234");
    check("es 12345", num("es", 12345), "12.345");
    check("hi num", num("hi", 12345678), "1,23,45,678");
    check("ar-EG num", num("ar-EG", 1234.5), "\xD9\xA1\xD9\xAC\xD9\xA2\xD9\xA3\xD9\xA4\xD9\xAB\xD9\xA5");
    check("ar-EG latin", num("ar-EG", 1234.5, StyleDecimal, "latin=1"), "1,234.5");
    check("en pct", num("en", 0.256, StylePercent), "26%");
    check("de pct", num("de", 0.256, StylePercent), "26\xC2\xA0%");
    check("en usd", num("en", 1234.5, StyleCurrency, "cur=USD"), "$1,234.50");
    check("en -usd", num("en", -1234.5, StyleCurrency, "cur=USD"), "-$1,234.50");
    check("en acc", num("en", -5, StyleCurrency, "cur=USD;acc=1"), "($5.00)");
    check("de eur", num("de", 1234.5, StyleCurrency, "cur=EUR"), "1.234,50\xC2\xA0\xE2\x82\xAC");
    check("ja jpy", num("ja", 1234.5, StyleCurrency, "cur=JPY"), "\xEF\xBF\xA5" "1,235");
    check("en jpy", num("en", 1234.5, StyleCurrency, "cur=JPY"), "\xC2\xA5" "1,235");
    check("en-CA usd", num("en-CA", 5, StyleCurrency, "cur=USD"), "US$5.00");
    check("fr usd", num("fr", 5, StyleCurrency, "cur=USD"), "5,00\xC2\xA0$US");
    check("en code", num("en", 5, StyleCurrency, "cur=EUR;disp=code"), "EUR\xC2\xA0" "5.00");
    check("en compact", num("en", 1234, StyleCompactShort), "1.2K");
    check("en compact 12345", num("en", 12345, StyleCompactShort), "12K");
    check("en compact 999999", num("en", 999999, StyleCompactShort), "1M");
    check("en compact 1.5e9", num("en", 1.5e9, StyleCompactShort), "1.5B");
    check("en compact long", num("en", 1234, StyleCompactLong), "1.2 thousand");
    check("de compact", num("de", 1234567, StyleCompactShort), "1,2\xC2\xA0Mio.");
    check("ja compact", num("ja", 12345, StyleCompactShort), "1.2\xE4\xB8\x87");
    check("ja compact 1234", num("ja", 1234, StyleCompactShort), "1234");
    check("en sci", num("en", 12345, StyleScientific), "1.235E4");
    check("en sign", num("en", 5, StyleDecimal, "sign=always"), "+5");
    check("en min2", num("en", 5, StyleDecimal, "min=2"), "5.00");
    check("en nogroup", num("en", 12345, StyleDecimal, "group=0"), "12345");
    check("en sig", num("en", 123456, StyleDecimal, "sig=2"), "120,000");
    check("en inf", num("en", INFINITY), "\xE2\x88\x9E");
    check("en -0", num("en", -0.0), "0");
    double v = 0;
    check("parse de", (parseNumber(loc("de"), "1.234,5", v), std::to_string(v)), "1234.500000");
    check("parse ar", (parseNumber(loc("ar-EG"), "\xD9\xA3\xD9\xAB\xD9\xA5", v), std::to_string(v)), "3.500000");
    check("parse pct", (parseNumber(loc("fr"), "25\xC2\xA0%", v), std::to_string(v)), "0.250000");
    check("parse usd", (parseNumber(loc("en"), "-$1,234.50", v), std::to_string(v)), "-1234.500000");
    // dates
    Civil c = day(2026, 12, 25, 14, 5, 9);
    check("weekday", std::to_string(c.weekday), "5");
    check("en full", formatDate(loc("en"), c, DateFull, DateNone), "Friday, December 25, 2026");
    check("en short", formatDate(loc("en-US"), c, DateShort, DateShort), "12/25/26, 2:05\xE2\x80\xAFPM");
    check("en-GB short", formatDate(loc("en-GB"), c, DateShort, DateNone), "25/12/2026");
    check("de medium", formatDate(loc("de"), c, DateMedium, DateMedium), "25.12.2026, 14:05:09");
    check("fr long", formatDate(loc("fr"), c, DateLong, DateNone), "25 d\xC3\xA9" "cembre 2026");
    check("ja full", formatDate(loc("ja"), c, DateFull, DateNone), "2026\xE5\xB9\xB4" "12\xE6\x9C\x88" "25\xE6\x97\xA5\xE9\x87\x91\xE6\x9B\x9C\xE6\x97\xA5");
    check("en time full", formatDate(loc("en"), c, DateNone, DateFull), "2:05:09\xE2\x80\xAFPM");
    check("es time full", formatDate(loc("es"), c, DateNone, DateFull), "14:05:09");
    check("en sk yMMMd", formatSkeleton(loc("en"), c, "yMMMd"), "Dec 25, 2026");
    check("fr sk yMMMd", formatSkeleton(loc("fr"), c, "yMMMd"), "25 d\xC3\xA9" "c. 2026");
    check("en sk jm", formatSkeleton(loc("en-US"), c, "jm"), "2:05\xE2\x80\xAFPM");
    check("de sk jm", formatSkeleton(loc("de"), c, "jm"), "14:05");
    check("gm round trip", std::to_string(civilFromGm(gmFromCivil(c)).minute), "5");
    check("month", monthName(loc("ru"), 3, 0, true), "\xD0\xBC\xD0\xB0\xD1\x80\xD1\x82");
    // relative
    check("rel en", formatRelative(loc("en"), -3, UnitMinute, 0, false), "3 minutes ago");
    check("rel en in", formatRelative(loc("en"), 1, UnitDay, 0, false), "in 1 day");
    check("rel en auto", formatRelative(loc("en"), -1, UnitDay, 0, true), "yesterday");
    check("rel en short", formatRelative(loc("en"), -2, UnitHour, 1, false), "2 hr. ago");
    check("rel ru", formatRelative(loc("ru"), -5, UnitMinute, 0, false), "5 \xD0\xBC\xD0\xB8\xD0\xBD\xD1\x83\xD1\x82 \xD0\xBD\xD0\xB0\xD0\xB7\xD0\xB0\xD0\xB4");
    double rv;
    int ru;
    relativeUnitFor(-200, rv, ru);
    check("rel pick", std::to_string((int)rv) + "/" + std::to_string(ru), "-3/6");
    // lists
    check("list en", formatList(loc("en"), {"a", "b", "c"}, 0), "a, b, and c");
    check("list en or", formatList(loc("en"), {"a", "b", "c"}, 1), "a, b, or c");
    check("list en 2", formatList(loc("en"), {"a", "b"}, 0), "a and b");
    check("list es e", formatList(loc("es"), {"agua", "hilo"}, 0), "agua e hilo");
    check("list es hie", formatList(loc("es"), {"agua", "hielo"}, 0), "agua y hielo");
    check("list es y", formatList(loc("es"), {"agua", "hierba"}, 0), "agua y hierba");
    check("list es u", formatList(loc("es"), {"uno", "otro"}, 1), "uno u otro");
    check("list he", formatList(loc("he"), {"\xD7\x90", "B"}, 0), "\xD7\x90 \xD7\x95-B");
    check("list de", formatList(loc("de"), {"a", "b", "c"}, 0), "a, b und c");
    // sorting
    auto cmp = [](const char* tag, const char* a, const char* b, int s = StrengthTertiary, bool n = false)
    { return std::to_string(compareText(loc(tag), a, b, s, n)); };
    check("sort a<B", cmp("en", "apple", "Banana"), "-1");
    check("sort a<A", cmp("en", "a", "A"), "-1");
    check("sort a=A primary", cmp("en", "a", "A", StrengthPrimary), "0");
    check("sort e<\xC3\xA9", cmp("en", "e", "\xC3\xA9"), "-1");
    check("sort \xC3\xA9<f", cmp("en", "\xC3\xA9", "f"), "-1");
    check("sort sv \xC3\xA4>z", cmp("sv", "\xC3\xA4", "z"), "1");
    check("sort de \xC3\xA4<z", cmp("de", "\xC3\xA4", "z"), "-1");
    check("sort es \xC3\xB1>nz", cmp("es", "\xC3\xB1", "nz"), "1");
    check("sort cs ch>h", cmp("cs", "chata", "hrad"), "1");
    check("sort num", cmp("en", "item 10", "item 2", StrengthTertiary, true), "1");
    check("sort plain", cmp("en", "item 10", "item 2"), "-1");
    check("sort tr", cmp("tr", "\xC4\xB1", "i"), "-1");
    check("sort dotless", cmp("en", "item", "\xC4\xB1rmak"), "-1");
    check("sort ru cyrillic first", cmp("ru", "zebra", "\xD0\xB5\xD0\xB6"), "1");
    check("sort en latin first", cmp("en", "zebra", "\xD0\xB5\xD0\xB6"), "-1");
    check("sort kana", cmp("ja", "\xE3\x81\x8B", "\xE3\x82\xAB", StrengthPrimary), "0");
    // bidi
    check("bidi dir", std::to_string(bidiDirection("123 \xD8\xB3\xD9\x84\xD8\xA7\xD9\x85")), "2");
    check("bidi visual", bidiVisual("abc \xD7\x90\xD7\x91\xD7\x92 def", 0, false), "abc \xD7\x92\xD7\x91\xD7\x90 def");
    check("bidi rtl base", bidiVisual("\xD7\x90\xD7\x91 12 cd", 2, false), "cd 12 \xD7\x91\xD7\x90");
    check("bidi mirror", bidiVisual("\xD7\x90(\xD7\x91)", 2, false), "(\xD7\x91)\xD7\x90");
    check("shape", shapeArabic("\xD9\x84\xD8\xA7"), "\xEF\xBB\xBB");
    check("shape bsm", shapeArabic("\xD8\xA8\xD8\xB3\xD9\x85"), "\xEF\xBA\x91\xEF\xBA\xB4\xEF\xBB\xA2");
    int base = 0;
    auto runs = bidiRuns("Hello \xD8\xB9\xD8\xB1\xD8\xA8\xD9\x8A 2026!", 0, base);
    check("runs n", std::to_string(runs.size()), "4");

    printf("CLDR checks: %d, failed: %d, checksum %016llx\n", gChecks, gFails, gHash);

    if (compare)
    {
        printf("\nsystem: %s\n", sys::backendName().c_str());
        const char* tags[] = {"en-US", "en-GB", "en-IN", "de-DE", "fr-FR", "es-ES", "es-MX", "it-IT", "pt-BR", "pt-PT", "nl-NL", "sv-SE",
                              "pl-PL", "cs-CZ", "ru-RU", "uk-UA", "tr-TR", "el-GR", "ar-EG", "ar-SA", "fa-IR", "he-IL", "hi-IN", "bn-BD",
                              "th-TH", "vi-VN", "id-ID", "ja-JP", "ko-KR", "zh-CN", "zh-TW", "sr-Latn", "fil-PH", "sw-KE"};
        int same = 0, total = 0;
        auto row = [&](const std::string& what, const std::string& tag, bool got, const std::string& s, const std::string& c)
        {
            if (!got)
                return;
            total++;
            bool eq = s == c;
            same += eq;
            printf("%s %-7s %-10s | %s | %s\n", eq ? "  " : "!=", tag.c_str(), what.c_str(), s.c_str(), c.c_str());
        };
        for (const char* t : tags)
        {
            const Loc& l = loc(t);
            std::string s;
            NumOpts o;
            row("number", t, sys::formatNumber(t, -1234567.891, o, s), s, formatNumber(l, -1234567.891, o));
            o = parseNumOpts(StylePercent, "");
            row("percent", t, sys::formatNumber(t, 0.256, o, s), s, formatNumber(l, 0.256, o));
            o = parseNumOpts(StyleCurrency, "cur=EUR");
            row("eur", t, sys::formatNumber(t, 1234.5, o, s), s, formatNumber(l, 1234.5, o));
            o = parseNumOpts(StyleCurrency, "cur=USD");
            row("usd", t, sys::formatNumber(t, -1234.5, o, s), s, formatNumber(l, -1234.5, o));
            std::string cur = regionCurrency(l.region);
            o = parseNumOpts(StyleCurrency, ("cur=" + cur).c_str());
            row("local " + cur, t, sys::formatNumber(t, 1234.5, o, s), s, formatNumber(l, 1234.5, o));
            o = parseNumOpts(StyleCompactShort, "");
            row("compact", t, sys::formatNumber(t, 1234567, o, s), s, formatNumber(l, 1234567, o));
            row("compact2", t, sys::formatNumber(t, 1234, o, s), s, formatNumber(l, 1234, o));
            o = parseNumOpts(StyleCompactLong, "");
            row("compactL", t, sys::formatNumber(t, 25000, o, s), s, formatNumber(l, 25000, o));
            for (int ds = 0; ds < 4; ds++)
                row(std::string("date") + std::to_string(ds), t, sys::formatDate(t, c, ds, -1, s), s, formatDate(l, c, ds, -1));
            for (int ts = 0; ts < 4; ts++)
                row(std::string("time") + std::to_string(ts), t, sys::formatDate(t, c, -1, ts, s), s, formatDate(l, c, -1, ts));
            row("dt med", t, sys::formatDate(t, c, 2, 3, s), s, formatDate(l, c, 2, 3));
            for (const char* sk : {"yMMMd", "MMMEd", "yMMMM", "jm", "Hms", "MMMMd"})
                row(sk, t, sys::formatSkeleton(t, c, sk, s), s, formatSkeleton(l, c, sk));
            row("rel -3m", t, sys::formatRelative(t, -3, UnitMinute, 0, false, s), s, formatRelative(l, -3, UnitMinute, 0, false));
            row("rel +2d", t, sys::formatRelative(t, 2, UnitDay, 0, false, s), s, formatRelative(l, 2, UnitDay, 0, false));
            row("rel -1d w", t, sys::formatRelative(t, -1, UnitDay, 0, true, s), s, formatRelative(l, -1, UnitDay, 0, true));
            row("rel -5h s", t, sys::formatRelative(t, -5, UnitHour, 1, false, s), s, formatRelative(l, -5, UnitHour, 1, false));
            row("list", t, sys::formatList(t, {"A", "B", "C"}, 0, s), s, formatList(l, {"A", "B", "C"}, 0));
            row("list or", t, sys::formatList(t, {"A", "B", "C"}, 1, s), s, formatList(l, {"A", "B", "C"}, 1));
        }
        printf("\nsame: %d of %d\n", same, total);
        // sorting: words of several languages, system vs ours
        const char* words[] = {"zebra", "Apfel", "apple", "\xC3\xA4pple", "\xC3\xB6l", "Zoo", "\xC3\xA9t\xC3\xA9", "ete", "\xC3\xB1u", "nube",
                               "chata", "hrad", "item 10", "item 2", "\xC4\xB1rmak", "irmak", "\xC5\x82\xC3\xB3" "d\xC5\xBA", "lody",
                               "\xC3\xA5r", "\xD0\xB5\xD0\xB6", "\xD1\x91\xD0\xB6", "\xD0\xB5\xD0\xBB\xD1\x8C"};
        int sameCmp = 0, totalCmp = 0;
        for (const char* t : {"en", "de", "sv", "es", "cs", "tr", "pl", "fr", "ru", "da"})
        {
            for (const char* a : words)
                for (const char* b : words)
                {
                    int r = 0;
                    if (!sys::compare(t, a, b, StrengthTertiary, false, r))
                        continue;
                    int m = compareText(loc(t), a, b, StrengthTertiary, false);
                    totalCmp++;
                    if (r == m)
                        sameCmp++;
                    else if (strcmp(a, b) < 0)
                        printf("!= sort %s: [%s] vs [%s]: system %d, ours %d\n", t, a, b, r, m);
                }
        }
        printf("sort same: %d of %d\n", sameCmp, totalCmp);
    }
    return gFails ? 1 : 0;
}
