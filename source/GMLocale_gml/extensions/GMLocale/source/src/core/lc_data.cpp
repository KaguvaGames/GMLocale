// GMLocale: UTF helpers, the built-in CLDR data, locale tags, likely subtags, matching, region facts.
#include "lc_core.h"

#include <algorithm>
#include <cstring>
#include <map>
#include <memory>
#include <mutex>

namespace
{
#include "lc_data.inc"
}

namespace gmlc
{

// ------------------------------------------------------------------------------------------------------------------ text

static char32_t nextU8(std::string_view s, size_t& i)
{
    unsigned char c = (unsigned char)s[i++];
    if (c < 0x80)
        return c;
    int n = c >= 0xF0 ? 3 : c >= 0xE0 ? 2 : c >= 0xC0 ? 1 : 0;
    if (n == 0)
        return 0xFFFD;
    char32_t cp = c & (0x3F >> n);
    for (int k = 0; k < n; k++)
    {
        if (i >= s.size() || ((unsigned char)s[i] & 0xC0) != 0x80)
            return 0xFFFD;
        cp = (cp << 6) | ((unsigned char)s[i++] & 0x3F);
    }
    return cp;
}

void appendU8(std::string& out, char32_t c)
{
    if (c < 0x80)
        out += (char)c;
    else if (c < 0x800)
    {
        out += (char)(0xC0 | (c >> 6));
        out += (char)(0x80 | (c & 0x3F));
    }
    else if (c < 0x10000)
    {
        out += (char)(0xE0 | (c >> 12));
        out += (char)(0x80 | ((c >> 6) & 0x3F));
        out += (char)(0x80 | (c & 0x3F));
    }
    else
    {
        out += (char)(0xF0 | (c >> 18));
        out += (char)(0x80 | ((c >> 12) & 0x3F));
        out += (char)(0x80 | ((c >> 6) & 0x3F));
        out += (char)(0x80 | (c & 0x3F));
    }
}

std::u32string toU32(std::string_view s)
{
    std::u32string r;
    r.reserve(s.size());
    size_t i = 0;
    while (i < s.size())
        r += nextU8(s, i);
    return r;
}

std::string toU8(std::u32string_view s)
{
    std::string r;
    r.reserve(s.size());
    for (char32_t c : s)
        appendU8(r, c);
    return r;
}

std::u16string toU16(std::string_view s)
{
    std::u16string r;
    r.reserve(s.size());
    size_t i = 0;
    while (i < s.size())
    {
        char32_t c = nextU8(s, i);
        if (c >= 0x10000)
        {
            c -= 0x10000;
            r += (char16_t)(0xD800 + (c >> 10));
            r += (char16_t)(0xDC00 + (c & 0x3FF));
        }
        else
            r += (char16_t)c;
    }
    return r;
}

std::string toU8(std::u16string_view s)
{
    std::string r;
    r.reserve(s.size());
    for (size_t i = 0; i < s.size(); i++)
    {
        char32_t c = (char32_t)(uint16_t)s[i];
        if (c >= 0xD800 && c < 0xDC00 && i + 1 < s.size() && s[i + 1] >= 0xDC00 && s[i + 1] < 0xE000)
        {
            c = 0x10000 + ((c - 0xD800) << 10) + (s[i + 1] - 0xDC00);
            i++;
        }
        appendU8(r, c);
    }
    return r;
}

std::vector<std::string> split(std::string_view s, char sep)
{
    std::vector<std::string> r;
    size_t a = 0;
    while (true)
    {
        size_t b = s.find(sep, a);
        if (b == std::string_view::npos)
        {
            r.emplace_back(s.substr(a));
            return r;
        }
        r.emplace_back(s.substr(a, b - a));
        a = b + 1;
    }
}

std::string replaceAll(std::string s, std::string_view from, std::string_view to)
{
    if (from.empty())
        return s;
    size_t p = 0;
    while ((p = s.find(from, p)) != std::string::npos)
    {
        s.replace(p, from.size(), to);
        p += to.size();
    }
    return s;
}

std::string lower(std::string_view s)
{
    std::string r(s);
    for (char& c : r)
        if (c >= 'A' && c <= 'Z')
            c = (char)(c - 'A' + 'a');
    return r;
}

static std::string upper(std::string_view s)
{
    std::string r(s);
    for (char& c : r)
        if (c >= 'a' && c <= 'z')
            c = (char)(c - 'a' + 'A');
    return r;
}

// ------------------------------------------------------------------------------------------------------------------ the blob

namespace
{
using Block = std::unordered_map<std::string_view, std::string_view>;
struct Data
{
    std::map<std::string, std::string, std::less<>> parent;      // tag -> parent tag
    std::map<std::string, Block, std::less<>> blocks;            // tag -> its own values
    std::vector<std::string> tags;                               // data locales, without "@" and "root"
};

const Data& data()
{
    static const Data* d = []
    {
        auto* out = new Data();
        std::string_view all((const char*)kLcData, kLcDataSize);
        Block* cur = nullptr;
        size_t i = 0;
        while (i < all.size())
        {
            size_t e = all.find('\n', i);
            if (e == std::string_view::npos)
                e = all.size();
            std::string_view line = all.substr(i, e - i);
            i = e + 1;
            size_t t = line.find('\t');
            if (t == std::string_view::npos)
                continue;
            if (line[0] == '@')
            {
                std::string tag(line.substr(1, t - 1));
                out->parent[tag] = std::string(line.substr(t + 1));
                cur = &out->blocks[tag];
                if (tag != "@" && tag != "root")
                    out->tags.push_back(tag);
            }
            else if (cur)
                (*cur)[line.substr(0, t)] = line.substr(t + 1);
        }
        return out;
    }();
    return *d;
}
} // namespace

std::string_view global(std::string_view key)
{
    const Data& d = data();
    auto it = d.blocks.find("@");
    if (it == d.blocks.end())
        return {};
    auto v = it->second.find(key);
    return v == it->second.end() ? std::string_view() : v->second;
}

std::string_view dataVersion() { return global("version"); }
int dataLocaleCount() { return (int)data().tags.size(); }
std::string dataLocaleAt(int index)
{
    const auto& t = data().tags;
    return index >= 0 && index < (int)t.size() ? t[index] : std::string();
}

// ------------------------------------------------------------------------------------------------------------------ tags

TagParts parseTag(std::string_view tag)
{
    TagParts p;
    std::string s(tag);
    for (char& c : s)
        if (c == '_')
            c = '-';
    // POSIX names: "en_US.UTF-8@euro"
    size_t cut = s.find_first_of(".@");
    if (cut != std::string::npos)
        s.resize(cut);
    auto parts = split(s, '-');
    size_t k = 0;
    if (k < parts.size())
        p.language = lower(parts[k++]);
    if (p.language == "c" || p.language == "posix")
        p.language = "en";
    if (k < parts.size() && parts[k].size() == 4 && isalpha((unsigned char)parts[k][0]))
    {
        p.script = lower(parts[k++]);
        p.script[0] = (char)toupper((unsigned char)p.script[0]);
    }
    if (k < parts.size() && (parts[k].size() == 2 || (parts[k].size() == 3 && isdigit((unsigned char)parts[k][0]))))
        p.region = upper(parts[k++]);
    std::string var;
    for (; k < parts.size(); k++)
    {
        if (parts[k].size() == 1)
            break; // extensions (-u-..., -x-...) are not used here
        if (!var.empty())
            var += "-";
        var += lower(parts[k]);
    }
    p.variant = var;
    // old codes
    if (p.language == "iw")
        p.language = "he";
    else if (p.language == "in")
        p.language = "id";
    else if (p.language == "ji")
        p.language = "yi";
    else if (p.language == "tl")
        p.language = "fil";
    else if (p.language == "nb")
        p.language = "no";
    return p;
}

std::string joinTag(const TagParts& p)
{
    std::string r = p.language.empty() ? "und" : p.language;
    if (!p.script.empty())
        r += "-" + p.script;
    if (!p.region.empty())
        r += "-" + p.region;
    if (!p.variant.empty())
        r += "-" + p.variant;
    return r;
}

std::string canonicalTag(std::string_view tag) { return joinTag(parseTag(tag)); }

static std::string likely(const std::string& key)
{
    auto v = global("likely." + key);
    return std::string(v);
}

std::string maximize(std::string_view tag)
{
    TagParts p = parseTag(tag);
    if (p.language.empty())
        p.language = "und";
    std::string l = p.language, s = p.script, r = p.region;
    std::string found;
    const std::string tries[] = {l + (s.empty() ? "" : "-" + s) + (r.empty() ? "" : "-" + r), r.empty() ? "" : l + "-" + r,
                                 s.empty() ? "" : l + "-" + s, l, s.empty() ? "" : "und-" + s, r.empty() ? "" : "und-" + r};
    for (const auto& t : tries)
    {
        if (t.empty())
            continue;
        found = likely(t);
        if (!found.empty())
            break;
    }
    if (found.empty())
        return joinTag(p);
    TagParts m = parseTag(found);
    if (p.language != "und")
        m.language = p.language;
    if (!p.script.empty())
        m.script = p.script;
    if (!p.region.empty())
        m.region = p.region;
    m.variant = p.variant;
    return joinTag(m);
}

std::string minimize(std::string_view tag)
{
    TagParts p = parseTag(tag);
    std::string max = maximize(tag);
    TagParts lang;
    lang.language = p.language;
    for (int k = 0; k < 3; k++)
    {
        TagParts t;
        t.language = p.language;
        if (k == 1)
            t.region = parseTag(max).region;
        if (k == 2)
            t.script = parseTag(max).script;
        if (maximize(joinTag(t)) == max)
        {
            t.variant = p.variant;
            return joinTag(t);
        }
    }
    return max;
}

// ------------------------------------------------------------------------------------------------------------------ locales

bool hasData(std::string_view tag) { return data().blocks.count(std::string(tag)) > 0; }

std::string dataLocaleFor(std::string_view tagIn)
{
    std::string tag = canonicalTag(tagIn);
    const Data& d = data();
    auto has = [&](const std::string& t) { return t != "@" && d.blocks.count(t) > 0; };
    if (has(tag))
        return tag;
    TagParts p = parseTag(tag);
    TagParts mx = parseTag(maximize(tag));
    std::string defScript = parseTag(maximize(p.language)).script;
    std::vector<std::string> tries;
    if (!p.variant.empty())
    {
        TagParts q = p;
        q.variant.clear();
        tries.push_back(joinTag(q));
    }
    tries.push_back(p.language + "-" + mx.script + "-" + mx.region);
    if (mx.script == defScript)
        tries.push_back(p.language + "-" + mx.region);
    tries.push_back(p.language + "-" + mx.script);
    if (mx.script == defScript || p.script.empty())
        tries.push_back(p.language);
    tries.push_back(p.language);
    for (const auto& t : tries)
        if (has(t))
            return t;
    return "root";
}

const Loc& loc(std::string_view tagIn)
{
    static std::mutex m;
    static std::map<std::string, std::unique_ptr<Loc>, std::less<>> cache;
    std::lock_guard<std::mutex> lock(m);
    auto it = cache.find(tagIn);
    if (it != cache.end())
        return *it->second;
    auto l = std::make_unique<Loc>();
    l->tag = canonicalTag(tagIn);
    l->dataTag = dataLocaleFor(l->tag);
    TagParts p = parseTag(l->tag);
    TagParts mx = parseTag(maximize(l->tag));
    l->language = p.language;
    l->script = mx.script;
    l->region = mx.region;
    const Data& d = data();
    std::string t = l->dataTag;
    for (int guard = 0; guard < 16 && !t.empty(); guard++)
    {
        auto b = d.blocks.find(t);
        if (b == d.blocks.end())
            break;
        l->chain.push_back(&b->second);
        l->chainTags.push_back(t);
        if (t == "root")
            break;
        auto par = d.parent.find(t);
        t = par == d.parent.end() ? "root" : par->second;
        if (t.empty())
            t = "root";
    }
    l->numbering = std::string(l->get("ns"));
    if (l->numbering.empty())
        l->numbering = "latn";
    auto dig = global("digits." + l->numbering);
    l->digits = toU32(dig.empty() ? std::string_view("0123456789") : dig);
    if (l->digits.size() != 10)
        l->digits = U"0123456789";
    l->rtl = l->get("rtl") == "1";
    const Loc& ref = *l;
    cache[l->tag] = std::move(l);
    if (std::string(tagIn) != ref.tag)
    {
        // the same object under the name it was asked with too
        auto copy = std::make_unique<Loc>(ref);
        const Loc& r2 = *copy;
        cache[std::string(tagIn)] = std::move(copy);
        return r2;
    }
    return ref;
}

std::string_view Loc::get(std::string_view key) const
{
    for (auto* b : chain)
    {
        auto it = b->find(key);
        if (it != b->end())
            return it->second;
    }
    return {};
}

std::vector<std::string_view> Loc::list(std::string_view key) const
{
    std::vector<std::string_view> r;
    std::string_view v = get(key);
    if (v.empty())
        return r;
    size_t a = 0;
    while (true)
    {
        size_t b = v.find('\x1f', a);
        if (b == std::string_view::npos)
        {
            r.push_back(v.substr(a));
            return r;
        }
        r.push_back(v.substr(a, b - a));
        a = b + 1;
    }
}

// ------------------------------------------------------------------------------------------------------------------ region facts

std::string regionCurrency(std::string_view region)
{
    auto v = global("regcur." + std::string(region));
    return v.empty() ? std::string() : std::string(v);
}

int firstDayOfWeek(std::string_view region)
{
    auto v = global("firstday." + std::string(region));
    if (v.empty())
        v = global("firstday.001");
    return v.empty() ? 1 : v[0] - '0';
}

int minimalDaysInFirstWeek(std::string_view region)
{
    auto v = global("mindays." + std::string(region));
    if (v.empty())
        v = global("mindays.001");
    return v.empty() ? 1 : atoi(std::string(v).c_str());
}

std::string measurementSystem(std::string_view region)
{
    auto v = global("measure." + std::string(region));
    return v.empty() ? "metric" : std::string(v);
}

bool uses24Hour(std::string_view region)
{
    auto v = global("hour." + std::string(region));
    if (v.empty())
        v = global("hour.001");
    return !(v == "h" || v == "K");
}

void currencyDigits(std::string_view code, int& digits, int& cashDigits, int& cashRounding)
{
    digits = 2;
    cashDigits = 2;
    cashRounding = 0;
    auto v = global("curdig." + upper(code));
    if (v.empty())
        return;
    auto p = split(v, ',');
    if (p.size() == 3)
    {
        digits = atoi(p[0].c_str());
        cashDigits = atoi(p[1].c_str());
        cashRounding = atoi(p[2].c_str());
    }
}

// ------------------------------------------------------------------------------------------------------------------ matching

std::string negotiate(const std::vector<std::string>& preferred, const std::vector<std::string>& supported, std::string_view fallback)
{
    // For each preferred language in order: an exact supported tag, then the same language with the same script (closest region:
    // the same region, then the language's own default, then any). A preferred language that has no match lets the next one try.
    struct S
    {
        std::string orig;
        TagParts max;
    };
    std::vector<S> sup;
    for (const auto& s : supported)
        if (!s.empty())
            sup.push_back({s, parseTag(maximize(s))});
    for (const auto& pref : preferred)
    {
        if (pref.empty())
            continue;
        std::string c = canonicalTag(pref);
        for (const auto& s : sup)
            if (canonicalTag(s.orig) == c)
                return s.orig;
        TagParts pm = parseTag(maximize(pref));
        const S* best = nullptr;
        int bestScore = -1;
        // a supported locale that the CLDR data has as a parent of the preferred one: es-419 for es-AR, en-001 for en-AU
        const Loc& pl = loc(c);
        for (const auto& s : sup)
        {
            std::string sc = canonicalTag(s.orig);
            for (size_t d = 0; d + 1 < pl.chainTags.size(); d++)
                if (pl.chainTags[d] == sc && 50 - (int)d > bestScore)
                {
                    bestScore = 50 - (int)d;
                    best = &s;
                }
        }
        for (const auto& s : sup)
        {
            if (s.max.language != pm.language || s.max.script != pm.script)
                continue;
            int score = 1;
            if (s.max.region == pm.region)
                score = 60;
            else if (canonicalTag(s.orig) == pm.language)
                score = 3; // the plain language ("es") for es-AR
            else if (maximize(pm.language) == joinTag(s.max))
                score = 2; // the language's default region (es-ES)
            if (score > bestScore)
            {
                bestScore = score;
                best = &s;
            }
        }
        if (best)
            return best->orig;
        // Norwegian Bokmål and Nynorsk understand each other
        if (pm.language == "nn" || pm.language == "no")
            for (const auto& s : sup)
                if (s.max.language == "no" || s.max.language == "nn" || s.max.language == "nb")
                    return s.orig;
    }
    return std::string(fallback);
}

std::string autonym(std::string_view tag)
{
    std::string dt = dataLocaleFor(tag);
    std::string c = canonicalTag(tag);
    if (dt == c || dt == "root")
    {
        const Loc& l = loc(dt == "root" ? std::string_view("en") : std::string_view(dt));
        auto n = l.get("name");
        if (!n.empty() && dt != "root")
            return std::string(n);
    }
    // a region the data doesn't have as a locale: the language's own name and the region code
    TagParts p = parseTag(c);
    std::string base = dataLocaleFor(p.language);
    std::string name = base == "root" ? englishName(p.language) : std::string(loc(base).get("name"));
    if (!p.region.empty() && dt != c)
        name += " (" + p.region + ")";
    return name;
}

std::string englishName(std::string_view tag)
{
    TagParts p = parseTag(tag);
    auto v = global("en." + p.language);
    std::string name = v.empty() ? p.language : std::string(v);
    if (!p.region.empty())
        name += " (" + p.region + ")";
    return name;
}

} // namespace gmlc
