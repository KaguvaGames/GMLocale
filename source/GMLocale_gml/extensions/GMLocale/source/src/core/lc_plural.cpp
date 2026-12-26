// GMLocale: CLDR plural rules (cardinal and ordinal) for every language CLDR has, read from their text form:
// "one:i = 1 and v = 0;few:n % 10 = 2..4 and n % 100 != 12..14". The rules are parsed once per language and kept.
#include "lc_core.h"

#include <cmath>
#include <map>
#include <memory>
#include <mutex>

namespace gmlc
{

namespace
{
struct Operands
{
    double n = 0, i = 0, v = 0, w = 0, f = 0, t = 0, e = 0;
};

Operands operandsOf(std::string_view text, int exponent)
{
    Operands o;
    std::string s;
    for (char c : text)
        if ((c >= '0' && c <= '9') || c == '.')
            s += c;
    if (s.empty())
        s = "0";
    size_t dot = s.find('.');
    std::string ip = dot == std::string::npos ? s : s.substr(0, dot);
    std::string fp = dot == std::string::npos ? "" : s.substr(dot + 1);
    // compact numbers ("1.2c6"): move the point to the right
    for (int k = 0; k < exponent; k++)
    {
        if (!fp.empty())
        {
            ip += fp[0];
            fp.erase(0, 1);
        }
        else
            ip += '0';
    }
    o.e = exponent;
    while (ip.size() > 1 && ip[0] == '0')
        ip.erase(0, 1);
    if (ip.empty())
        ip = "0";
    std::string ft = fp;
    while (!ft.empty() && ft.back() == '0')
        ft.pop_back();
    auto num = [](const std::string& d) -> double
    {
        double r = 0;
        for (size_t k = 0; k < d.size() && k < 18; k++)
            r = r * 10 + (d[k] - '0');
        return r;
    };
    // integer digits beyond 15: only the low ones matter for "% 1000000"; keep the last 15 so the remainders stay exact
    std::string ipLow = ip.size() > 15 ? ip.substr(ip.size() - 15) : ip;
    o.i = num(ipLow);
    o.v = (double)fp.size();
    o.w = (double)ft.size();
    o.f = num(fp);
    o.t = num(ft);
    o.n = o.i + (fp.empty() ? 0.0 : std::stod("0." + fp));
    return o;
}

// The parsed form
struct Range
{
    double lo, hi;
};
struct Relation
{
    char operand = 'n';
    double mod = 0;
    bool negate = false;
    bool within = false; // "within": any number between, not only integers
    std::vector<Range> ranges;
};
using AndList = std::vector<Relation>;
using OrList = std::vector<AndList>;
struct Rule
{
    int category;
    OrList cond;
};
using RuleSet = std::vector<Rule>;

struct Parser
{
    std::string_view s;
    size_t p = 0;
    bool bad = false; // no exceptions: the web build compiles without them
    void ws()
    {
        while (p < s.size() && s[p] == ' ')
            p++;
    }
    bool word(std::string_view w)
    {
        ws();
        if (s.substr(p, w.size()) == w && (p + w.size() >= s.size() || !isalpha((unsigned char)s[p + w.size()])))
        {
            p += w.size();
            return true;
        }
        return false;
    }
    bool sym(std::string_view w)
    {
        ws();
        if (s.substr(p, w.size()) == w)
        {
            p += w.size();
            return true;
        }
        return false;
    }
    double number()
    {
        ws();
        double r = 0;
        bool any = false;
        while (p < s.size() && s[p] >= '0' && s[p] <= '9')
        {
            r = r * 10 + (s[p++] - '0');
            any = true;
        }
        if (!any)
            bad = true;
        return r;
    }
    Relation relation()
    {
        Relation r;
        ws();
        if (p >= s.size())
            { bad = true; return r; }
        r.operand = s[p++];
        if (std::string_view("nivwftce").find(r.operand) == std::string_view::npos)
            { bad = true; return r; }
        if (r.operand == 'c')
            r.operand = 'e';
        if (sym("%") || word("mod"))
            r.mod = number();
        if (sym("!="))
            r.negate = true;
        else if (sym("="))
            r.negate = false;
        else if (word("is"))
        {
            r.negate = word("not");
        }
        else
        {
            if (word("not"))
                r.negate = true;
            if (word("within"))
                r.within = true;
            else if (!word("in"))
                { bad = true; return r; }
        }
        do
        {
            double lo = number(), hi = lo;
            if (sym(".."))
                hi = number();
            r.ranges.push_back({lo, hi});
        } while (sym(","));
        return r;
    }
    OrList condition()
    {
        OrList o;
        do
        {
            AndList a;
            do
                a.push_back(relation());
            while (word("and"));
            o.push_back(a);
        } while (word("or"));
        return o;
    }
};

bool test(const Relation& r, const Operands& o)
{
    double x = 0;
    switch (r.operand)
    {
    case 'n': x = o.n; break;
    case 'i': x = o.i; break;
    case 'v': x = o.v; break;
    case 'w': x = o.w; break;
    case 'f': x = o.f; break;
    case 't': x = o.t; break;
    case 'e': x = o.e; break;
    }
    if (r.mod > 0)
        x = std::fmod(x, r.mod);
    bool in = false;
    bool integer = x == std::floor(x);
    for (const auto& g : r.ranges)
        if (x >= g.lo && x <= g.hi && (integer || r.within))
        {
            in = true;
            break;
        }
    return r.negate ? !in : in;
}

const RuleSet& rulesFor(std::string_view tag, bool ordinal)
{
    static std::mutex m;
    static std::map<std::string, std::unique_ptr<RuleSet>, std::less<>> cache;
    std::string key = (ordinal ? "o:" : "c:") + std::string(tag);
    std::lock_guard<std::mutex> lock(m);
    auto it = cache.find(key);
    if (it != cache.end())
        return *it->second;
    TagParts p = parseTag(tag);
    std::string kind = ordinal ? "ordinal." : "plural.";
    std::string_view text;
    std::string full = p.language + (p.region.empty() ? "" : "-" + p.region);
    for (const std::string& t : {canonicalTag(tag), full, p.language})
    {
        text = global(kind + t);
        if (!text.empty())
            break;
    }
    auto rs = std::make_unique<RuleSet>();
    for (const auto& part : split(text, ';'))
    {
        size_t c = part.find(':');
        if (c == std::string::npos)
            continue;
        int cat = pluralCategoryOf(part.substr(0, c));
        if (cat < 0)
            continue;
        Parser ps{std::string_view(part).substr(c + 1)};
                    OrList cond = ps.condition();
            ps.ws();
            if (!ps.bad && ps.p >= ps.s.size()) // a rule we can't read counts as never true; "other" still works
                rs->push_back({cat, std::move(cond)});
    }
    const RuleSet& ref = *rs;
    cache[key] = std::move(rs);
    return ref;
}
} // namespace

const char* pluralName(int c)
{
    static const char* names[] = {"zero", "one", "two", "few", "many", "other"};
    return c >= 0 && c <= 5 ? names[c] : "other";
}

int pluralCategoryOf(std::string_view n)
{
    for (int c = 0; c <= 5; c++)
        if (n == pluralName(c))
            return c;
    return -1;
}

int plural(std::string_view tag, std::string_view number, bool ordinal, int exponent)
{
    Operands o = operandsOf(number, exponent);
    for (const auto& r : rulesFor(tag, ordinal))
    {
        for (const auto& a : r.cond)
        {
            bool all = true;
            for (const auto& rel : a)
                if (!test(rel, o))
                {
                    all = false;
                    break;
                }
            if (all)
                return r.category;
        }
    }
    return PluralOther;
}

int pluralOf(std::string_view tag, double number, bool ordinal)
{
    if (!std::isfinite(number))
        return PluralOther;
    std::string digits;
    int point = 0;
    shortestDigits(std::fabs(number), digits, point);
    std::string s;
    if (point <= 0)
        s = "0." + std::string((size_t)-point, '0') + digits;
    else if (point >= (int)digits.size())
        s = digits + std::string((size_t)(point - (int)digits.size()), '0');
    else
        s = digits.substr(0, (size_t)point) + "." + digits.substr((size_t)point);
    return plural(tag, s, ordinal, 0);
}

std::vector<int> pluralCategories(std::string_view tag, bool ordinal)
{
    std::vector<int> r;
    for (const auto& rule : rulesFor(tag, ordinal))
        r.push_back(rule.category);
    r.push_back(PluralOther);
    return r;
}

} // namespace gmlc
