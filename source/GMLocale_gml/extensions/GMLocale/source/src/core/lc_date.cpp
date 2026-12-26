// GMLocale: dates and times from CLDR patterns, skeletons, relative time ("3 minutes ago") and lists ("a, b and c").
// A date is a set of fields (year ... second) as GameMaker's date functions give them: no time zone is applied anywhere.
#include "lc_core.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace gmlc
{

// ------------------------------------------------------------------------------------------------------------------ calendar

static long long daysFromCivil(int y, int m, int d)
{
    y -= m <= 2;
    long long era = (y >= 0 ? y : y - 399) / 400;
    long long yoe = y - era * 400;
    long long doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    long long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468; // days since 1970-01-01
}

static void civilFromDays(long long z, int& y, int& m, int& d)
{
    z += 719468;
    long long era = (z >= 0 ? z : z - 146096) / 146097;
    long long doe = z - era * 146097;
    long long yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    long long yy = yoe + era * 400;
    long long doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    long long mp = (5 * doy + 2) / 153;
    d = (int)(doy - (153 * mp + 2) / 5 + 1);
    m = (int)(mp < 10 ? mp + 3 : mp - 9);
    y = (int)(yy + (m <= 2));
}

Civil civilFromGm(double gm)
{
    Civil c;
    if (!std::isfinite(gm))
        gm = 25569;
    // whole milliseconds, rounded: GameMaker keeps the time of day as a fraction of a day
    long long ms = (long long)std::llround(gm * 86400000.0);
    long long day = ms >= 0 ? ms / 86400000 : -((-ms + 86399999) / 86400000);
    long long rest = ms - day * 86400000;
    long long unixDay = day - 25569;
    civilFromDays(unixDay, c.year, c.month, c.day);
    c.hour = (int)(rest / 3600000);
    c.minute = (int)(rest / 60000 % 60);
    c.second = (int)(rest / 1000 % 60);
    c.millis = (int)(rest % 1000);
    long long wd = (unixDay % 7 + 7 + 4) % 7; // 1970-01-01 was a Thursday
    c.weekday = (int)wd;
    return c;
}

double gmFromCivil(const Civil& c)
{
    long long days = daysFromCivil(c.year, c.month, c.day) + 25569;
    return (double)days + (c.hour * 3600000.0 + c.minute * 60000.0 + c.second * 1000.0 + c.millis) / 86400000.0;
}

double unixMsFromCivil(const Civil& c)
{
    return (double)daysFromCivil(c.year, c.month, c.day) * 86400000.0 + c.hour * 3600000.0 + c.minute * 60000.0 + c.second * 1000.0 +
           c.millis;
}

// ------------------------------------------------------------------------------------------------------------------ names

std::string monthName(const Loc& l, int month, int width, bool standalone)
{
    const char* w = width == 1 ? "a" : width == 2 ? "n" : "w";
    auto v = l.list(std::string("M.") + (standalone ? "s." : "f.") + w);
    if (month < 1 || month > 12 || v.size() != 12)
        return std::to_string(month);
    return std::string(v[(size_t)month - 1]);
}

std::string weekdayName(const Loc& l, int day, int width, bool standalone)
{
    const char* w = width == 1 ? "a" : width == 2 ? "n" : width == 3 ? "s" : "w";
    auto v = l.list(std::string("D.") + (standalone ? "s." : "f.") + w);
    day = ((day % 7) + 7) % 7;
    if (v.size() != 7)
        return std::to_string(day);
    return std::string(v[(size_t)day]);
}

// ------------------------------------------------------------------------------------------------------------------ patterns

static std::string pad(const Loc& l, long long v, int width)
{
    char buf[32];
    snprintf(buf, sizeof buf, "%0*lld", width, v);
    return localDigits(l, buf);
}

std::string formatPattern(const Loc& l, const Civil& c, std::string_view pat)
{
    std::string out;
    size_t i = 0;
    while (i < pat.size())
    {
        char ch = pat[i];
        if (ch == '\'')
        {
            if (i + 1 < pat.size() && pat[i + 1] == '\'')
            {
                out += '\'';
                i += 2;
                continue;
            }
            size_t e = pat.find('\'', i + 1);
            while (e != std::string_view::npos && e + 1 < pat.size() && pat[e + 1] == '\'')
            {
                out += std::string(pat.substr(i + 1, e - i - 1)) + "'";
                i = e + 1;
                e = pat.find('\'', i + 1);
            }
            if (e == std::string_view::npos)
            {
                out += std::string(pat.substr(i + 1));
                break;
            }
            out += std::string(pat.substr(i + 1, e - i - 1));
            i = e + 1;
            continue;
        }
        if (!((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')))
        {
            out += ch;
            i++;
            continue;
        }
        size_t j = i;
        while (j < pat.size() && pat[j] == ch)
            j++;
        int n = (int)(j - i);
        i = j;
        switch (ch)
        {
        case 'G': {
            auto e = l.list("era");
            out += e.size() == 2 ? std::string(e[c.year > 0 ? 1 : 0]) : std::string(c.year > 0 ? "AD" : "BC");
            break;
        }
        case 'y':
        case 'Y':
        case 'u':
            if (n == 2)
                out += pad(l, ((c.year % 100) + 100) % 100, 2);
            else
                out += pad(l, c.year, n);
            break;
        case 'M':
        case 'L': {
            bool sa = ch == 'L';
            if (n <= 2)
                out += pad(l, c.month, n);
            else
                out += monthName(l, c.month, n == 3 ? 1 : n == 4 ? 0 : 2, sa);
            break;
        }
        case 'd':
            out += pad(l, c.day, n);
            break;
        case 'D': {
            long long doy = daysFromCivil(c.year, c.month, c.day) - daysFromCivil(c.year, 1, 1) + 1;
            out += pad(l, doy, n);
            break;
        }
        case 'E':
            out += weekdayName(l, c.weekday, n <= 3 ? 1 : n == 4 ? 0 : n == 5 ? 2 : 3, false);
            break;
        case 'c':
        case 'e':
            if (n <= 2)
            {
                int fd = firstDayOfWeek(l.region);
                out += pad(l, ((c.weekday - fd + 7) % 7) + 1, n);
            }
            else
                out += weekdayName(l, c.weekday, n == 3 ? 1 : n == 4 ? 0 : n == 5 ? 2 : 3, ch == 'c');
            break;
        case 'a':
        case 'b':
        case 'B': {
            auto ap = l.list("ap");
            out += ap.size() == 2 ? std::string(ap[c.hour < 12 ? 0 : 1]) : std::string(c.hour < 12 ? "AM" : "PM");
            break;
        }
        case 'h': {
            int h = c.hour % 12;
            out += pad(l, h == 0 ? 12 : h, n);
            break;
        }
        case 'H':
            out += pad(l, c.hour, n);
            break;
        case 'K':
            out += pad(l, c.hour % 12, n);
            break;
        case 'k':
            out += pad(l, c.hour == 0 ? 24 : c.hour, n);
            break;
        case 'm':
            out += pad(l, c.minute, n);
            break;
        case 's':
            out += pad(l, c.second, n);
            break;
        case 'S': {
            char buf[8];
            snprintf(buf, sizeof buf, "%03d", c.millis);
            std::string f(buf);
            while ((int)f.size() < n)
                f += '0';
            out += localDigits(l, f.substr(0, (size_t)n));
            break;
        }
        case 'z':
        case 'Z':
        case 'O':
        case 'v':
        case 'V':
        case 'X':
        case 'x':
            // no time zones: the field and the space before it go away
            while (!out.empty() && (out.back() == ' '))
                out.pop_back();
            break;
        default:
            break;
        }
    }
    // a time zone field in parentheses ("H:mm:ss (zzzz)") leaves them empty; one at the start leaves a space
    out = replaceAll(replaceAll(out, " ()", ""), "()", "");
    while (!out.empty() && out[0] == ' ')
        out.erase(0, 1);
    while (!out.empty() && out.back() == ' ')
        out.pop_back();
    return out;
}

static const char* styleName(int s)
{
    switch (s)
    {
    case DateFull: return "full";
    case DateLong: return "long";
    case DateMedium: return "medium";
    default: return "short";
    }
}

std::string datePattern(const Loc& l, int ds, int ts)
{
    std::string d = ds >= 0 ? std::string(l.get(std::string("df.") + styleName(ds))) : "";
    std::string t = ts >= 0 ? std::string(l.get(std::string("tf.") + styleName(ts))) : "";
    // time zone names are not shown: full and long times end in "z" / "zzzz"; formatPattern drops them
    if (ds >= 0 && ts >= 0)
    {
        std::string glue(l.get(std::string("dtf.") + styleName(ds)));
        if (glue.empty())
            glue = "{1} {0}";
        return replaceAll(replaceAll(glue, "{1}", d), "{0}", t);
    }
    return ds >= 0 ? d : t;
}

std::string formatDate(const Loc& l, const Civil& c, int ds, int ts) { return formatPattern(l, c, datePattern(l, ds, ts)); }

std::string skeletonPattern(const Loc& l, std::string_view skIn)
{
    std::string sk(skIn);
    // j: the hour the region prefers
    bool h12 = !uses24Hour(l.region);
    std::string hourChar = h12 ? "h" : "H";
    sk = replaceAll(sk, "j", hourChar);
    sk = replaceAll(sk, "a", "");
    // split into date and time parts
    std::string date, time;
    for (char c : sk)
    {
        if (std::string("hHkKms").find(c) != std::string::npos)
            time += c;
        else
            date += c;
    }
    auto lookup = [&](const std::string& s) -> std::string
    {
        if (s.empty())
            return "";
        auto v = l.get("sk." + s);
        if (!v.empty())
            return std::string(v);
        // nearest: the same letters with fewer repeats, or the other hour cycle
        std::string alt = s;
        if (alt.find('h') != std::string::npos)
            alt = replaceAll(alt, "h", "H");
        else if (alt.find('H') != std::string::npos)
            alt = replaceAll(alt, "H", "h");
        v = l.get("sk." + alt);
        if (!v.empty())
            return std::string(v);
        std::string shorter = replaceAll(replaceAll(s, "MMMM", "MMM"), "EEEE", "E");
        v = l.get("sk." + shorter);
        if (!v.empty())
        {
            std::string r(v);
            if (s.find("MMMM") != std::string::npos)
                r = replaceAll(r, "MMM", "MMMM");
            if (s.find("EEEE") != std::string::npos)
                r = replaceAll(r, "E", "EEEE");
            return r;
        }
        return "";
    };
    // the date part may ask for EEEE or MMMM that the data only has as E / MMM
    std::string dp = lookup(date), tp = lookup(time);
    if (dp.empty() && !date.empty())
    {
        bool wide = date.find("MMMM") != std::string::npos, abbr = !wide && date.find("MMM") != std::string::npos;
        dp = datePattern(l, wide ? (date.find('E') != std::string::npos ? DateFull : DateLong) : abbr ? DateMedium : DateShort, DateNone);
    }
    if (tp.empty() && !time.empty())
        tp = datePattern(l, DateNone, time.find('s') != std::string::npos ? DateMedium : DateShort);
    if (!dp.empty() && !tp.empty())
    {
        int style = date.find("MMMM") != std::string::npos ? (date.find('E') != std::string::npos ? DateFull : DateLong)
                    : date.find("MMM") != std::string::npos ? DateMedium
                                                           : DateShort;
        std::string glue(l.get(std::string("dtf.") + styleName(style)));
        if (glue.empty())
            glue = "{1} {0}";
        return replaceAll(replaceAll(glue, "{1}", dp), "{0}", tp);
    }
    return dp.empty() ? tp : dp;
}

std::string formatSkeleton(const Loc& l, const Civil& c, std::string_view sk) { return formatPattern(l, c, skeletonPattern(l, sk)); }

// ------------------------------------------------------------------------------------------------------------------ relative time

int relUnitOf(std::string_view nIn)
{
    std::string n = lower(nIn);
    if (!n.empty() && n.back() == 's')
        n.pop_back();
    static const char* names[] = {"year", "quarter", "month", "week", "day", "hour", "minute", "second"};
    for (int k = 0; k < 8; k++)
        if (n == names[k])
            return k;
    return -1;
}

void relativeUnitFor(double seconds, double& value, int& unit)
{
    double a = std::fabs(seconds);
    double v;
    if (a < 60)
    {
        unit = UnitSecond;
        v = seconds;
    }
    else if (a < 3600)
    {
        unit = UnitMinute;
        v = seconds / 60;
    }
    else if (a < 86400)
    {
        unit = UnitHour;
        v = seconds / 3600;
    }
    else if (a < 7 * 86400)
    {
        unit = UnitDay;
        v = seconds / 86400;
    }
    else if (a < 30 * 86400)
    {
        unit = UnitWeek;
        v = seconds / (7 * 86400);
    }
    else if (a < 365 * 86400)
    {
        unit = UnitMonth;
        v = seconds / (30.436875 * 86400);
    }
    else
    {
        unit = UnitYear;
        v = seconds / (365.2425 * 86400);
    }
    // round half away from zero to a whole number ("3 minutes ago" for 200 s)
    value = v < 0 ? -std::floor(-v + 0.5) : std::floor(v + 0.5);
    if (value == 0)
        value = seconds < 0 ? -0.0 : 0.0;
}

std::string formatRelative(const Loc& l, double value, int unit, int width, bool numericAuto)
{
    static const char* names[] = {"year", "quarter", "month", "week", "day", "hour", "minute", "second"};
    if (unit < 0 || unit > 7)
        return "";
    if (unit == UnitQuarter)
    {
        // no quarter data is built in: three months
        value *= 3;
        unit = UnitMonth;
    }
    std::string key = std::string("r.") + names[unit] + (width == 0 ? ".long" : ".short");
    auto parts = l.list(key);
    if (parts.empty())
        parts = l.list(std::string("r.") + names[unit] + ".long");
    auto find = [&](const std::string& k) -> std::string
    {
        for (const auto& p : parts)
            if (p.size() > k.size() && p.compare(0, k.size(), k) == 0 && p[k.size()] == '=')
                return std::string(p.substr(k.size() + 1));
        return "";
    };
    if (numericAuto && value == std::floor(value) && std::fabs(value) <= 2)
    {
        int iv = (int)value;
        std::string w = find(std::to_string(iv));
        if (!w.empty())
            return w;
    }
    bool past = std::signbit(value);
    double a = std::fabs(value);
    NumOpts o;
    o.maxFrac = 3;
    std::string num = formatNumber(l, a, o);
    int cat = pluralOf(l.tag, a, false);
    std::string pat = find(std::string(past ? "p." : "f.") + pluralName(cat));
    if (pat.empty())
        pat = find(std::string(past ? "p." : "f.") + "other");
    if (pat.empty())
        return num;
    return replaceAll(pat, "{0}", num);
}

// ------------------------------------------------------------------------------------------------------------------ lists

std::string formatList(const Loc& l, const std::vector<std::string>& items, int type)
{
    static const char* kinds[] = {"standard", "or", "unit", "standard-short"};
    if (items.empty())
        return "";
    if (items.size() == 1)
        return items[0];
    auto p = l.list(std::string("l.") + kinds[type >= 0 && type <= 3 ? type : 0]);
    if (p.size() != 4)
        p = l.list("l.standard");
    std::string start = p.size() == 4 ? std::string(p[0]) : "{0}, {1}";
    std::string middle = p.size() == 4 ? std::string(p[1]) : "{0}, {1}";
    std::string end = p.size() == 4 ? std::string(p[2]) : "{0} and {1}";
    std::string two = p.size() == 4 ? std::string(p[3]) : "{0} and {1}";
    auto apply = [](const std::string& pat, const std::string& a, const std::string& b)
    {
        // {0} and {1} once each; replace in one pass so an item that contains "{1}" stays as it is
        std::string r;
        for (size_t k = 0; k < pat.size(); k++)
        {
            if (pat.compare(k, 3, "{0}") == 0)
            {
                r += a;
                k += 2;
            }
            else if (pat.compare(k, 3, "{1}") == 0)
            {
                r += b;
                k += 2;
            }
            else
                r += pat[k];
        }
        return r;
    };
    // Spanish "y" before an i-sound is "e", "o" before an o-sound is "u"; Hebrew "ו" before a word not in Hebrew letters takes a
    // hyphen. CLDR leaves these to code (ICU and browsers do them too).
    auto adjust = [&](std::string pat, const std::string& next)
    {
        std::string n = lower(next);
        if (l.language == "es")
        {
            bool iSound = (n.rfind("i", 0) == 0 || n.rfind("hi", 0) == 0) &&
                          !(n.size() > 2 && n[0] == 'h' && std::string("aeiou").find(n[2]) != std::string::npos);
            bool oSound = n.rfind("o", 0) == 0 || n.rfind("ho", 0) == 0 || n.rfind("8", 0) == 0;
            if (iSound)
                pat = replaceAll(pat, " y {1}", " e {1}");
            if (oSound)
                pat = replaceAll(pat, " o {1}", " u {1}");
        }
        else if (l.language == "he")
        {
            std::u32string n32 = toU32(next);
            bool hebrew = !n32.empty() && n32[0] >= 0x5D0 && n32[0] <= 0x5EA;
            if (!hebrew)
                pat = replaceAll(pat, "\xD7\x95{1}", "\xD7\x95-{1}");
        }
        return pat;
    };
    if (items.size() == 2)
        return apply(adjust(two, items[1]), items[0], items[1]);
    std::string tail = apply(adjust(end, items.back()), items[items.size() - 2], items.back());
    for (size_t k = items.size() - 2; k-- > 1;)
        tail = apply(middle, items[k], tail);
    std::string r = apply(start, items[0], tail);
    return r;
}

} // namespace gmlc
