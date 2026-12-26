// GMLocale: its own sorting (used when the system has no collator, or in CLDR mode), bidi runs with SheenBidi, and Arabic joining
// for text drawers that don't join letters themselves (GameMaker's draw_text).
//
// The sorting follows the Unicode Collation Algorithm's shape without its 1.5 MB table: three levels (letters, accents, case), base
// letters from Unicode decompositions, digits by value, a few dozen language rules (å after z in Swedish, ñ after n in Spanish, ch
// after h in Czech, ...). It agrees with ICU on ordinary words of the languages it has rules for; it is not a full collator
// (no pinyin for Chinese, no Japanese kanji readings): the README says which results can differ.
#include "lc_core.h"

#include "gmlc_sheenbidi.h"

#include <algorithm>
#include <map>
#include <memory>
#include <mutex>

namespace gmlc
{

namespace
{
#include "lc_unicode.inc"

const FoldRow* foldOf(char32_t c)
{
    size_t lo = 0, hi = sizeof(kFold) / sizeof(kFold[0]);
    while (lo < hi)
    {
        size_t mid = (lo + hi) / 2;
        if (kFold[mid].cp < c)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo < sizeof(kFold) / sizeof(kFold[0]) && kFold[lo].cp == c ? &kFold[lo] : nullptr;
}

// A folded text unit: base letter(s), accents, tertiary class
struct Unit
{
    char32_t base[3] = {0, 0, 0};
    char32_t marks[3] = {0, 0, 0};
    int tert = 0;
    char32_t orig = 0;
};

bool isDiacritic(char32_t c)
{
    return (c >= 0x300 && c <= 0x36F) || (c >= 0x1AB0 && c <= 0x1AFF) || (c >= 0x1DC0 && c <= 0x1DFF) || (c >= 0x20D0 && c <= 0x20FF) ||
           (c >= 0xFE20 && c <= 0xFE2F) || (c >= 0x591 && c <= 0x5C7) || (c >= 0x64B && c <= 0x65F) || c == 0x670 || c == 0x3099 ||
           c == 0x309A;
}

std::vector<Unit> unitsOf(std::u32string_view t, bool turkish)
{
    std::vector<Unit> out;
    out.reserve(t.size());
    for (size_t i = 0; i < t.size(); i++)
    {
        char32_t c = t[i];
        if (isDiacritic(c) && !out.empty())
        {
            // a combining accent joins the letter before it
            Unit& u = out.back();
            for (auto& m : u.marks)
                if (m == 0)
                {
                    m = c;
                    break;
                }
            continue;
        }
        Unit u;
        u.orig = c;
        if (turkish && (c == 'I' || c == 0x130 || c == 0x131))
        {
            // Turkish and Azerbaijani: I/ı and İ/i are the two letters
            u.base[0] = (c == 0x130) ? 'i' : 0x131;
            u.tert = (c == 'I' || c == 0x130) ? 1 : 0;
            out.push_back(u);
            continue;
        }
        if (const FoldRow* f = foldOf(c))
        {
            for (int k = 0; k < 3; k++)
            {
                u.base[k] = f->base[k];
                u.marks[k] = f->marks[k];
            }
            u.tert = f->tert;
        }
        else if (c >= 'A' && c <= 'Z')
        {
            u.base[0] = c + 32;
            u.tert = 1;
        }
        else
            u.base[0] = c;
        out.push_back(u);
    }
    return out;
}

// Language rules: "&anchor<x<y" puts x and y right after anchor as letters of their own. Keys are folded (base + accents).
struct Tailor
{
    std::vector<std::pair<std::vector<Unit>, std::pair<char32_t, int>>> items; // folded key -> (anchor base, step)
};

const char* rulesFor(const std::string& lang, const std::string& script)
{
    static const std::map<std::string, const char*> rules = {
        {"sv", "&z<å<ä<ö &ä=æ &ö=ø"}, {"fi", "&z<å<ä<ö &ä=æ &ö=ø"}, {"da", "&z<æ<ø<å &æ=ä &ø=ö"}, {"no", "&z<æ<ø<å &æ=ä &ø=ö"},
        {"nn", "&z<æ<ø<å &æ=ä &ø=ö"}, {"es", "&n<ñ"}, {"gl", "&n<ñ"}, {"eu", "&n<ñ"}, {"tr", "&c<ç &g<ğ &h<ı &o<ö &s<ş &u<ü"},
        {"az", "&c<ç &e<ə &g<ğ &h<ı &o<ö &s<ş &u<ü"}, {"pl", "&a<ą &c<ć &e<ę &l<ł &n<ń &o<ó &s<ś &z<ź<ż"},
        {"cs", "&c<č &h<ch &r<ř &s<š &z<ž"}, {"sk", "&a<ä &c<č &h<ch &o<ô &r<ř &s<š &z<ž"},
        {"hr", "&c<č<ć &d<dž<đ &l<lj &n<nj &s<š &z<ž"}, {"bs", "&c<č<ć &d<dž<đ &l<lj &n<nj &s<š &z<ž"},
        {"sl", "&c<č &s<š &z<ž"}, {"et", "&s<š<z<ž &w<õ<ä<ö<ü"}, {"lt", "&c<č &s<š &z<ž"},
        {"lv", "&c<č &g<ģ &k<ķ &l<ļ &n<ņ &s<š &z<ž"}, {"ro", "&a<ă<â &i<î &s<ș &t<ț &ș=ş &ț=ţ"},
        {"hu", "&c<cs &d<dz<dzs &g<gy &l<ly &n<ny &o<ö &s<sz &t<ty &u<ü &z<zs"}, {"is", "&a<á &d<ð &e<é &i<í &o<ó &u<ú &y<ý &z<þ<æ<ö"},
        {"vi", "&a<ă<â &d<đ &e<ê &o<ô<ơ &u<ư"}, {"cy", "&c<ch &d<dd &f<ff &g<ng &l<ll &p<ph &r<rh &t<th"},
        {"sq", "&c<ç &d<dh &e<ë &g<gj &l<ll &n<nj &r<rr &s<sh &t<th &x<xh &z<zh"}, {"uk", "&г<ґ &е<є &и<і<ї"},
        {"be", "&е<ё &у<ў"}, {"fa", "&ب<پ &ج<چ &ز<ژ &ق<ک<گ &ن<و<ه<ی"}, {"ku", "&ب<پ &ج<چ &ز<ژ"},
        {"de", ""}, {"en", ""}};
    if (lang == "sr" && script == "Latn")
        return "&c<č<ć &d<dž<đ &l<lj &n<nj &s<š &z<ž";
    auto it = rules.find(lang);
    return it == rules.end() ? "" : it->second;
}

const Tailor& tailorFor(const std::string& lang, const std::string& script)
{
    static std::mutex m;
    static std::map<std::string, std::unique_ptr<Tailor>> cache;
    std::lock_guard<std::mutex> lock(m);
    std::string key = lang + "-" + script;
    auto it = cache.find(key);
    if (it != cache.end())
        return *it->second;
    auto t = std::make_unique<Tailor>();
    // the language's rules first (they win over the root's for the same letter), then the root's: ı, ð, þ are letters of their own
    std::string rules = std::string(rulesFor(lang, script)) + " &d<ð &i<ı &z<þ";
    bool turkish = lang == "tr" || lang == "az";
    // "&a<b<c" and "&b=x" (x sorts as b)
    for (const auto& chunk : split(rules, ' '))
    {
        if (chunk.size() < 2 || chunk[0] != '&')
            continue;
        std::u32string c32 = toU32(std::string_view(chunk).substr(1));
        size_t i = 0;
        std::u32string anchor;
        while (i < c32.size() && c32[i] != '<' && c32[i] != '=')
            anchor += c32[i++];
        if (i < c32.size() && c32[i] == '=')
        {
            std::u32string target = c32.substr(i + 1);
            // x sorts exactly as anchor (already tailored or plain)
            auto a = unitsOf(anchor, turkish);
            std::pair<char32_t, int> w{a.empty() ? 0 : a[0].base[0], 0};
            for (const auto& item : t->items)
                if (item.first.size() == a.size() && !a.empty() && item.first[0].base[0] == a[0].base[0] &&
                    item.first[0].marks[0] == a[0].marks[0])
                    w = item.second;
            t->items.push_back({unitsOf(target, turkish), w});
            continue;
        }
        auto a = unitsOf(anchor, turkish);
        char32_t base = a.empty() ? 0 : a[0].base[0];
        int step = 0;
        // anchor may itself be tailored ("&s<š<z<ž": z goes after š)
        for (const auto& item : t->items)
            if (item.first.size() == a.size() && !a.empty() && item.first[0].base[0] == a[0].base[0] && item.first[0].marks[0] == a[0].marks[0])
            {
                base = item.second.first;
                step = item.second.second;
            }
        while (i < c32.size())
        {
            if (c32[i] != '<')
                break;
            i++;
            std::u32string x;
            while (i < c32.size() && c32[i] != '<')
                x += c32[i++];
            step++;
            t->items.push_back({unitsOf(x, turkish), {base, step}});
        }
    }
    // longest keys first
    std::stable_sort(t->items.begin(), t->items.end(), [](const auto& x, const auto& y) { return x.first.size() > y.first.size(); });
    const Tailor& ref = *t;
    cache[key] = std::move(t);
    return ref;
}

int digitValue(char32_t c)
{
    if (c >= '0' && c <= '9')
        return (int)(c - '0');
    static const char32_t zeros[] = {0x660, 0x6F0, 0x7C0, 0x966, 0x9E6, 0xA66, 0xAE6, 0xB66, 0xBE6, 0xC66, 0xCE6, 0xD66, 0xDE6,
                                     0xE50, 0xED0, 0xF20, 0x1040, 0x1090, 0x17E0, 0x1810, 0xFF10};
    for (char32_t z : zeros)
        if (c >= z && c <= z + 9)
            return (int)(c - z);
    return -1;
}

struct Key
{
    std::vector<uint32_t> p;
    std::vector<uint32_t> s;
    std::vector<uint32_t> t;
};

uint32_t letterWeight(char32_t base, int step) { return (4u << 28) | ((uint32_t)base << 3) | (uint32_t)step; }

// Languages written in another script sort their own letters before Latin ones, as CLDR's [reorder ...] rules do
char32_t nativeSample(const std::string& script)
{
    static const std::map<std::string, char32_t> s = {{"Cyrl", 0x430}, {"Grek", 0x3B1}, {"Arab", 0x627}, {"Hebr", 0x5D0},
                                                      {"Deva", 0x915}, {"Beng", 0x995}, {"Thai", 0xE01}, {"Hang", 0xAC00},
                                                      {"Kore", 0xAC00}, {"Hans", 0x4E00}, {"Hant", 0x4E00}, {"Jpan", 0x3042},
                                                      {"Geor", 0x10D0}, {"Armn", 0x561}, {"Taml", 0xB95}, {"Telu", 0xC15},
                                                      {"Knda", 0xC95}, {"Mlym", 0xD15}, {"Gujr", 0xA95}, {"Guru", 0xA15},
                                                      {"Orya", 0xB15}, {"Sinh", 0xD9A}, {"Khmr", 0x1780}, {"Laoo", 0xE81},
                                                      {"Mymr", 0x1000}, {"Ethi", 0x1200}};
    auto it = s.find(script);
    return it == s.end() ? 0 : it->second;
}

Key keyOf(std::string_view text, const Loc& l, bool numeric)
{
    std::u32string t = toU32(text);
    // Thai and Lao: a vowel written before its consonant sorts after it
    for (size_t i = 0; i + 1 < t.size(); i++)
    {
        char32_t c = t[i];
        if ((c >= 0xE40 && c <= 0xE44) || (c >= 0xEC0 && c <= 0xEC4))
        {
            std::swap(t[i], t[i + 1]);
            i++;
        }
    }
    bool turkish = l.language == "tr" || l.language == "az";
    auto units = unitsOf(t, turkish);
    const Tailor& tl = tailorFor(l.language, l.script);
    Key k;
    char32_t sample = nativeSample(l.script);
    int nativeScript = sample ? gmlc_sb_script(sample) : -1;
    int hanScript = gmlc_sb_script(0x4E00);
    auto bias = [&](uint32_t w, char32_t c) -> uint32_t
    {
        // other letters move behind the native script's (Japanese: kana and kanji both count as native)
        if (nativeScript < 0 || (w >> 28) != 4)
            return w;
        int sc = gmlc_sb_script(c);
        bool native = sc == nativeScript || (l.script == "Jpan" && (sc == hanScript || (c >= 0x3040 && c <= 0x30FF))) ||
                      (l.script == "Kore" && sc == hanScript);
        return native ? w : (w | (1u << 27));
    };
    for (size_t i = 0; i < units.size();)
    {
        const Unit& u = units[i];
        // a language rule that matches here
        bool done = false;
        for (const auto& item : tl.items)
        {
            const auto& key = item.first;
            if (key.empty() || i + key.size() > units.size())
                continue;
            bool same = true;
            for (size_t j = 0; j < key.size() && same; j++)
            {
                const Unit& a = units[i + j];
                const Unit& b = key[j];
                same = a.base[0] == b.base[0] && a.base[1] == b.base[1] && a.marks[0] == b.marks[0] && a.marks[1] == b.marks[1];
            }
            if (!same)
                continue;
            k.p.push_back(bias(letterWeight(item.second.first, item.second.second), item.second.first));
            k.s.push_back(0);
            k.t.push_back((uint32_t)u.tert);
            i += key.size();
            done = true;
            break;
        }
        if (done)
            continue;
        char32_t c = u.base[0];
        int d = digitValue(c);
        if (d >= 0)
        {
            if (numeric)
            {
                size_t j = i;
                std::string run;
                while (j < units.size() && digitValue(units[j].base[0]) >= 0)
                    run += (char)('0' + digitValue(units[j++].base[0]));
                size_t nz = run.find_first_not_of('0');
                run = nz == std::string::npos ? "0" : run.substr(nz);
                k.p.push_back((3u << 28) | (uint32_t)run.size());
                for (char ch : run)
                {
                    k.p.push_back((3u << 28) | (1u << 20) | (uint32_t)(ch - '0'));
                    k.s.push_back(0);
                    k.t.push_back(0);
                }
                k.s.push_back(0);
                k.t.push_back(0);
                i = j;
                continue;
            }
            k.p.push_back((3u << 28) | (1u << 20) | (uint32_t)d);
            k.s.push_back(0);
            k.t.push_back(c >= '0' && c <= '9' ? 0 : 4);
            i++;
            continue;
        }
        int cat = gmlc_sb_category(c);
        uint32_t group;
        if (cat == 0x17 || cat == 0x18 || cat == 0x19 || c == '\t' || c == '\n' || c == '\r')
            group = 1u << 28;
        else if (cat >= 0x0C && cat <= 0x12)
            group = 1u << 28 | 0x100000;
        else if (cat >= 0x13 && cat <= 0x16)
            group = 2u << 28;
        else if (cat == 0x0A || cat == 0x0B)
            group = 3u << 28 | 0x200000;
        else if (cat == 0x1A || cat == 0x1B || (cat == 0x06 && isDiacritic(c)))
        {
            // controls and format characters (bidi marks, joiners) don't count
            i++;
            continue;
        }
        else
            group = 0;
        uint32_t w = group ? (group | (uint32_t)(c & 0xFFFFF)) : letterWeight(c, 0);
        for (int b = 0; b < 3 && u.base[b]; b++)
        {
            k.p.push_back(bias(b == 0 ? w : letterWeight(u.base[b], 0), u.base[b]));
            k.s.push_back(b == 0 ? (uint32_t)(u.marks[0] | (u.marks[1] << 16)) : 0);
            k.t.push_back((uint32_t)u.tert);
        }
        i++;
    }
    return k;
}

int cmpVec(const std::vector<uint32_t>& a, const std::vector<uint32_t>& b)
{
    size_t n = std::min(a.size(), b.size());
    for (size_t i = 0; i < n; i++)
        if (a[i] != b[i])
            return a[i] < b[i] ? -1 : 1;
    if (a.size() != b.size())
        return a.size() < b.size() ? -1 : 1;
    return 0;
}
} // namespace

int compareText(const Loc& l, std::string_view a, std::string_view b, int strength, bool numeric)
{
    Key ka = keyOf(a, l, numeric), kb = keyOf(b, l, numeric);
    int r = cmpVec(ka.p, kb.p);
    if (r || strength <= StrengthPrimary)
        return r;
    r = cmpVec(ka.s, kb.s);
    if (r || strength <= StrengthSecondary)
        return r;
    return cmpVec(ka.t, kb.t);
}

std::vector<int> sortOrder(const Loc& l, const std::vector<std::string>& items, int strength, bool numeric)
{
    // each key once, not once per comparison: 500 names went from 40 ms to a few
    std::vector<Key> keys;
    keys.reserve(items.size());
    for (const auto& s : items)
        keys.push_back(keyOf(s, l, numeric));
    std::vector<int> order(items.size());
    for (size_t k = 0; k < items.size(); k++)
        order[k] = (int)k;
    std::stable_sort(order.begin(), order.end(), [&](int x, int y)
    {
        const Key& a = keys[(size_t)x];
        const Key& b = keys[(size_t)y];
        int r = cmpVec(a.p, b.p);
        if (!r && strength > StrengthPrimary)
            r = cmpVec(a.s, b.s);
        if (!r && strength > StrengthSecondary)
            r = cmpVec(a.t, b.t);
        return r < 0;
    });
    return order;
}

// ------------------------------------------------------------------------------------------------------------------ Arabic joining

namespace
{
const ArabicRow* arabicOf(char32_t c)
{
    for (const auto& r : kArabic)
        if (r.cp == c)
            return &r;
    return nullptr;
}
enum Join
{
    JoinNone,
    JoinRight, // joins to the letter before it only (alef, dal, reh, waw)
    JoinDual,
    JoinCausing, // tatweel, zero width joiner
    JoinTransparent
};
Join joinOf(char32_t c)
{
    if (c == 0x640 || c == 0x200D)
        return JoinCausing;
    if (isDiacritic(c) || (c >= 0x610 && c <= 0x61A) || (c >= 0x6D6 && c <= 0x6ED))
        return JoinTransparent;
    const ArabicRow* r = arabicOf(c);
    if (!r)
        return JoinNone;
    if (r->form[2])
        return JoinDual;
    if (r->form[1])
        return JoinRight;
    return JoinNone;
}
} // namespace

std::string shapeArabic(std::string_view logical)
{
    std::u32string t = toU32(logical);
    std::u32string out;
    out.reserve(t.size());
    auto prevJoin = [&](size_t i) -> Join
    {
        while (i-- > 0)
        {
            Join j = joinOf(t[i]);
            if (j != JoinTransparent)
                return j;
        }
        return JoinNone;
    };
    auto nextIndex = [&](size_t i) -> size_t
    {
        for (size_t k = i + 1; k < t.size(); k++)
            if (joinOf(t[k]) != JoinTransparent)
                return k;
        return t.size();
    };
    for (size_t i = 0; i < t.size(); i++)
    {
        char32_t c = t[i];
        Join j = joinOf(c);
        if (j != JoinDual && j != JoinRight)
        {
            out += c;
            continue;
        }
        Join pj = prevJoin(i);
        bool joinsBefore = pj == JoinDual || pj == JoinCausing;
        size_t ni = nextIndex(i);
        Join nj = ni < t.size() ? joinOf(t[ni]) : JoinNone;
        bool joinsAfter = j == JoinDual && (nj == JoinDual || nj == JoinRight || nj == JoinCausing);
        // lam + alef: one letter
        if (c == 0x644 && ni < t.size())
        {
            bool ligated = false;
            for (const auto& la : kLamAlef)
                if (la.alef == t[ni])
                {
                    // the marks between them stay after the ligature
                    out += joinsBefore ? la.form[1] : la.form[0];
                    for (size_t k = i + 1; k < ni; k++)
                        out += t[k];
                    i = ni;
                    ligated = true;
                    break;
                }
            if (ligated)
                continue;
        }
        const ArabicRow* r = arabicOf(c);
        char32_t f = 0;
        if (joinsBefore && joinsAfter)
            f = r->form[3];
        else if (joinsBefore)
            f = r->form[1];
        else if (joinsAfter)
            f = r->form[2];
        if (!f)
            f = r->form[0];
        out += f ? f : c;
    }
    return toU8(out);
}

// ------------------------------------------------------------------------------------------------------------------ bidi

const char* sheenBidiVersion() { return "3.1.0"; }

int bidiDirection(std::string_view text)
{
    for (char32_t c : toU32(text))
    {
        if (gmlc_sb_is_strong_ltr(c))
            return 1;
        if (gmlc_sb_is_strong_rtl(c))
            return 2;
    }
    return 0;
}

namespace
{
// One line (no line breaks in it): runs in visual order
std::vector<gmlc_sb_run> runsOf(const std::u32string& t, int baseDir, int& base, std::u32string* mirrored)
{
    std::vector<gmlc_sb_run> runs(8);
    if (mirrored)
        mirrored->assign(t.size(), 0);
    int n = gmlc_sb_runs((const unsigned int*)t.data(), t.size(), baseDir, &base, runs.data(), (int)runs.size(),
                         mirrored ? (unsigned int*)&(*mirrored)[0] : nullptr);
    if (n > (int)runs.size())
    {
        runs.resize((size_t)n);
        n = gmlc_sb_runs((const unsigned int*)t.data(), t.size(), baseDir, &base, runs.data(), (int)runs.size(),
                         mirrored ? (unsigned int*)&(*mirrored)[0] : nullptr);
    }
    runs.resize(n < 0 ? 0 : (size_t)n);
    return runs;
}

std::vector<std::u32string> linesOf(const std::u32string& t)
{
    std::vector<std::u32string> lines(1);
    for (char32_t c : t)
    {
        if (c == '\n')
            lines.emplace_back();
        else if (c != '\r')
            lines.back() += c;
    }
    return lines;
}
} // namespace

std::vector<BidiRun> bidiRuns(std::string_view text, int baseDir, int& resolvedBase)
{
    std::vector<BidiRun> out;
    std::u32string all = toU32(text);
    int offset = 0;
    resolvedBase = -1;
    auto lines = linesOf(all);
    for (size_t li = 0; li < lines.size(); li++)
    {
        const auto& line = lines[li];
        int base = 0;
        if (!line.empty())
        {
            auto runs = runsOf(line, baseDir, base, nullptr);
            if (resolvedBase < 0)
                resolvedBase = base & 1;
            for (const auto& r : runs)
            {
                BidiRun b;
                b.start = offset + r.offset;
                b.length = r.length;
                b.level = r.level;
                b.text = toU8(std::u32string_view(line).substr((size_t)r.offset, (size_t)r.length));
                out.push_back(b);
            }
        }
        offset += (int)line.size();
        if (li + 1 < lines.size())
        {
            // count the "\r" that may come before "\n"
            size_t pos = (size_t)offset;
            while (pos < all.size() && all[pos] == '\r')
            {
                pos++;
                offset++;
            }
            BidiRun nl;
            nl.start = offset;
            nl.length = 1;
            nl.level = base & 1;
            nl.text = "\n";
            out.push_back(nl);
            offset++;
        }
    }
    if (resolvedBase < 0)
        resolvedBase = baseDir == 2 ? 1 : 0;
    return out;
}

std::string bidiVisual(std::string_view text, int baseDir, bool shape)
{
    std::string src = shape ? shapeArabic(text) : std::string(text);
    std::u32string all = toU32(src);
    std::u32string out;
    auto lines = linesOf(all);
    for (size_t li = 0; li < lines.size(); li++)
    {
        const auto& line = lines[li];
        if (!line.empty())
        {
            int base = 0;
            std::u32string mirrored;
            auto runs = runsOf(line, baseDir, base, &mirrored);
            for (const auto& r : runs)
            {
                if (r.level & 1)
                {
                    // right to left: reverse, keeping each letter's accents after it
                    std::vector<std::u32string> clusters;
                    for (int k = r.offset; k < r.offset + r.length; k++)
                    {
                        char32_t c = mirrored[(size_t)k];
                        if (!clusters.empty() && (isDiacritic(c) || joinOf(c) == JoinTransparent) && c != 0x200D)
                            clusters.back() += c;
                        else
                            clusters.push_back(std::u32string(1, c));
                    }
                    for (size_t k = clusters.size(); k-- > 0;)
                        out += clusters[k];
                }
                else
                    out += std::u32string_view(line).substr((size_t)r.offset, (size_t)r.length);
            }
        }
        if (li + 1 < lines.size())
            out += U'\n';
    }
    // bidi controls have done their work; a plain text drawer would show them as boxes
    std::u32string clean;
    for (char32_t c : out)
        if (!(c == 0x200E || c == 0x200F || c == 0x061C || (c >= 0x202A && c <= 0x202E) || (c >= 0x2066 && c <= 0x2069)))
            clean += c;
    return toU8(clean);
}

} // namespace gmlc
