# GMLocale API

Every function that takes a `tag` uses the current locale when the tag is `""` (see `locale_set_current`; at first it is the
device's). Tags are BCP 47: `"en-US"`, `"pt-BR"`, `"zh-Hant-TW"`, `"sr-Latn"`; `"en_US"` and POSIX names such as
`"de_DE.UTF-8"` are read too. Nothing throws: a function that can't do its work returns `""` (or NaN, or -1) and
`locale_last_error()` says why.

Most games only need the functions of the script **GMLocale_Tools** (optional arguments, structs and arrays). The extension's
own functions are listed after them; the ones whose names start with `__` are what the tools call.

## Sources

| Constant | Meaning |
|---|---|
| `LocaleSource.System` (default) | The platform's formatters where it has them (ICU on Windows, Linux and Android 12+, Foundation on macOS and iOS, Intl in browsers), the built-in CLDR data where it doesn't. Text matches what the player's device shows elsewhere, and can differ by OS and version. |
| `LocaleSource.Cldr` | Only the built-in CLDR 49.1 data: the same text on every platform and OS version. |

Plurals always come from the CLDR data, and mixed-direction text from SheenBidi, whatever the source.

| Function | |
|---|---|
| `locale_set_source(source)` | `LocaleSource.System` or `LocaleSource.Cldr`. Returns `LocaleError.Ok` or `InvalidArgument`. |
| `locale_get_source()` | |
| `locale_get_backend()` | `"Windows ICU 64.2"`, `"ICU 74.2"`, `"Android ICU 75.1"`, `"Foundation (27.2)"`, `"Browser Intl"`, `"none"`; `"CLDR 49.1.0"` in CLDR mode. |
| `locale_feature_source(kind)` | Which side does `kind` right now: `"system"` or `"cldr"`. Kinds: `number`, `currency`, `compact`, `date`, `relative`, `list`, `collation`, `display_name`; `plural` is always `"cldr"`, `bidi` always `"sheenbidi"`. |
| `locale_cldr_version()` | `"49.1.0"` |
| `locale_get_version()` | `"GMLocale 1.0.0"` |
| `locale_is_ready()` | Always true, except in a browser for a moment after the start while the WebAssembly part loads. |
| `locale_last_error_code()`, `locale_last_error()` | `LocaleError.Ok` (0), `InvalidArgument` (-1), `NotReady` (-2), `Failed` (-3), and the reason in words. |

## The device and the current locale

| Function | Example |
|---|---|
| `locale_get_preferred_languages()` | `["es-MX", "en-US"]`: the player's languages, best first (Windows display languages, Android/iOS language list, `navigator.languages`). |
| `locale_get_device_locale()` | `"en-GB"`: the locale of the device's formats (Windows regional format, Android/iOS region, the browser's language). It can differ from the first preferred language. |
| `locale_get_device_region()` | `"GB"` |
| `locale_set_current(tag)` / `locale_get_current()` | The locale for `""`. `locale_set_current("")` goes back to the device's. |
| `locale_negotiate(supported, [preferred], [fallback])` | The best of the game's languages for the player: `locale_negotiate(["en", "es", "pt-BR"])` on a phone set to Mexican Spanish gives `"es"`; `locale_negotiate(["en", "es", "es-419"], ["es-AR"])` gives `"es-419"`. `preferred` defaults to `locale_get_preferred_languages()`, `fallback` to the first supported. |
| `locale_get_available()` | The 420 locales of the built-in data. |
| `locale_canonicalize(tag)` | `"EN_us"` → `"en-US"`, `"iw"` → `"he"`, `"de_DE.UTF-8@euro"` → `"de-DE"` |
| `locale_maximize(tag)` / `locale_minimize(tag)` | `"zh-TW"` ↔ `"zh-Hant-TW"`, `"sr"` → `"sr-Cyrl-RS"` |
| `locale_get_display_name(tag, in_tag)` | `("de-CH", "fr")` → `"allemand (Suisse)"`; `("es-MX", "es-MX")` → `"español (México)"`. With the CLDR source it knows a language's own name and its English name. |
| `locale_is_right_to_left(tag)` | true for Arabic, Hebrew, Persian, Urdu... |
| `locale_get_first_day_of_week(tag)` | 0 = Sunday ... 6 = Saturday (as `date_get_weekday`): US 0, Germany 1 |
| `locale_uses_24_hour(tag)` | US false, France true |
| `locale_get_measurement_system(tag)` | `"metric"`, `"US"` or `"UK"` |
| `locale_get_currency(tag)` | The region's currency: `"JPY"` for `"ja-JP"`, `"EUR"` for `"fr"` (France) |

## Plurals (always CLDR)

| Function | Example |
|---|---|
| `locale_plural(number, tag)` | `"zero"`, `"one"`, `"two"`, `"few"`, `"many"` or `"other"`: `(1, "en")` → `"one"`, `(3, "ru")` → `"few"`, `(5, "ru")` → `"many"`, `(1.5, "fr")` → `"one"`, `(11, "ar")` → `"many"` |
| `locale_plural_text(text, tag)` | The same for a number as written, because `"1.0"` and `"1"` differ: `("1.0", "en")` → `"other"` |
| `locale_plural_ordinal(number, tag)` | 1 → `"one"` (1st), 22 → `"two"` (22nd), 23 → `"few"` (23rd), 13 → `"other"` (13th) in English |
| `locale_plural_categories([tag], [ordinal])` | `["one", "other"]` (English), `["one", "few", "many", "other"]` (Russian), `["zero", "one", "two", "few", "many", "other"]` (Arabic) |
| `locale_plural_format(number, forms, [tag], [options])` | The form for the number, `#` replaced by the number written in the language: `locale_plural_format(5, { one: "# яблоко", few: "# яблока", many: "# яблок", other: "# яблока" }, "ru")` → `"5 яблок"`. Exact numbers as `"=0"`: `{ "=0": "no apples", one: "# apple", other: "# apples" }`. |

`other` is a GML keyword. GameMaker's HTML5 compiler (2024.14) gives a struct field written as `other:` an internal name
that no lookup by name finds and that `struct_foreach` skips; `locale_plural_format` reads it as `forms.other`, which works.
If you read such a struct yourself, write the key in quotes: `{ "other": "..." }`.

## Numbers

Options structs (every field optional; the names avoid GML functions such as `min`, `max` and `sign`, which HTML5 builds
can't read by name):

```gml
{ min_fraction: 0, max_fraction: 2, min_integer: 1, significant: 3, grouping: false,
  sign_display: "always" | "never" | "except_zero", latin_digits: true,
  currency_display: "symbol" | "narrow" | "code" | "name", accounting: true }
```

Rounding is half away from zero everywhere (1.005 with `max_fraction: 2` is 1.01, -2.5 with 0 is -3).

| Function | Example |
|---|---|
| `locale_format_number(value, [options], [tag])` | `1234567.891` → `"1,234,567.891"` (en), `"1.234.567,891"` (de), `"1 234 567,891"` (fr, narrow spaces), `"12,34,567.891"` (hi), `"١٬٢٣٤٬٥٦٧٫٨٩١"` (ar-EG; `latin_digits: true` gives `"1,234,567.891"`) |
| `locale_format_percent(value, [options], [tag])` | `0.256` → `"26%"` (en), `"26 %"` (de) |
| `locale_format_currency(value, [currency], [options], [tag])` | `(1234.5, "EUR")` → `"€1,234.50"` (en), `"1.234,50 €"` (de); `(-5, "USD", { accounting: true })` → `"($5.00)"`; `currency ""` = the region's own. Digits follow the currency (JPY none, USD two). |
| `locale_format_compact(value, [long], [options], [tag])` | `1234` → `"1.2K"`, `1500000` → `"1.5M"`; long: `"1.2 thousand"`; ja `12345` → `"1.2万"`, de `1234567` → `"1,2 Mio."` |
| `locale_format_scientific(value, [options], [tag])` | `12345` → `"1.235E4"` |
| `locale_parse_number(text, [tag])` | `"1.234,5"` → 1234.5 (de), `"٣٫٥"` → 3.5 (ar), `"25 %"` → 0.25, `"-$1,234.50"` → -1234.5, `"(5.00)"` → -5. NaN when there is no number. Groups, the locale's own digits, signs, % and currency signs are understood. |
| `locale_get_symbols([tag])` | `{ decimal, group, percent, plus, minus, exponential, per_mille, infinity_sign, nan_sign, time_separator, digits, numbering_system }` |
| `locale_get_currency_symbol(code, display, tag)` | display 0 symbol (`"$"`, `"US$"` in Canada), 1 narrow, 2 code |

## Dates and times

A date is a GameMaker date (`date_current_datetime()`, `date_create_datetime()`); its fields are shown as they are, with no
time-zone conversion, and always in the Gregorian calendar. Time-zone names are left out of every pattern.

| Function | Example (2026-12-25 14:05:09) |
|---|---|
| `locale_format_date(date, [style], [tag])` | `LocaleDateStyle.Full` `"Friday, December 25, 2026"`, `Long` `"December 25, 2026"`, `Medium` (default) `"Dec 25, 2026"`, `Short` `"12/25/26"`; `"25.12.2026"` (de Medium); `"2026年12月25日金曜日"` (ja Full) |
| `locale_format_time(date, [style], [tag])` | `Short` (default) `"2:05 PM"` (en-US), `"14:05"` (de) |
| `locale_format_datetime(date, [date_style], [time_style], [tag])` | `"Dec 25, 2026, 2:05 PM"` |
| `locale_format_skeleton(date, skeleton, [tag])` | By the fields wanted, in the locale's order: `"yMMMd"` → `"Dec 25, 2026"` / `"25 déc. 2026"`; `"MMMMd"`, `"EEEE"`, `"jm"` (j = the locale's 12 or 24 hours), `"Hms"`, `"yM"`. Letters as in CLDR/ICU skeletons. |
| `locale_get_date_pattern(date_style, time_style, tag)` | The CLDR pattern: `"MMM d, y"` |
| `locale_get_month_name(month, width, tag)` | month 1-12; width 0 wide `"January"`, 1 abbreviated `"Jan"`, 2 narrow `"J"` (the stand-alone form, for a calendar title) |
| `locale_get_weekday_name(day, width, tag)` | day 0 = Sunday ... 6; width 0 wide, 1 abbreviated, 2 narrow, 3 short (`"Su"`) |
| `locale_format_relative(value, unit, [short], [words], [tag])` | `(-3, "minute")` → `"3 minutes ago"`, `(2, "week")` → `"in 2 weeks"`, `(-1, "day")` → `"yesterday"` (words, the default), `(-2, "hour", true, false)` → `"2 hr. ago"`. Units: `year`, `quarter`, `month`, `week`, `day`, `hour`, `minute`, `second`. |
| `locale_format_time_ago(date, [now], [short], [tag])` | The unit that fits: under a minute seconds, then minutes, hours, days (under 7), weeks (under 30 days), months, years: `"3 minutes ago"`, `"yesterday"`, `"in 2 weeks"`, `"now"` |

## Lists

| Function | Example |
|---|---|
| `locale_format_list(items, [type], [tag])` | type 0 and: `"a, b, and c"` (en), `"a, b und c"` (de), `"agua e hilo"` (es, y→e before an i sound); 1 or: `"a, b, or c"`, `"uno u otro"` (es); 2 units: `"3 ft, 7 in"`; 3 short and: `"a, b, & c"` |

## Sorting

| Function | Example |
|---|---|
| `locale_compare(a, b, [strength], [numeric], [tag])` | -1, 0 or 1 in the language's order. `"ä"` comes after `"z"` in Swedish, before it in German; `"ñ"` after `"n"` in Spanish; `"ch"` after `"h"` in Czech; Cyrillic before Latin in Russian. `LocaleStrength.Primary` (letters only: a = A = á), `Secondary` (and accents), `Tertiary` (and case; the default). `numeric`: `"item 2"` before `"item 10"`. |
| `locale_sort(items, [strength], [numeric], [tag])` | A new sorted array (the array given is not changed; equal texts keep their order). |

## Mixed left-to-right and right-to-left text

GameMaker's `draw_text` draws characters left to right in the order they are stored, and it does not join Arabic letters.
These functions give it text in display order, with Arabic in its joined forms (the font needs the Arabic presentation forms
U+FB50–U+FEFC, as Noto Sans Arabic and Arial have).

| Function | |
|---|---|
| `locale_bidi_visual(text, base, shape)` | The text in draw order: runs ordered, right-to-left runs reversed with brackets mirrored, bidi control characters removed; `shape` joins Arabic letters. Each line is ordered on its own. `base`: `LocaleDirection.Auto` (from the first strong letter), `LeftToRight`, `RightToLeft`. |
| `locale_bidi_cached(text, [base])` | The same with shaping, kept for later frames (up to 512 texts): use it in Draw events. |
| `locale_draw_text_bidi(x, y, text, [base], [right_align_rtl])` | `draw_text` for any text. With `right_align_rtl` a right-to-left text is drawn ending at x. |
| `locale_bidi_wrap(text, width, [base])` | Lines no wider than `width` in the current font, broken between words in reading order, each ready for `draw_text`. |
| `locale_bidi_runs(text, [base])` | `{ base, runs: [{ text, start, length, level }] }` in display order; level odd = right to left; start/length count characters from 0. |
| `locale_bidi_direction(text)` | `LocaleDirection` of the first strong letter; `Auto` when there is none (`"123 !"`). |
| `locale_shape_arabic(text)` | Arabic letters in their joined forms, still in reading order (for a drawer that orders text itself but doesn't join letters). |

## The extension's own functions

`GMLocale_API` has the functions the tools call. Lists go in and out as text: items joined with the character 0x1F
(`chr(31)`), results joined with `","`, structs as JSON.

`__locale_preferred_languages()`, `__locale_available()`, `__locale_negotiate(supported, preferred, fallback)`,
`__locale_plural_categories(tag, ordinal)`, `__locale_format_number(value, style, options, tag)` (style:
`LocaleNumberStyle.Decimal / Percent / Currency / CompactShort / CompactLong / Scientific`; options:
`"min=0;max=2;int=1;sig=3;group=0;cur=EUR;disp=narrow|code|name;acc=1;sign=always|never|exceptzero;latin=1"`),
`__locale_parse_number(text, tag)`, `__locale_symbols(tag)`, `__locale_format_date(date, date_style, time_style, tag)`,
`__locale_format_skeleton(date, skeleton, tag)`, `__locale_format_relative(value, unit, flags, tag)` (flags 1 short, 2
words), `__locale_format_list(items, type, tag)`, `__locale_compare(a, b, options, tag)` (options strength + 4 numeric),
`__locale_sort(items, options, tag)` (returns the order as indices), `__locale_bidi_runs(text, base)`.
