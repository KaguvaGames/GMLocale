// GMLocale: the system side in a browser (WebAssembly). The browser's Intl does the work, through one function of the
// extension's JavaScript (gmlc_js in tools/web/bridge.js): a request goes out as fields joined by \x1F, the answer comes back
// as text. The choice between the system and the CLDR data stays here, in the same C++ as on every other platform.
#if defined(__EMSCRIPTEN__)

#include "lc_sys.h"

#include <cstdio>
#include <cstdlib>

extern "C" __attribute__((import_module("env"), import_name("gmlc_js"))) int gmlc_js(int op, const char* in, int inLen, char* out, int cap);

namespace gmlc
{
namespace sys
{
namespace
{
enum Op
{
    OpBackend = 0,
    OpHas,
    OpPreferred,
    OpDevice,
    OpNumber,
    OpParse,
    OpDate,
    OpSkeleton,
    OpRelative,
    OpList,
    OpCompare,
    OpDisplayName
};

// The answer of the browser, or false when it can't (no Intl, an old browser, an option it doesn't know)
bool ask(Op op, const std::vector<std::string>& fields, std::string& out)
{
    std::string in;
    for (size_t k = 0; k < fields.size(); k++)
    {
        if (k)
            in += '\x1F';
        in += fields[k];
    }
    std::string buf(1024, '\0');
    int n = gmlc_js(op, in.data(), (int)in.size(), &buf[0], (int)buf.size());
    if (n < -1) // too small: -(length + 2)
    {
        buf.assign((size_t)(-n - 2) + 1, '\0');
        n = gmlc_js(op, in.data(), (int)in.size(), &buf[0], (int)buf.size());
    }
    if (n < 0 || n > (int)buf.size())
        return false;
    out.assign(buf.data(), (size_t)n);
    return true;
}
std::string num(double v)
{
    char b[40];
    snprintf(b, sizeof b, "%.17g", v);
    return b;
}
std::string num(int v) { return std::to_string(v); }
} // namespace

std::string backendName()
{
    std::string r;
    return ask(OpBackend, {}, r) ? r : std::string();
}
bool has(const std::string& feature)
{
    std::string r;
    return ask(OpHas, {feature}, r) && r == "1";
}
std::vector<std::string> preferredLanguages()
{
    std::string r;
    std::vector<std::string> out;
    if (ask(OpPreferred, {}, r))
        for (const auto& t : split(r, '\x1F'))
            if (!t.empty())
                out.push_back(canonicalTag(t));
    if (out.empty())
        out.push_back("en-US");
    return out;
}
std::string deviceLocale()
{
    std::string r;
    return ask(OpDevice, {}, r) && !r.empty() ? canonicalTag(r) : std::string("en-US");
}
std::string deviceRegion() { return parseTag(deviceLocale()).region; }

bool formatNumber(const std::string& tag, double v, const NumOpts& o, std::string& out)
{
    int defMin = 0, defMax = o.style == StylePercent ? 0 : 3;
    if (o.style == StyleCurrency)
    {
        if (o.currency.size() != 3)
            return false;
        int d, c, r;
        currencyDigits(o.currency, d, c, r);
        defMin = defMax = d;
    }
    return ask(OpNumber,
               {tag, num(v), num(o.style), num(o.minInt), num(o.minFrac), num(o.maxFrac), num(o.maxSig), o.grouping ? "1" : "0", o.currency,
                num(o.curDisplay), o.accounting ? "1" : "0", num(o.sign), o.latin ? "1" : "0", num(defMin), num(defMax)},
               out);
}
bool parseNumber(const std::string&, const std::string&, double&) { return false; } // Intl has no number parser: the CLDR one reads
bool formatDate(const std::string& tag, const Civil& c, int dateStyle, int timeStyle, std::string& out)
{
    return ask(OpDate, {tag, num(unixMsFromCivil(c)), num(dateStyle), num(timeStyle)}, out);
}
bool formatSkeleton(const std::string& tag, const Civil& c, const std::string& skeleton, std::string& out)
{
    return ask(OpSkeleton, {tag, num(unixMsFromCivil(c)), skeleton}, out);
}
bool formatRelative(const std::string& tag, double value, int unit, int width, bool words, std::string& out)
{
    return ask(OpRelative, {tag, num(value), num(unit), num(width), words ? "1" : "0"}, out);
}
bool formatList(const std::string& tag, const std::vector<std::string>& items, int type, std::string& out)
{
    std::vector<std::string> f{tag, num(type)};
    f.insert(f.end(), items.begin(), items.end());
    return ask(OpList, f, out);
}
bool compare(const std::string& tag, const std::string& a, const std::string& b, int strength, bool numeric, int& out)
{
    std::string r;
    if (!ask(OpCompare, {tag, a, b, num(strength), numeric ? "1" : "0"}, r) || r.empty())
        return false;
    int v = atoi(r.c_str());
    out = v < 0 ? -1 : v > 0 ? 1 : 0;
    return true;
}
bool displayName(const std::string& tag, const std::string& inTag, std::string& out)
{
    return ask(OpDisplayName, {tag, inTag}, out) && !out.empty();
}
} // namespace sys
} // namespace gmlc

#endif
