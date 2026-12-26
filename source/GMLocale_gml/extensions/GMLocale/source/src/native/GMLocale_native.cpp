// GMLocale extension: the GML functions (declarations generated from spec.gmidl in code_gen/native). Each one asks the system side
// (src/platform) when the source is System and the system can do it, else the built-in CLDR data (src/core).
#include "GMLocale_native.h"

#include "lc_core.h"
#include "lc_sys.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <new>

using namespace gmlc;

#define GMLOCALE_VERSION "1.0.0"

namespace
{
int gErrorCode = 0;
std::string gError;
int gSource = 0; // LocaleSource
std::string gCurrent;

int bad(int code, std::string message)
{
    gErrorCode = code;
    gError = std::move(message);
    return code;
}
void good()
{
    gErrorCode = 0;
    gError.clear();
}

template <typename R, typename F> R careful(R onError, F&& f)
{
#if defined(__cpp_exceptions) || defined(_CPPUNWIND)
    try
    {
        good();
        return f();
    }
    catch (const std::bad_alloc&)
    {
        bad(-3, "not enough memory");
    }
    catch (const std::exception& e)
    {
        bad(-3, e.what());
    }
    catch (...)
    {
        bad(-3, "failed");
    }
    return onError;
#else
    (void)onError;
    good();
    return f();
#endif
}

bool useSystem(const char* feature) { return gSource == 0 && sys::has(feature); }

const std::string& current()
{
    if (gCurrent.empty())
    {
        gCurrent = sys::deviceLocale();
        if (gCurrent.empty())
            gCurrent = "en-US";
    }
    return gCurrent;
}

std::string tagOf(std::string_view tag) { return tag.empty() ? current() : canonicalTag(tag); }

std::string jsonEscape(std::string_view s)
{
    std::string r;
    for (unsigned char c : s)
    {
        switch (c)
        {
        case '"': r += "\\\""; break;
        case '\\': r += "\\\\"; break;
        case '\n': r += "\\n"; break;
        case '\r': r += "\\r"; break;
        case '\t': r += "\\t"; break;
        default:
            if (c < 0x20)
            {
                char b[8];
                snprintf(b, sizeof b, "\\u%04x", c);
                r += b;
            }
            else
                r += (char)c;
        }
    }
    return r;
}

std::vector<std::string> splitItems(std::string_view items)
{
    if (items.empty())
        return {};
    return split(items, '\x1f');
}
} // namespace

// ------------------------------------------------------------------------------------------------------------------ general

std::string locale_get_version() { return "GMLocale " GMLOCALE_VERSION; }
bool locale_is_ready() { return true; }
std::int32_t locale_last_error_code() { return gErrorCode; }
std::string locale_last_error() { return gError; }

std::int32_t locale_set_source(std::int32_t source)
{
    if (source != 0 && source != 1)
        return bad(-1, "source must be LocaleSource.System or LocaleSource.Cldr");
    gSource = source;
    good();
    return 0;
}

std::int32_t locale_get_source() { return gSource; }

std::string locale_get_backend()
{
    if (gSource == 1)
        return "CLDR " + std::string(dataVersion());
    std::string b = sys::backendName();
    return b.empty() ? "none" : b;
}

std::string locale_feature_source(std::string_view kind)
{
    std::string k(kind);
    if (k == "plural")
        return "cldr";
    if (k == "bidi")
        return "sheenbidi";
    return useSystem(k.c_str()) ? "system" : "cldr";
}

std::string locale_cldr_version() { return std::string(dataVersion()); }

// ------------------------------------------------------------------------------------------------------------------ device

std::string __locale_preferred_languages()
{
    return careful<std::string>("", []
    {
        std::string r;
        for (const auto& t : sys::preferredLanguages())
        {
            if (!r.empty())
                r += ",";
            r += t;
        }
        return r;
    });
}

std::string locale_get_device_locale() { return careful<std::string>("en-US", [] { return sys::deviceLocale(); }); }
std::string locale_get_device_region() { return careful<std::string>("", [] { return sys::deviceRegion(); }); }

std::int32_t locale_set_current(std::string_view tag)
{
    if (tag.empty())
    {
        gCurrent.clear();
        current();
        good();
        return 0;
    }
    gCurrent = canonicalTag(tag);
    good();
    return 0;
}

std::string locale_get_current() { return current(); }

// ------------------------------------------------------------------------------------------------------------------ tags

std::string locale_canonicalize(std::string_view tag) { return careful<std::string>("", [&] { return canonicalTag(tag); }); }
std::string locale_maximize(std::string_view tag) { return careful<std::string>("", [&] { return maximize(tag); }); }
std::string locale_minimize(std::string_view tag) { return careful<std::string>("", [&] { return minimize(tag); }); }

std::string __locale_negotiate(std::string_view supported, std::string_view preferred, std::string_view fallback)
{
    return careful<std::string>(std::string(fallback), [&]
    {
        std::vector<std::string> pref;
        if (preferred.empty())
            pref = sys::preferredLanguages();
        else
            for (const auto& p : split(preferred, ','))
                pref.push_back(p);
        std::vector<std::string> sup;
        for (const auto& s : split(supported, ','))
            if (!s.empty())
                sup.push_back(s);
        return negotiate(pref, sup, fallback);
    });
}

std::string locale_get_display_name(std::string_view tag, std::string_view inTag)
{
    return careful<std::string>("", [&]
    {
        std::string t = tagOf(tag), in = inTag.empty() ? current() : canonicalTag(inTag);
        std::string out;
        if (useSystem("display_name") && sys::displayName(t, in, out))
            return out;
        if (parseTag(in).language == parseTag(t).language)
            return autonym(t);
        if (parseTag(in).language == "en")
            return englishName(t);
        return autonym(t);
    });
}

bool locale_is_right_to_left(std::string_view tag) { return careful<bool>(false, [&] { return loc(tagOf(tag)).rtl; }); }
std::int32_t locale_get_first_day_of_week(std::string_view tag)
{
    return careful<std::int32_t>(1, [&] { return firstDayOfWeek(loc(tagOf(tag)).region); });
}
bool locale_uses_24_hour(std::string_view tag) { return careful<bool>(true, [&] { return uses24Hour(loc(tagOf(tag)).region); }); }
std::string locale_get_measurement_system(std::string_view tag)
{
    return careful<std::string>("metric", [&] { return measurementSystem(loc(tagOf(tag)).region); });
}
std::string locale_get_currency(std::string_view tag)
{
    return careful<std::string>("", [&] { return regionCurrency(loc(tagOf(tag)).region); });
}

std::string __locale_available()
{
    return careful<std::string>("", []
    {
        std::string r;
        for (int i = 0; i < dataLocaleCount(); i++)
        {
            if (i)
                r += ",";
            r += dataLocaleAt(i);
        }
        return r;
    });
}

// ------------------------------------------------------------------------------------------------------------------ plurals

std::string locale_plural(double number, std::string_view tag)
{
    return careful<std::string>("other", [&] { return std::string(pluralName(pluralOf(tagOf(tag), number, false))); });
}

std::string locale_plural_text(std::string_view number, std::string_view tag)
{
    return careful<std::string>("other", [&] { return std::string(pluralName(plural(tagOf(tag), number, false))); });
}

std::string locale_plural_ordinal(double number, std::string_view tag)
{
    return careful<std::string>("other", [&] { return std::string(pluralName(pluralOf(tagOf(tag), number, true))); });
}

std::string __locale_plural_categories(std::string_view tag, bool ordinal)
{
    return careful<std::string>("other", [&]
    {
        std::string r;
        auto cats = pluralCategories(tagOf(tag), ordinal);
        std::sort(cats.begin(), cats.end());
        cats.erase(std::unique(cats.begin(), cats.end()), cats.end());
        for (int c : cats)
        {
            if (!r.empty())
                r += ",";
            r += pluralName(c);
        }
        return r;
    });
}

// ------------------------------------------------------------------------------------------------------------------ numbers

std::string __locale_format_number(double value, std::int32_t style, std::string_view options, std::string_view tag)
{
    return careful<std::string>("", [&]
    {
        if (style < 0 || style > 5)
        {
            bad(-1, "unknown number style");
            return std::string();
        }
        NumOpts o = parseNumOpts(style, options);
        if (o.style == StyleCurrency && o.currency.size() != 3)
        {
            bad(-1, "money needs a currency: cur=USD");
            return std::string();
        }
        std::string t = tagOf(tag), out;
        const char* feature = o.style == StyleCurrency ? "currency" : (o.style == StyleCompactShort || o.style == StyleCompactLong) ? "compact" : "number";
        if (useSystem(feature) && std::isfinite(value) && sys::formatNumber(t, value, o, out))
            return out;
        return formatNumber(loc(t), value, o);
    });
}

double __locale_parse_number(std::string_view text, std::string_view tag)
{
    return careful<double>(std::numeric_limits<double>::quiet_NaN(), [&]
    {
        std::string t = tagOf(tag);
        double v = 0;
        if (useSystem("number") && sys::parseNumber(t, std::string(text), v))
            return v;
        if (parseNumber(loc(t), text, v))
            return v;
        bad(-1, "no number in the text");
        return std::numeric_limits<double>::quiet_NaN();
    });
}

std::string __locale_symbols(std::string_view tag)
{
    return careful<std::string>("{}", [&]
    {
        const Loc& l = loc(tagOf(tag));
        Symbols s = symbols(l);
        std::string digits = toU8(l.digits);
        return "{\"decimal\":\"" + jsonEscape(s.decimal) + "\",\"group\":\"" + jsonEscape(s.group) + "\",\"percent\":\"" + jsonEscape(s.percent) +
               "\",\"plus\":\"" + jsonEscape(s.plus) + "\",\"minus\":\"" + jsonEscape(s.minus) + "\",\"exponential\":\"" +
               jsonEscape(s.exponential) + "\",\"per_mille\":\"" + jsonEscape(s.perMille) + "\",\"infinity_sign\":\"" + jsonEscape(s.infinity) +
               "\",\"nan_sign\":\"" + jsonEscape(s.nan) + "\",\"time_separator\":\"" + jsonEscape(s.timeSep) + "\",\"digits\":\"" + jsonEscape(digits) +
               "\",\"numbering_system\":\"" + jsonEscape(l.numbering) + "\"}";
    });
}

std::string locale_get_currency_symbol(std::string_view code, std::int32_t display, std::string_view tag)
{
    return careful<std::string>("", [&] { return currencySymbol(loc(tagOf(tag)), code, display); });
}

// ------------------------------------------------------------------------------------------------------------------ dates

std::string __locale_format_date(double datetime, std::int32_t ds, std::int32_t ts, std::string_view tag)
{
    return careful<std::string>("", [&]
    {
        if (ds < -1 || ds > 3 || ts < -1 || ts > 3 || (ds < 0 && ts < 0))
        {
            bad(-1, "date_style and time_style must be LocaleDateStyle values, not both None");
            return std::string();
        }
        std::string t = tagOf(tag), out;
        Civil c = civilFromGm(datetime);
        if (useSystem("date") && sys::formatDate(t, c, ds, ts, out))
            return out;
        return formatDate(loc(t), c, ds, ts);
    });
}

std::string __locale_format_skeleton(double datetime, std::string_view skeleton, std::string_view tag)
{
    return careful<std::string>("", [&]
    {
        if (skeleton.empty())
        {
            bad(-1, "empty skeleton");
            return std::string();
        }
        std::string t = tagOf(tag), out;
        Civil c = civilFromGm(datetime);
        if (useSystem("date") && sys::formatSkeleton(t, c, std::string(skeleton), out))
            return out;
        return formatSkeleton(loc(t), c, skeleton);
    });
}

std::string locale_get_date_pattern(std::int32_t ds, std::int32_t ts, std::string_view tag)
{
    return careful<std::string>("", [&] { return datePattern(loc(tagOf(tag)), ds, ts); });
}

std::string locale_get_month_name(std::int32_t month, std::int32_t width, std::string_view tag)
{
    return careful<std::string>("", [&]
    {
        if (month < 1 || month > 12 || width < 0 || width > 2)
        {
            bad(-1, "month must be 1-12 and width 0-2");
            return std::string();
        }
        return monthName(loc(tagOf(tag)), month, width, true);
    });
}

std::string locale_get_weekday_name(std::int32_t day, std::int32_t width, std::string_view tag)
{
    return careful<std::string>("", [&]
    {
        if (day < 0 || day > 6 || width < 0 || width > 3)
        {
            bad(-1, "day must be 0-6 (0 = Sunday) and width 0-3");
            return std::string();
        }
        return weekdayName(loc(tagOf(tag)), day, width, true);
    });
}

std::string __locale_format_relative(double value, std::string_view unit, std::int32_t flags, std::string_view tag)
{
    return careful<std::string>("", [&]
    {
        int u = relUnitOf(unit);
        if (u < 0)
        {
            bad(-1, "unknown unit: year, quarter, month, week, day, hour, minute or second");
            return std::string();
        }
        std::string t = tagOf(tag), out;
        int width = (flags & 1) ? 1 : 0;
        bool words = (flags & 2) != 0;
        if (useSystem("relative") && std::isfinite(value) && sys::formatRelative(t, value, u, width, words, out))
            return out;
        return formatRelative(loc(t), value, u, width, words);
    });
}

std::string __locale_format_list(std::string_view items, std::int32_t type, std::string_view tag)
{
    return careful<std::string>("", [&]
    {
        auto v = splitItems(items);
        std::string t = tagOf(tag), out;
        if (useSystem("list") && sys::formatList(t, v, type, out))
            return out;
        return formatList(loc(t), v, type);
    });
}

// ------------------------------------------------------------------------------------------------------------------ sorting

std::int32_t __locale_compare(std::string_view a, std::string_view b, std::int32_t options, std::string_view tag)
{
    return careful<std::int32_t>(0, [&]
    {
        int strength = options & 3, out = 0;
        bool numeric = (options & 4) != 0;
        std::string t = tagOf(tag);
        if (useSystem("collation") && sys::compare(t, std::string(a), std::string(b), strength, numeric, out))
            return out;
        return compareText(loc(t), a, b, strength, numeric);
    });
}

std::string __locale_sort(std::string_view items, std::int32_t options, std::string_view tag)
{
    return careful<std::string>("", [&]
    {
        auto v = splitItems(items);
        std::vector<int> order(v.size());
        for (size_t k = 0; k < v.size(); k++)
            order[k] = (int)k;
        int strength = options & 3;
        bool numeric = (options & 4) != 0;
        std::string t = tagOf(tag);
        bool sysOk = useSystem("collation");
        const Loc& l = loc(t);
        if (!sysOk)
            order = sortOrder(l, v, strength, numeric);
        else
        std::stable_sort(order.begin(), order.end(), [&](int x, int y)
        {
            int r = 0;
            if (!(sysOk && sys::compare(t, v[(size_t)x], v[(size_t)y], strength, numeric, r)))
                r = compareText(l, v[(size_t)x], v[(size_t)y], strength, numeric);
            return r < 0;
        });
        std::string out;
        for (size_t k = 0; k < order.size(); k++)
        {
            if (k)
                out += ",";
            out += std::to_string(order[k]);
        }
        return out;
    });
}

// ------------------------------------------------------------------------------------------------------------------ bidi

std::string locale_bidi_visual(std::string_view text, std::int32_t base, bool shape)
{
    return careful<std::string>(std::string(text), [&] { return bidiVisual(text, base, shape); });
}

std::string __locale_bidi_runs(std::string_view text, std::int32_t base)
{
    return careful<std::string>("{\"base\":0,\"runs\":[]}", [&]
    {
        int resolved = 0;
        auto runs = bidiRuns(text, base, resolved);
        std::string r = "{\"base\":" + std::to_string(resolved ? 2 : 1) + ",\"runs\":[";
        for (size_t k = 0; k < runs.size(); k++)
        {
            if (k)
                r += ",";
            r += "{\"text\":\"" + jsonEscape(runs[k].text) + "\",\"start\":" + std::to_string(runs[k].start) +
                 ",\"length\":" + std::to_string(runs[k].length) + ",\"level\":" + std::to_string(runs[k].level) + "}";
        }
        return r + "]}";
    });
}

std::int32_t locale_bidi_direction(std::string_view text) { return careful<std::int32_t>(0, [&] { return bidiDirection(text); }); }

std::string locale_shape_arabic(std::string_view text)
{
    return careful<std::string>(std::string(text), [&] { return shapeArabic(text); });
}
