// GMLocale: the system side on Windows, Linux and Android: the ICU that comes with the system, loaded at run time.
//  - Windows 10 1903+: icu.dll (older Windows 10: icuuc.dll + icuin.dll). Names without a version suffix.
//  - Linux: libicuuc.so.NN + libicui18n.so.NN of the distribution; names end in _NN.
//  - Android 12+ (API 31): libicu.so, ICU4C for apps. Older Android: the CLDR data.
// No ICU headers are needed: the few types and functions are declared here, with ICU's stable C API.
#if defined(_WIN32) || (defined(__linux__) && !defined(__EMSCRIPTEN__))

#include "lc_sys.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <memory>
#include <mutex>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#else
#include <dlfcn.h>
#if defined(__ANDROID__)
#include <jni.h>
#include <sys/system_properties.h>
#endif
#endif

namespace gmlc
{
namespace sys
{
namespace
{
using UChar = char16_t;
using UErrorCode = int;
inline bool failed(UErrorCode e) { return e > 0; }

struct Icu
{
    bool ok = false;
    std::string version;
    // uc
    void (*u_getVersion)(uint8_t*) = nullptr;
    int32_t (*uloc_forLanguageTag)(const char*, char*, int32_t, int32_t*, UErrorCode*) = nullptr;
    int32_t (*uloc_getDisplayName)(const char*, const char*, UChar*, int32_t, UErrorCode*) = nullptr;
    // i18n
    void* (*unumf_openForSkeletonAndLocale)(const UChar*, int32_t, const char*, UErrorCode*) = nullptr;
    void* (*unumf_openResult)(UErrorCode*) = nullptr;
    void (*unumf_formatDouble)(const void*, double, void*, UErrorCode*) = nullptr;
    int32_t (*unumf_resultToString)(const void*, UChar*, int32_t, UErrorCode*) = nullptr;
    void (*unumf_close)(void*) = nullptr;
    void (*unumf_closeResult)(void*) = nullptr;
    void* (*unum_open)(int, const UChar*, int32_t, const char*, void*, UErrorCode*) = nullptr;
    void (*unum_close)(void*) = nullptr;
    void (*unum_setAttribute)(void*, int, int32_t) = nullptr;
    double (*unum_parseDouble)(const void*, const UChar*, int32_t, int32_t*, UErrorCode*) = nullptr;
    void* (*udat_open)(int, int, const char*, const UChar*, int32_t, const UChar*, int32_t, UErrorCode*) = nullptr;
    void (*udat_close)(void*) = nullptr;
    int32_t (*udat_format)(const void*, double, UChar*, int32_t, void*, UErrorCode*) = nullptr;
    int32_t (*udat_toPattern)(const void*, int8_t, UChar*, int32_t, UErrorCode*) = nullptr;
    void* (*udatpg_open)(const char*, UErrorCode*) = nullptr;
    void (*udatpg_close)(void*) = nullptr;
    int32_t (*udatpg_getBestPattern)(void*, const UChar*, int32_t, UChar*, int32_t, UErrorCode*) = nullptr;
    void* (*ureldatefmt_open)(const char*, void*, int, int, UErrorCode*) = nullptr;
    void (*ureldatefmt_close)(void*) = nullptr;
    int32_t (*ureldatefmt_formatNumeric)(const void*, double, int, UChar*, int32_t, UErrorCode*) = nullptr;
    int32_t (*ureldatefmt_format)(const void*, double, int, UChar*, int32_t, UErrorCode*) = nullptr;
    void* (*ulistfmt_openForType)(const char*, int, int, UErrorCode*) = nullptr;
    void* (*ulistfmt_open)(const char*, UErrorCode*) = nullptr;
    void (*ulistfmt_close)(void*) = nullptr;
    int32_t (*ulistfmt_format)(const void*, const UChar* const*, const int32_t*, int32_t, UChar*, int32_t, UErrorCode*) = nullptr;
    void* (*ucol_open)(const char*, UErrorCode*) = nullptr;
    void (*ucol_close)(void*) = nullptr;
    void (*ucol_setStrength)(void*, int) = nullptr;
    void (*ucol_setAttribute)(void*, int, int, UErrorCode*) = nullptr;
    int (*ucol_strcollUTF8)(void*, const char*, int32_t, const char*, int32_t, UErrorCode*) = nullptr;
};

#if defined(_WIN32)
using Lib = HMODULE;
void* sym(Lib l, const char* n) { return l ? (void*)GetProcAddress(l, n) : nullptr; }
#else
using Lib = void*;
void* sym(Lib l, const char* n) { return l ? dlsym(l, n) : nullptr; }
#endif

const Icu& icu()
{
    static Icu* g = []
    {
        auto* x = new Icu();
        Lib uc = nullptr, in = nullptr;
        std::string suffix;
#if defined(_WIN32)
        uc = in = LoadLibraryExW(L"icu.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!uc)
        {
            uc = LoadLibraryExW(L"icuuc.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
            in = LoadLibraryExW(L"icuin.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        }
#elif defined(__ANDROID__)
        uc = in = dlopen("libicu.so", RTLD_NOW | RTLD_LOCAL);
#else
        // the distribution's ICU: try the plain names (a -dev package), then each version
        uc = dlopen("libicuuc.so", RTLD_NOW | RTLD_LOCAL);
        in = dlopen("libicui18n.so", RTLD_NOW | RTLD_LOCAL);
        for (int v = 99; v >= 50 && (!uc || !in); v--)
        {
            char a[64], b[64];
            snprintf(a, sizeof a, "libicuuc.so.%d", v);
            snprintf(b, sizeof b, "libicui18n.so.%d", v);
            Lib u2 = dlopen(a, RTLD_NOW | RTLD_LOCAL);
            if (!u2)
                continue;
            Lib i2 = dlopen(b, RTLD_NOW | RTLD_LOCAL);
            if (!i2)
            {
                dlclose(u2);
                continue;
            }
            uc = u2;
            in = i2;
        }
#endif
        if (!uc || !in)
            return x;
        // the version suffix of the names (Linux): u_getVersion, u_getVersion_74, ...
        if (!sym(uc, "u_getVersion"))
        {
            for (int v = 99; v >= 44; v--)
            {
                char n[48];
                snprintf(n, sizeof n, "u_getVersion_%d", v);
                if (sym(uc, n))
                {
                    suffix = "_" + std::to_string(v);
                    break;
                }
            }
        }
        auto get = [&](Lib l, const char* n) { return sym(l, (std::string(n) + suffix).c_str()); };
#define GM_ICU(lib, name) x->name = reinterpret_cast<decltype(x->name)>(get(lib, #name))
        GM_ICU(uc, u_getVersion);
        GM_ICU(uc, uloc_forLanguageTag);
        GM_ICU(uc, uloc_getDisplayName);
        GM_ICU(in, unumf_openForSkeletonAndLocale);
        GM_ICU(in, unumf_openResult);
        GM_ICU(in, unumf_formatDouble);
        GM_ICU(in, unumf_resultToString);
        GM_ICU(in, unumf_close);
        GM_ICU(in, unumf_closeResult);
        GM_ICU(in, unum_open);
        GM_ICU(in, unum_close);
        GM_ICU(in, unum_setAttribute);
        GM_ICU(in, unum_parseDouble);
        GM_ICU(in, udat_open);
        GM_ICU(in, udat_close);
        GM_ICU(in, udat_format);
        GM_ICU(in, udat_toPattern);
        GM_ICU(in, udatpg_open);
        GM_ICU(in, udatpg_close);
        GM_ICU(in, udatpg_getBestPattern);
        GM_ICU(in, ureldatefmt_open);
        GM_ICU(in, ureldatefmt_close);
        GM_ICU(in, ureldatefmt_formatNumeric);
        GM_ICU(in, ureldatefmt_format);
        GM_ICU(in, ulistfmt_openForType);
        GM_ICU(in, ulistfmt_open);
        GM_ICU(in, ulistfmt_close);
        GM_ICU(in, ulistfmt_format);
        GM_ICU(in, ucol_open);
        GM_ICU(in, ucol_close);
        GM_ICU(in, ucol_setStrength);
        GM_ICU(in, ucol_setAttribute);
        GM_ICU(in, ucol_strcollUTF8);
#undef GM_ICU
        if (x->u_getVersion && x->uloc_forLanguageTag)
        {
            uint8_t v[4] = {0, 0, 0, 0};
            x->u_getVersion(v);
            x->version = std::to_string(v[0]) + "." + std::to_string(v[1]);
            x->ok = true;
        }
        return x;
    }();
    return *g;
}

std::mutex gIcuLock; // ICU objects are made and used under this lock (the game calls from one thread; this is for safety)

std::string icuLocale(const std::string& tag)
{
    const Icu& I = icu();
    char buf[160];
    int32_t parsed = 0;
    UErrorCode e = 0;
    int32_t n = I.uloc_forLanguageTag(tag.c_str(), buf, (int32_t)sizeof buf, &parsed, &e);
    if (failed(e) || n <= 0)
        return tag;
    return std::string(buf, (size_t)n);
}

// Dates always use the Gregorian calendar, as GameMaker's dates and the CLDR side do (Thai, Persian, Saudi defaults differ)
std::string gregorian(const std::string& tag)
{
    std::string id = icuLocale(tag);
    return id + (id.find('@') == std::string::npos ? "@calendar=gregorian" : ";calendar=gregorian");
}

std::string clip(const UChar* b, int32_t n, UErrorCode e)
{
    if (failed(e) || n < 0)
        return std::string();
    return toU8(std::u16string_view(b, (size_t)n));
}

// Strips time zone fields from an ICU pattern ("h:mm:ss a zzzz" -> "h:mm:ss a"), so ICU matches the CLDR side, which shows no zone
std::u16string stripZone(const std::u16string& p)
{
    std::u16string out;
    bool quoted = false;
    for (size_t i = 0; i < p.size(); i++)
    {
        char16_t c = p[i];
        if (c == u'\'')
        {
            quoted = !quoted;
            out += c;
            continue;
        }
        if (!quoted && (c == u'z' || c == u'Z' || c == u'v' || c == u'V' || c == u'O' || c == u'X' || c == u'x'))
        {
            while (i + 1 < p.size() && p[i + 1] == c)
                i++;
            // a zone in parentheses, quoted or not: "(zzzz)", "'('zzzz')'"
            if (out.size() >= 3 && out.compare(out.size() - 3, 3, u"'('") == 0)
                out.resize(out.size() - 3);
            while (!out.empty() && (out.back() == u' ' || out.back() == 0xA0 || out.back() == 0x202F || out.back() == u'('))
                out.pop_back();
            if (p.compare(i + 1, 3, u"')'") == 0)
                i += 3;
            else if (i + 1 < p.size() && p[i + 1] == u')')
                i++;
            continue;
        }
        out += c;
    }
    while (!out.empty() && out[0] == u' ')
        out.erase(0, 1);
    return out;
}
} // namespace

std::string backendName()
{
    const Icu& I = icu();
    if (!I.ok)
        return "";
#if defined(_WIN32)
    return "Windows ICU " + I.version;
#elif defined(__ANDROID__)
    return "Android ICU " + I.version;
#else
    return "ICU " + I.version;
#endif
}

bool has(const std::string& f)
{
    const Icu& I = icu();
    if (!I.ok)
        return false;
    if (f == "number" || f == "currency" || f == "compact")
        return I.unumf_openForSkeletonAndLocale && I.unumf_formatDouble && I.unumf_resultToString;
    if (f == "date")
        return I.udat_open && I.udat_format && I.udat_toPattern;
    if (f == "relative")
        return I.ureldatefmt_open && I.ureldatefmt_formatNumeric;
    if (f == "list")
        return I.ulistfmt_format && (I.ulistfmt_openForType || I.ulistfmt_open);
    if (f == "collation")
        return I.ucol_open && I.ucol_strcollUTF8;
    if (f == "display_name")
        return I.uloc_getDisplayName != nullptr;
    return false;
}

bool formatNumber(const std::string& tag, double v, const NumOpts& o, std::string& out)
{
    const char* feature = o.style == StyleCurrency ? "currency" : (o.style == StyleCompactShort || o.style == StyleCompactLong) ? "compact" : "number";
    if (!has(feature))
        return false;
    const Icu& I = icu();
    // an ICU number skeleton for the options
    std::string sk;
    auto add = [&](const std::string& s)
    {
        if (!sk.empty())
            sk += " ";
        sk += s;
    };
    if (o.style == StylePercent)
        add("percent scale/100");
    else if (o.style == StyleCurrency)
    {
        if (o.currency.size() != 3)
            return false;
        add("currency/" + o.currency);
        add(o.curDisplay == CurNarrow ? "unit-width-narrow" : o.curDisplay == CurCode ? "unit-width-iso-code" : o.curDisplay == CurName ? "unit-width-full-name" : "unit-width-short");
    }
    else if (o.style == StyleCompactShort)
        add("compact-short");
    else if (o.style == StyleCompactLong)
        add("compact-long");
    else if (o.style == StyleScientific)
        add("scientific");
    if (o.maxSig > 0)
        add("@" + std::string((size_t)std::max(0, o.maxSig - 1), '#'));
    else if (o.minFrac >= 0 || o.maxFrac >= 0 || o.style == StyleDecimal || o.style == StylePercent || o.style == StyleScientific)
    {
        bool compact = o.style == StyleCompactShort || o.style == StyleCompactLong;
        if (!compact || o.minFrac >= 0 || o.maxFrac >= 0)
        {
            int defMin = 0, defMax = o.style == StylePercent ? 0 : 3;
            if (o.style == StyleCurrency)
            {
                int d, c, r;
                currencyDigits(o.currency, d, c, r);
                defMin = defMax = d;
            }
            int mn = o.minFrac >= 0 ? o.minFrac : std::min(defMin, o.maxFrac >= 0 ? o.maxFrac : defMin);
            int mx = o.maxFrac >= 0 ? o.maxFrac : std::max(defMax, mn);
            if (mx < mn)
                mx = mn;
            if (mx == 0)
                add("precision-integer");
            else
                add("." + std::string((size_t)mn, '0') + std::string((size_t)(mx - mn), '#'));
        }
    }
    if (o.minInt != 1 && o.minInt >= 0)
        add("integer-width/*" + std::string((size_t)o.minInt, '0'));
    if (!o.grouping)
        add("group-off");
    if (o.accounting && o.style == StyleCurrency)
        add(o.sign == SignAlways ? "sign-accounting-always" : o.sign == SignExceptZero ? "sign-accounting-except-zero" : "sign-accounting");
    else if (o.sign == SignAlways)
        add("sign-always");
    else if (o.sign == SignNever)
        add("sign-never");
    else if (o.sign == SignExceptZero)
        add("sign-except-zero");
    if (o.latin)
        add("numbering-system/latn");
    add("rounding-mode-half-up");
    std::lock_guard<std::mutex> lock(gIcuLock);
    std::u16string s16 = toU16(sk);
    UErrorCode e = 0;
    std::string id = icuLocale(tag);
    void* f = I.unumf_openForSkeletonAndLocale(s16.data(), (int32_t)s16.size(), id.c_str(), &e);
    if (failed(e) || !f)
        return false;
    void* r = I.unumf_openResult(&e);
    bool ok = false;
    if (!failed(e) && r)
    {
        I.unumf_formatDouble(f, v, r, &e);
        UChar buf[256];
        int32_t n = I.unumf_resultToString(r, buf, 256, &e);
        if (!failed(e) && n >= 0 && n < 256)
        {
            out = toU8(std::u16string_view(buf, (size_t)n));
            ok = true;
        }
        I.unumf_closeResult(r);
    }
    I.unumf_close(f);
    return ok;
}

bool parseNumber(const std::string& tag, const std::string& text, double& out)
{
    const Icu& I = icu();
    if (!I.ok || !I.unum_open || !I.unum_parseDouble)
        return false;
    std::lock_guard<std::mutex> lock(gIcuLock);
    std::u16string t = toU16(text);
    while (!t.empty() && (t.back() == u' ' || t.back() == 0xA0))
        t.pop_back();
    while (!t.empty() && (t[0] == u' ' || t[0] == 0xA0))
        t.erase(0, 1);
    std::string id = icuLocale(tag);
    // decimal, then percent: the one that reads the whole text
    for (int style : {1, 3})
    {
        UErrorCode e = 0;
        void* f = I.unum_open(style, nullptr, 0, id.c_str(), nullptr, &e);
        if (failed(e) || !f)
            continue;
        I.unum_setAttribute(f, 19 /* UNUM_LENIENT_PARSE */, 1);
        int32_t pos = 0;
        double v = I.unum_parseDouble(f, t.data(), (int32_t)t.size(), &pos, &e);
        I.unum_close(f);
        if (!failed(e) && pos == (int32_t)t.size() && pos > 0)
        {
            out = v;
            return true;
        }
    }
    return false;
}

bool formatDate(const std::string& tag, const Civil& c, int ds, int ts, std::string& out)
{
    if (!has("date"))
        return false;
    const Icu& I = icu();
    std::lock_guard<std::mutex> lock(gIcuLock);
    std::string id = gregorian(tag);
    UErrorCode e = 0;
    void* f = I.udat_open(ts, ds, id.c_str(), u"UTC", 3, nullptr, 0, &e);
    if (failed(e) || !f)
        return false;
    UChar pat[256];
    int32_t pn = I.udat_toPattern(f, 0, pat, 256, &e);
    I.udat_close(f);
    if (failed(e) || pn <= 0 || pn >= 256)
        return false;
    std::u16string p = stripZone(std::u16string(pat, (size_t)pn));
    e = 0;
    f = I.udat_open(-2 /* UDAT_PATTERN */, -2, id.c_str(), u"UTC", 3, p.data(), (int32_t)p.size(), &e);
    if (failed(e) || !f)
        return false;
    UChar buf[256];
    int32_t n = I.udat_format(f, unixMsFromCivil(c), buf, 256, nullptr, &e);
    I.udat_close(f);
    out = clip(buf, n, e);
    return !failed(e) && n < 256;
}

bool formatSkeleton(const std::string& tag, const Civil& c, const std::string& skeleton, std::string& out)
{
    const Icu& I = icu();
    if (!has("date") || !I.udatpg_open || !I.udatpg_getBestPattern)
        return false;
    std::lock_guard<std::mutex> lock(gIcuLock);
    std::string id = gregorian(tag);
    UErrorCode e = 0;
    void* g = I.udatpg_open(id.c_str(), &e);
    if (failed(e) || !g)
        return false;
    std::u16string sk = toU16(skeleton);
    UChar pat[256];
    int32_t pn = I.udatpg_getBestPattern(g, sk.data(), (int32_t)sk.size(), pat, 256, &e);
    I.udatpg_close(g);
    if (failed(e) || pn <= 0 || pn >= 256)
        return false;
    std::u16string p = stripZone(std::u16string(pat, (size_t)pn));
    void* f = I.udat_open(-2, -2, id.c_str(), u"UTC", 3, p.data(), (int32_t)p.size(), &e);
    if (failed(e) || !f)
        return false;
    UChar buf[256];
    int32_t n = I.udat_format(f, unixMsFromCivil(c), buf, 256, nullptr, &e);
    I.udat_close(f);
    out = clip(buf, n, e);
    return !failed(e) && n < 256;
}

bool formatRelative(const std::string& tag, double value, int unit, int width, bool words, std::string& out)
{
    if (!has("relative"))
        return false;
    const Icu& I = icu();
    std::lock_guard<std::mutex> lock(gIcuLock);
    std::string id = icuLocale(tag);
    UErrorCode e = 0;
    void* f = I.ureldatefmt_open(id.c_str(), nullptr, width == 0 ? 0 : 1, 256 /* UDISPCTX_CAPITALIZATION_NONE */, &e);
    if (failed(e) || !f)
        return false;
    UChar buf[256];
    int32_t n = (words && I.ureldatefmt_format) ? I.ureldatefmt_format(f, value, unit, buf, 256, &e)
                                                : I.ureldatefmt_formatNumeric(f, value, unit, buf, 256, &e);
    I.ureldatefmt_close(f);
    out = clip(buf, n, e);
    return !failed(e) && n < 256;
}

bool formatList(const std::string& tag, const std::vector<std::string>& items, int type, std::string& out)
{
    if (!has("list"))
        return false;
    const Icu& I = icu();
    std::lock_guard<std::mutex> lock(gIcuLock);
    std::string id = icuLocale(tag);
    UErrorCode e = 0;
    void* f = nullptr;
    if (I.ulistfmt_openForType)
        f = I.ulistfmt_openForType(id.c_str(), type == 1 ? 1 : type == 2 ? 2 : 0, type == 3 ? 1 : type == 2 ? 1 : 0, &e);
    else if (type == 0)
        f = I.ulistfmt_open(id.c_str(), &e);
    if (failed(e) || !f)
        return false;
    std::vector<std::u16string> u(items.size());
    std::vector<const UChar*> ptr(items.size());
    std::vector<int32_t> len(items.size());
    for (size_t k = 0; k < items.size(); k++)
    {
        u[k] = toU16(items[k]);
        ptr[k] = u[k].data();
        len[k] = (int32_t)u[k].size();
    }
    std::u16string buf(4096, 0);
    int32_t n = I.ulistfmt_format(f, ptr.data(), len.data(), (int32_t)items.size(), &buf[0], (int32_t)buf.size(), &e);
    if (e == 15 /* U_BUFFER_OVERFLOW_ERROR */ && n > 0)
    {
        buf.assign((size_t)n + 1, 0);
        e = 0;
        n = I.ulistfmt_format(f, ptr.data(), len.data(), (int32_t)items.size(), &buf[0], (int32_t)buf.size(), &e);
    }
    I.ulistfmt_close(f);
    out = clip(buf.data(), n, e);
    return !failed(e);
}

bool compare(const std::string& tag, const std::string& a, const std::string& b, int strength, bool numeric, int& out)
{
    if (!has("collation"))
        return false;
    const Icu& I = icu();
    std::lock_guard<std::mutex> lock(gIcuLock);
    // one collator per (locale, strength, numeric), kept
    static std::map<std::string, void*> cache;
    std::string key = tag + "|" + std::to_string(strength) + "|" + (numeric ? "1" : "0");
    void* c = nullptr;
    auto it = cache.find(key);
    if (it != cache.end())
        c = it->second;
    else
    {
        UErrorCode e = 0;
        c = I.ucol_open(icuLocale(tag).c_str(), &e);
        if (failed(e) || !c)
            return false;
        I.ucol_setStrength(c, strength == StrengthPrimary ? 0 : strength == StrengthSecondary ? 1 : 2);
        if (numeric)
            I.ucol_setAttribute(c, 7 /* UCOL_NUMERIC_COLLATION */, 17 /* UCOL_ON */, &e);
        if (cache.size() > 32)
        {
            for (auto& kv : cache)
                I.ucol_close(kv.second);
            cache.clear();
        }
        cache[key] = c;
    }
    UErrorCode e = 0;
    int r = I.ucol_strcollUTF8(c, a.data(), (int32_t)a.size(), b.data(), (int32_t)b.size(), &e);
    if (failed(e))
        return false;
    out = r < 0 ? -1 : r > 0 ? 1 : 0;
    return true;
}

bool displayName(const std::string& tag, const std::string& inTag, std::string& out)
{
    if (!has("display_name"))
        return false;
    const Icu& I = icu();
    std::lock_guard<std::mutex> lock(gIcuLock);
    UErrorCode e = 0;
    UChar buf[256];
    int32_t n = I.uloc_getDisplayName(icuLocale(tag).c_str(), icuLocale(inTag).c_str(), buf, 256, &e);
    out = clip(buf, n, e);
    return !failed(e) && n > 0 && n < 256;
}

// ------------------------------------------------------------------------------------------------------------------ the device

#if defined(_WIN32)
std::vector<std::string> preferredLanguages()
{
    std::vector<std::string> r;
    ULONG num = 0, len = 0;
    if (GetUserPreferredUILanguages(MUI_LANGUAGE_NAME, &num, nullptr, &len) && len > 0)
    {
        std::wstring buf(len, 0);
        if (GetUserPreferredUILanguages(MUI_LANGUAGE_NAME, &num, &buf[0], &len))
        {
            size_t a = 0;
            while (a < buf.size() && buf[a])
            {
                size_t b = buf.find(L'\0', a);
                std::wstring w = buf.substr(a, b - a);
                std::string s;
                for (wchar_t c : w)
                    s += (char)c;
                r.push_back(canonicalTag(s));
                a = b + 1;
            }
        }
    }
    if (r.empty())
        r.push_back(deviceLocale());
    return r;
}

std::string deviceLocale()
{
    wchar_t buf[LOCALE_NAME_MAX_LENGTH];
    if (GetUserDefaultLocaleName(buf, LOCALE_NAME_MAX_LENGTH) > 0)
    {
        std::string s;
        for (wchar_t* p = buf; *p; p++)
            s += (char)*p;
        return canonicalTag(s);
    }
    return "en-US";
}

std::string deviceRegion()
{
    // Windows 10 1709+: the home location, which can differ from the format's region
    using Fn = int(WINAPI*)(LPWSTR, int);
    static Fn f = (Fn)GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "GetUserDefaultGeoName");
    if (f)
    {
        wchar_t buf[16];
        if (f(buf, 16) > 0)
        {
            std::string s;
            for (wchar_t* p = buf; *p; p++)
                s += (char)*p;
            if (s.size() == 2 || s.size() == 3)
                return s;
        }
    }
    return parseTag(deviceLocale()).region;
}

#elif defined(__ANDROID__)

namespace
{
// Android: java.util / android.os through JNI. Android 12+ lets an app find the Java VM with JNI_GetCreatedJavaVMs.
std::string javaLocales(bool list)
{
    using Fn = jint (*)(JavaVM**, jsize, jsize*);
    static Fn getVms = []() -> Fn
    {
        void* h = dlopen("libnativehelper.so", RTLD_NOW | RTLD_LOCAL);
        return h ? (Fn)dlsym(h, "JNI_GetCreatedJavaVMs") : nullptr;
    }();
    if (!getVms)
        return "";
    JavaVM* vm = nullptr;
    jsize n = 0;
    if (getVms(&vm, 1, &n) != JNI_OK || n < 1 || !vm)
        return "";
    JNIEnv* env = nullptr;
    bool attached = false;
    if (vm->GetEnv((void**)&env, JNI_VERSION_1_6) != JNI_OK)
    {
        if (vm->AttachCurrentThread(&env, nullptr) != JNI_OK)
            return "";
        attached = true;
    }
    std::string out;
    if (list)
    {
        // LocaleList.getDefault().toLanguageTags()
        jclass cls = env->FindClass("android/os/LocaleList");
        if (cls)
        {
            jmethodID getDefault = env->GetStaticMethodID(cls, "getDefault", "()Landroid/os/LocaleList;");
            jmethodID tags = env->GetMethodID(cls, "toLanguageTags", "()Ljava/lang/String;");
            jobject ll = getDefault ? env->CallStaticObjectMethod(cls, getDefault) : nullptr;
            jstring s = ll && tags ? (jstring)env->CallObjectMethod(ll, tags) : nullptr;
            if (s)
            {
                const char* c = env->GetStringUTFChars(s, nullptr);
                out = c ? c : "";
                env->ReleaseStringUTFChars(s, c);
            }
        }
    }
    else
    {
        // Locale.getDefault(Locale.Category.FORMAT).toLanguageTag()
        jclass cat = env->FindClass("java/util/Locale$Category");
        jclass loc = env->FindClass("java/util/Locale");
        if (cat && loc)
        {
            jfieldID fmt = env->GetStaticFieldID(cat, "FORMAT", "Ljava/util/Locale$Category;");
            jobject c = fmt ? env->GetStaticObjectField(cat, fmt) : nullptr;
            jmethodID getDefault = env->GetStaticMethodID(loc, "getDefault", "(Ljava/util/Locale$Category;)Ljava/util/Locale;");
            jmethodID tag = env->GetMethodID(loc, "toLanguageTag", "()Ljava/lang/String;");
            jobject l = c && getDefault ? env->CallStaticObjectMethod(loc, getDefault, c) : nullptr;
            jstring s = l && tag ? (jstring)env->CallObjectMethod(l, tag) : nullptr;
            if (s)
            {
                const char* ch = env->GetStringUTFChars(s, nullptr);
                out = ch ? ch : "";
                env->ReleaseStringUTFChars(s, ch);
            }
        }
    }
    if (env->ExceptionCheck())
        env->ExceptionClear();
    if (attached)
        vm->DetachCurrentThread();
    return out;
}

std::string prop(const char* name)
{
    char v[PROP_VALUE_MAX] = {0};
    return __system_property_get(name, v) > 0 ? std::string(v) : std::string();
}
} // namespace

std::vector<std::string> preferredLanguages()
{
    std::vector<std::string> r;
    for (const auto& t : split(javaLocales(true), ','))
        if (!t.empty())
            r.push_back(canonicalTag(t));
    if (r.empty())
    {
        std::string p = prop("persist.sys.locale");
        if (p.empty())
            p = prop("ro.product.locale");
        if (!p.empty())
            r.push_back(canonicalTag(p));
    }
    if (r.empty())
        r.push_back("en-US");
    return r;
}

std::string deviceLocale()
{
    std::string s = javaLocales(false);
    if (!s.empty())
        return canonicalTag(s);
    return preferredLanguages()[0];
}

std::string deviceRegion() { return parseTag(deviceLocale()).region; }

#else // Linux

namespace
{
std::string env(const char* n)
{
    const char* v = getenv(n);
    return v ? std::string(v) : std::string();
}
bool usable(const std::string& s) { return !s.empty() && s != "C" && s != "POSIX" && s.rfind("C.", 0) != 0; }
} // namespace

std::vector<std::string> preferredLanguages()
{
    std::vector<std::string> r;
    // LANGUAGE is a list ("es_MX:es:en") and counts only when a locale is set (gettext's rule)
    std::string first = env("LC_ALL");
    if (!usable(first))
        first = env("LC_MESSAGES");
    if (!usable(first))
        first = env("LANG");
    std::string list = env("LANGUAGE");
    if (usable(first) && !list.empty())
        for (const auto& t : split(list, ':'))
            if (usable(t))
                r.push_back(canonicalTag(t));
    if (usable(first))
    {
        std::string c = canonicalTag(first);
        bool there = false;
        for (const auto& x : r)
            there = there || x == c;
        if (!there)
            r.push_back(c);
    }
    if (r.empty())
        r.push_back("en-US");
    return r;
}

std::string deviceLocale()
{
    for (const char* n : {"LC_ALL", "LC_NUMERIC", "LC_TIME", "LANG"})
    {
        std::string v = env(n);
        if (usable(v))
            return canonicalTag(v);
    }
    return "en-US";
}

std::string deviceRegion() { return parseTag(deviceLocale()).region; }
#endif

} // namespace sys
} // namespace gmlc

#endif
