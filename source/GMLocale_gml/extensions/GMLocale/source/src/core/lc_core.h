// GMLocale core: CLDR data, plural rules, numbers, dates, relative time, lists, sorting and bidi. No GameMaker in here.
// The system formatters (ICU, Foundation) are in src/platform; this file declares both sides.
#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace gmlc
{

// ---------------------------------------------------------------------------------------------------------------- text
std::u16string toU16(std::string_view s);
std::string toU8(std::u16string_view s);
std::u32string toU32(std::string_view s);
std::string toU8(std::u32string_view s);
void appendU8(std::string& out, char32_t c);
std::vector<std::string> split(std::string_view s, char sep);
std::string replaceAll(std::string s, std::string_view from, std::string_view to);
std::string lower(std::string_view s);

// ---------------------------------------------------------------------------------------------------------------- data
// A locale tag in BCP 47 form: "en-US", "zh-Hant-TW", "sr-Latn". canonicalTag("EN_us") gives "en-US".
std::string canonicalTag(std::string_view tag);
struct TagParts
{
    std::string language, script, region, variant;
};
TagParts parseTag(std::string_view tag);
std::string joinTag(const TagParts& p);
std::string maximize(std::string_view tag); // likely subtags: "zh-TW" -> "zh-Hant-TW", "sr" -> "sr-Cyrl-RS"
std::string minimize(std::string_view tag); // the opposite: "zh-Hant-TW" -> "zh-TW", "en-Latn-US" -> "en"
std::string_view dataVersion();             // "49.1.0"
int dataLocaleCount();
std::string dataLocaleAt(int index);

// The data of one locale with its parents. get() walks up to the root.
class Loc
{
public:
    std::string tag;     // what was asked for, canonical
    std::string dataTag; // the locale whose data is used ("zh-Hant" for "zh-TW")
    std::string language, script, region; // region: asked for, else the likely one
    std::string_view get(std::string_view key) const;
    std::vector<std::string_view> list(std::string_view key) const; // a value split at \x1F
    std::string numbering;                // "latn", "arab", ...
    std::u32string digits;                // the ten digits of the numbering system
    bool rtl = false;
    std::vector<const std::unordered_map<std::string_view, std::string_view>*> chain;
    std::vector<std::string> chainTags; // dataTag, its parent, ..., "root"
};
const Loc& loc(std::string_view tag); // cached, never fails (unknown tags end at the root, which is English)
std::string_view global(std::string_view key);
std::string dataLocaleFor(std::string_view tag); // the locale of the data that loc() would use
bool hasData(std::string_view tag);             // an exact CLDR locale (or one with a close parent: "en-XX" no, "es-MX" yes)

// Region facts
std::string regionCurrency(std::string_view region); // "US" -> "USD"
int firstDayOfWeek(std::string_view region);         // 0 = Sunday ... 6 = Saturday
int minimalDaysInFirstWeek(std::string_view region);
std::string measurementSystem(std::string_view region); // "metric", "US", "UK"
bool uses24Hour(std::string_view region);
void currencyDigits(std::string_view code, int& digits, int& cashDigits, int& cashRounding);

// Best match of preferred languages (in order) against the languages a game supports. Returns the supported entry or "".
std::string negotiate(const std::vector<std::string>& preferred, const std::vector<std::string>& supported, std::string_view fallback);

// Name of a locale in its own language from CLDR ("español (México)"), or in English
std::string autonym(std::string_view tag);
std::string englishName(std::string_view tag);

// ---------------------------------------------------------------------------------------------------------------- plurals
enum PluralCategory
{
    PluralZero = 0,
    PluralOne,
    PluralTwo,
    PluralFew,
    PluralMany,
    PluralOther
};
const char* pluralName(int category);
int pluralCategoryOf(std::string_view name); // -1 if not a category
// The operands come from the number as written: "1.50" has two visible fraction digits, 1.5 one. e = compact exponent.
int plural(std::string_view tag, std::string_view number, bool ordinal, int exponent = 0);
int pluralOf(std::string_view tag, double number, bool ordinal);
std::vector<int> pluralCategories(std::string_view tag, bool ordinal);

// ---------------------------------------------------------------------------------------------------------------- numbers
enum NumStyle
{
    StyleDecimal = 0,
    StylePercent = 1,
    StyleCurrency = 2,
    StyleCompactShort = 3,
    StyleCompactLong = 4,
    StyleScientific = 5
};
enum CurrencyDisplay
{
    CurSymbol = 0,
    CurNarrow = 1,
    CurCode = 2,
    CurName = 3 // only system formatters; the CLDR data falls back to the code
};
enum SignDisplay
{
    SignAuto = 0,
    SignAlways = 1,
    SignNever = 2,
    SignExceptZero = 3
};
struct NumOpts
{
    int style = StyleDecimal;
    int minInt = 1;
    int minFrac = -1; // -1: the default of the style
    int maxFrac = -1;
    int maxSig = 0; // significant digits instead of fraction digits (0: off)
    bool grouping = true;
    std::string currency;  // ISO 4217, with StyleCurrency
    int curDisplay = CurSymbol;
    bool accounting = false; // (1.00) for negative money where the language does that
    int sign = SignAuto;
    bool latin = false; // digits 0-9 even where the language has its own
};
// Parses "min=0;max=2;group=0;cur=EUR;disp=narrow;acc=1;sign=always;latin=1;sig=3;int=2"
NumOpts parseNumOpts(int style, std::string_view text);
std::string formatNumber(const Loc& l, double value, const NumOpts& o);
bool parseNumber(const Loc& l, std::string_view text, double& out); // lenient: groups, own digits, %, currency signs
struct Symbols
{
    std::string decimal, group, percent, plus, minus, exponential, perMille, infinity, nan, approx, timeSep;
};
Symbols symbols(const Loc& l, bool latin = false);
std::string currencySymbol(const Loc& l, std::string_view code, int display);
std::string localDigits(const Loc& l, std::string_view ascii); // "123" -> "١٢٣" in ar-EG
// Shortest decimal digits of a double: "12345", exponent 2 means 123.45 (digits * 10^(exp - len))
void shortestDigits(double v, std::string& digits, int& pointPos);

// ---------------------------------------------------------------------------------------------------------------- dates
struct Civil
{
    int year = 1970, month = 1, day = 1, hour = 0, minute = 0, second = 0, millis = 0;
    int weekday = 4; // 0 = Sunday
};
Civil civilFromGm(double gmDate); // GameMaker date: days since 1899-12-30, the time of day in the fraction
double gmFromCivil(const Civil& c);
double unixMsFromCivil(const Civil& c); // the same fields read as UTC
enum DateStyle
{
    DateNone = -1,
    DateFull = 0,
    DateLong = 1,
    DateMedium = 2,
    DateShort = 3
};
std::string formatPattern(const Loc& l, const Civil& c, std::string_view pattern);
std::string datePattern(const Loc& l, int dateStyle, int timeStyle);
std::string skeletonPattern(const Loc& l, std::string_view skeleton); // "yMMMd" -> "d MMM y" in French
std::string formatDate(const Loc& l, const Civil& c, int dateStyle, int timeStyle);
std::string formatSkeleton(const Loc& l, const Civil& c, std::string_view skeleton);
std::string monthName(const Loc& l, int month, int width, bool standalone);  // width 0 wide, 1 abbreviated, 2 narrow
std::string weekdayName(const Loc& l, int day, int width, bool standalone); // day 0 = Sunday; width 3 short ("Mo")
enum RelUnit
{
    UnitYear = 0,
    UnitQuarter, // only system formatters
    UnitMonth,
    UnitWeek,
    UnitDay,
    UnitHour,
    UnitMinute,
    UnitSecond
};
int relUnitOf(std::string_view name); // "minute", "minutes" -> UnitMinute; -1 if unknown
std::string formatRelative(const Loc& l, double value, int unit, int width, bool numericAuto); // width 0 long, 1 short
void relativeUnitFor(double seconds, double& value, int& unit); // 200 s -> 3, UnitMinute
std::string formatList(const Loc& l, const std::vector<std::string>& items, int type); // 0 and, 1 or, 2 units, 3 and short

// ---------------------------------------------------------------------------------------------------------------- sorting
enum Strength
{
    StrengthPrimary = 0,   // a = A = á
    StrengthSecondary = 1, // a = A < á
    StrengthTertiary = 2   // a < A < á
};
int compareText(const Loc& l, std::string_view a, std::string_view b, int strength, bool numeric);
std::vector<int> sortOrder(const Loc& l, const std::vector<std::string>& items, int strength, bool numeric); // stable

// ---------------------------------------------------------------------------------------------------------------- bidi
struct BidiRun
{
    int start = 0;  // in code points of the logical text, from 0
    int length = 0; // in code points
    int level = 0;  // odd = right to left
    std::string text; // the run as written (logical order)
};
// Runs of one paragraph in display order (left to right on the screen). baseDir: 0 auto, 1 LTR, 2 RTL. Line breaks end paragraphs:
// runs of each line come one line after the other, with a run "\n" between.
std::vector<BidiRun> bidiRuns(std::string_view text, int baseDir, int& resolvedBase);
// The text in display order for a plain left-to-right text drawer (draw_text): runs reordered, right-to-left runs reversed with their
// brackets mirrored, and (shape) Arabic letters turned into their joined presentation forms.
std::string bidiVisual(std::string_view text, int baseDir, bool shape);
int bidiDirection(std::string_view text); // first strong letter: 0 none, 1 LTR, 2 RTL
std::string shapeArabic(std::string_view logical); // joined forms, still in logical order
const char* sheenBidiVersion();

} // namespace gmlc
