// GMLocale: the system side on macOS and iOS: Foundation's formatters (NSNumberFormatter, NSDateFormatter,
// NSRelativeDateTimeFormatter, NSListFormatter, localized compare). Foundation has no compact numbers ("1.2K") and no "or" lists:
// those come from the CLDR data here.
#if defined(__APPLE__)

#include "lc_sys.h"

#import <Foundation/Foundation.h>

namespace gmlc
{
namespace sys
{
namespace
{
NSString* ns(const std::string& s)
{
    NSString* r = [[NSString alloc] initWithBytes:s.data() length:s.size() encoding:NSUTF8StringEncoding];
    return r ? r : @"";
}
std::string str(NSString* s)
{
    const char* c = s ? [s UTF8String] : nullptr;
    return c ? std::string(c) : std::string();
}
NSLocale* localeOf(const std::string& tag, bool latin = false)
{
    NSString* idf = [NSLocale canonicalLocaleIdentifierFromString:ns(tag)];
    if (latin)
        idf = [idf stringByAppendingString:@"@numbers=latn"];
    return [NSLocale localeWithLocaleIdentifier:idf];
}
NSDate* dateOf(const Civil& c) { return [NSDate dateWithTimeIntervalSince1970:unixMsFromCivil(c) / 1000.0]; }
NSDateFormatter* formatter(const std::string& tag)
{
    NSDateFormatter* f = [[NSDateFormatter alloc] init];
    f.locale = localeOf(tag);
    f.timeZone = [NSTimeZone timeZoneForSecondsFromGMT:0];
    f.calendar = [[NSCalendar alloc] initWithCalendarIdentifier:NSCalendarIdentifierGregorian];
    return f;
}
// time zone fields out of a pattern ("h:mm:ss a zzzz" -> "h:mm:ss a"), as the CLDR side shows no zone
NSString* stripZone(NSString* p)
{
    std::u16string in, out;
    for (NSUInteger i = 0; i < p.length; i++)
        in += (char16_t)[p characterAtIndex:i];
    bool quoted = false;
    for (size_t i = 0; i < in.size(); i++)
    {
        char16_t c = in[i];
        if (c == u'\'')
        {
            quoted = !quoted;
            out += c;
            continue;
        }
        if (!quoted && (c == u'z' || c == u'Z' || c == u'v' || c == u'V' || c == u'O' || c == u'X' || c == u'x'))
        {
            while (i + 1 < in.size() && in[i + 1] == c)
                i++;
            if (out.size() >= 3 && out.compare(out.size() - 3, 3, u"'('") == 0)
                out.resize(out.size() - 3);
            while (!out.empty() && (out.back() == u' ' || out.back() == 0xA0 || out.back() == 0x202F || out.back() == u'('))
                out.pop_back();
            if (in.compare(i + 1, 3, u"')'") == 0)
                i += 3;
            else if (i + 1 < in.size() && in[i + 1] == u')')
                i++;
            continue;
        }
        out += c;
    }
    while (!out.empty() && out[0] == u' ')
        out.erase(0, 1);
    return [NSString stringWithCharacters:(const unichar*)out.data() length:out.size()];
}
NSDateFormatterStyle styleOf(int s)
{
    switch (s)
    {
    case DateFull: return NSDateFormatterFullStyle;
    case DateLong: return NSDateFormatterLongStyle;
    case DateMedium: return NSDateFormatterMediumStyle;
    case DateShort: return NSDateFormatterShortStyle;
    default: return NSDateFormatterNoStyle;
    }
}
} // namespace

std::string backendName()
{
    NSOperatingSystemVersion v = [[NSProcessInfo processInfo] operatingSystemVersion];
    return "Foundation (" + std::to_string((int)v.majorVersion) + "." + std::to_string((int)v.minorVersion) + ")";
}

bool has(const std::string& f)
{
    if (f == "number" || f == "currency" || f == "date" || f == "collation" || f == "display_name")
        return true;
    if (f == "relative" || f == "list")
    {
        if (@available(macOS 10.15, iOS 13.0, *))
            return true;
        return false;
    }
    return false; // compact
}

std::vector<std::string> preferredLanguages()
{
    std::vector<std::string> r;
    @autoreleasepool
    {
        for (NSString* s in [NSLocale preferredLanguages])
            r.push_back(canonicalTag(str(s)));
    }
    if (r.empty())
        r.push_back(deviceLocale());
    return r;
}

std::string deviceLocale()
{
    @autoreleasepool
    {
        NSLocale* l = [NSLocale autoupdatingCurrentLocale];
        std::string lang = str([l objectForKey:NSLocaleLanguageCode]);
        std::string script = str([l objectForKey:NSLocaleScriptCode]);
        std::string region = str([l objectForKey:NSLocaleCountryCode]);
        if (lang.empty())
            return "en-US";
        return canonicalTag(lang + (script.empty() ? "" : "-" + script) + (region.empty() ? "" : "-" + region));
    }
}

std::string deviceRegion()
{
    @autoreleasepool
    {
        return str([[NSLocale autoupdatingCurrentLocale] objectForKey:NSLocaleCountryCode]);
    }
}

bool formatNumber(const std::string& tag, double v, const NumOpts& o, std::string& out)
{
    if (o.style == StyleCompactShort || o.style == StyleCompactLong)
        return false;
    @autoreleasepool
    {
        NSNumberFormatter* f = [[NSNumberFormatter alloc] init];
        f.locale = localeOf(tag, o.latin);
        switch (o.style)
        {
        case StylePercent: f.numberStyle = NSNumberFormatterPercentStyle; break;
        case StyleScientific: f.numberStyle = NSNumberFormatterScientificStyle; break;
        case StyleCurrency:
            if (o.currency.size() != 3)
                return false;
            f.numberStyle = o.accounting ? NSNumberFormatterCurrencyAccountingStyle
                            : o.curDisplay == CurCode ? NSNumberFormatterCurrencyISOCodeStyle
                            : o.curDisplay == CurName ? NSNumberFormatterCurrencyPluralStyle
                                                      : NSNumberFormatterCurrencyStyle;
            f.currencyCode = ns(o.currency);
            if (o.curDisplay == CurNarrow)
                f.currencySymbol = ns(currencySymbol(loc(tag), o.currency, CurNarrow));
            break;
        default: f.numberStyle = NSNumberFormatterDecimalStyle; break;
        }
        f.roundingMode = NSNumberFormatterRoundHalfUp;
        if (o.maxSig > 0)
        {
            f.usesSignificantDigits = YES;
            f.minimumSignificantDigits = 1;
            f.maximumSignificantDigits = (NSUInteger)o.maxSig;
        }
        else
        {
            int defMin = (int)f.minimumFractionDigits, defMax = (int)f.maximumFractionDigits;
            if (o.style == StyleScientific)
            {
                defMin = 0;
                defMax = 3;
            }
            int mn = o.minFrac >= 0 ? o.minFrac : std::min(defMin, o.maxFrac >= 0 ? o.maxFrac : defMin);
            int mx = o.maxFrac >= 0 ? o.maxFrac : std::max(defMax, mn);
            if (mx < mn)
                mx = mn;
            f.minimumFractionDigits = (NSUInteger)mn;
            f.maximumFractionDigits = (NSUInteger)mx;
        }
        if (o.minInt != 1 && o.minInt >= 0)
            f.minimumIntegerDigits = (NSUInteger)o.minInt;
        f.usesGroupingSeparator = o.grouping;
        NSString* s = [f stringFromNumber:@(v)];
        if (!s)
            return false;
        bool zero = v == 0 || [[f numberFromString:s] doubleValue] == 0;
        if ((o.sign == SignAlways || (o.sign == SignExceptZero && !zero)) && !std::signbit(v))
            s = [f.plusSign stringByAppendingString:s];
        else if (o.sign == SignNever && std::signbit(v))
            s = [f stringFromNumber:@(-v)];
        out = str(s);
        return true;
    }
}

bool parseNumber(const std::string& tag, const std::string& text, double& out)
{
    @autoreleasepool
    {
        for (NSNumberFormatterStyle st : {NSNumberFormatterDecimalStyle, NSNumberFormatterPercentStyle})
        {
            NSNumberFormatter* f = [[NSNumberFormatter alloc] init];
            f.locale = localeOf(tag);
            f.numberStyle = st;
            f.lenient = YES;
            NSString* t = [ns(text) stringByTrimmingCharactersInSet:[NSCharacterSet whitespaceCharacterSet]];
            NSNumber* n = [f numberFromString:t];
            if (n)
            {
                out = n.doubleValue;
                return true;
            }
        }
    }
    return false;
}

bool formatDate(const std::string& tag, const Civil& c, int ds, int ts, std::string& out)
{
    @autoreleasepool
    {
        NSDateFormatter* f = formatter(tag);
        f.dateStyle = styleOf(ds);
        f.timeStyle = styleOf(ts);
        f.dateFormat = stripZone(f.dateFormat);
        out = str([f stringFromDate:dateOf(c)]);
        return !out.empty();
    }
}

bool formatSkeleton(const std::string& tag, const Civil& c, const std::string& skeleton, std::string& out)
{
    @autoreleasepool
    {
        NSDateFormatter* f = formatter(tag);
        NSString* p = [NSDateFormatter dateFormatFromTemplate:ns(skeleton) options:0 locale:f.locale];
        if (!p)
            return false;
        f.dateFormat = stripZone(p);
        out = str([f stringFromDate:dateOf(c)]);
        return !out.empty();
    }
}

bool formatRelative(const std::string& tag, double value, int unit, int width, bool words, std::string& out)
{
    if (@available(macOS 10.15, iOS 13.0, *))
    {
        @autoreleasepool
        {
            if (value != std::floor(value) || unit == UnitQuarter)
                return false; // whole numbers only through date components
            NSRelativeDateTimeFormatter* f = [[NSRelativeDateTimeFormatter alloc] init];
            f.locale = localeOf(tag);
            f.unitsStyle = width == 0 ? NSRelativeDateTimeFormatterUnitsStyleFull : NSRelativeDateTimeFormatterUnitsStyleShort;
            f.dateTimeStyle = words ? NSRelativeDateTimeFormatterStyleNamed : NSRelativeDateTimeFormatterStyleNumeric;
            NSDateComponents* d = [[NSDateComponents alloc] init];
            NSInteger n = (NSInteger)value;
            switch (unit)
            {
            case UnitYear: d.year = n; break;
            case UnitMonth: d.month = n; break;
            case UnitWeek: d.weekOfMonth = n; break;
            case UnitDay: d.day = n; break;
            case UnitHour: d.hour = n; break;
            case UnitMinute: d.minute = n; break;
            case UnitSecond: d.second = n; break;
            default: return false;
            }
            // -0 means "0 ... ago" in the CLDR side; Foundation has no negative zero: leave it to CLDR
            if (value == 0 && std::signbit(value) && !words)
                return false;
            out = str([f localizedStringFromDateComponents:d]);
            return !out.empty();
        }
    }
    return false;
}

bool formatList(const std::string& tag, const std::vector<std::string>& items, int type, std::string& out)
{
    if (type != 0)
        return false;
    if (@available(macOS 10.15, iOS 13.0, *))
    {
        @autoreleasepool
        {
            NSListFormatter* f = [[NSListFormatter alloc] init];
            f.locale = localeOf(tag);
            NSMutableArray* a = [NSMutableArray array];
            for (const auto& s : items)
                [a addObject:ns(s)];
            out = str([f stringFromItems:a]);
            return true;
        }
    }
    return false;
}

bool compare(const std::string& tag, const std::string& a, const std::string& b, int strength, bool numeric, int& out)
{
    @autoreleasepool
    {
        NSStringCompareOptions opt = 0;
        if (strength <= StrengthSecondary)
            opt |= NSCaseInsensitiveSearch;
        if (strength <= StrengthPrimary)
            opt |= NSDiacriticInsensitiveSearch;
        if (numeric)
            opt |= NSNumericSearch;
        NSString* x = ns(a);
        NSComparisonResult r = [x compare:ns(b) options:opt range:NSMakeRange(0, x.length) locale:localeOf(tag)];
        out = r == NSOrderedAscending ? -1 : r == NSOrderedDescending ? 1 : 0;
        return true;
    }
}

bool displayName(const std::string& tag, const std::string& inTag, std::string& out)
{
    @autoreleasepool
    {
        NSString* s = [localeOf(inTag) localizedStringForLocaleIdentifier:[NSLocale canonicalLocaleIdentifierFromString:ns(tag)]];
        out = str(s);
        return !out.empty();
    }
}

} // namespace sys
} // namespace gmlc

#endif
