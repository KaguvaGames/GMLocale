# GMLocale

The player's languages and region, plural rules for every language, numbers, percents, money and compact numbers ("1.2K" in
each language), dates, times and "3 minutes ago", lists, sorting that follows the language, and mixed left-to-right /
right-to-left text that `draw_text` can show, for GameMaker on **Windows, macOS, Linux, Android, iOS and HTML5**.

![The demo: one page of numbers, money, dates and sorting for each language](docs/pictures/languages.png)

```gml
var _lang = locale_negotiate(["en", "es", "pt-BR", "ar"]);       // the best of the game's languages for this player
locale_format_number(1234567.891);                                // "1,234,567.891" / "1.234.567,891" / "١٬٢٣٤٬٥٦٧٫٨٩١"
locale_format_currency(4.99, "USD");                              // "$4.99" / "4,99 $US" / "US$4.99"
locale_format_compact(1500000);                                   // "1.5M" / "1,5 Mio." / "150万"
locale_format_date(date_current_datetime(), LocaleDateStyle.Full);// "Friday, December 25, 2026"
locale_format_time_ago(save_time);                                // "3 minutes ago" / "hace 3 minutos" / "قبل ٣ دقائق"
locale_plural_format(n, { one: "# coin", other: "# coins" });     // "1 coin", "1,234 coins"
locale_sort(names);                                               // "Ängel" after "Zoe" in Swedish, before it in German
locale_draw_text_bidi(x, y, "Score: 1500 نقطة");                  // Arabic joined and in the right order
```

The demo (`source/GMLocale_gml`) lets you pick one of 22 languages and see its numbers, money, dates, plurals and sorting, with
the system's formatters or the built-in CLDR data, plus a page of mixed Arabic / Hebrew / English text as stored and as
drawn. It tests itself unattended (see [Testing](#testing)).

## When to use it

**A good choice for:**

- Games in several languages: numbers, money, dates, plurals and sorted names written the way each language does it.
- Score lists and pictures that must show the same text on every device, with its built-in language data.

**Better with something else:**

- A game in one language: a few lines of GML do it faster (0.011 against 0.015 ms for a number on our Windows PC).
- Sorting long lists when the language's order doesn't matter: GameMaker's array_sort took 0.13 ms for 500 names, this one 2.8 ms.
- Drawing Hindi, Thai and other scripts whose letters change shape together: use GMHarfBuzz.

## Two sources, and what can differ by platform

| | Windows | macOS / iOS | Linux | Android | HTML5 |
|---|---|---|---|---|---|
| System formatters (`LocaleSource.System`, the default) | Windows' ICU (`icu.dll`, Windows 10 1903+) | Foundation | the system's ICU (`libicuuc.so.NN`) | Android's ICU (`libicu.so`, Android 12+) | the browser's `Intl` |
| Without them | CLDR data | CLDR data for compact numbers (Foundation has none) | CLDR data when no ICU is installed | CLDR data before Android 12 | CLDR data for number parsing (`Intl` has no parser) |
| Built-in data (`LocaleSource.Cldr`) | CLDR 49.1, 420 locales, the same C++ on every platform | | | | |

ICU and Foundation are found when the game runs (ICU is loaded with `LoadLibrary`/`dlopen`), so nothing extra ships and
nothing fails when they are missing: each function falls back to the CLDR data. `locale_feature_source("date")` says which
side answers.

**Always the same everywhere:** plural rules (always the built-in CLDR rules), mixed-direction text (always SheenBidi),
everything in `LocaleSource.Cldr` mode (the self-test checks an md5 of about a thousand results in 40 locales: identical on all six
platforms), and rounding (half away from zero on every side).

**Can differ in `LocaleSource.System` mode, and why.** The system's text is what the player sees in other apps, but it
comes from that system's own copy of the CLDR data and its own rules for using it:

- *Data age.* Windows 10 ships ICU 64 (CLDR 35), Ubuntu 24.04 ICU 74 (CLDR 44), macOS/iOS 27 and current browsers recent
  data; GMLocale has CLDR 49.1. Between versions, words and spacing change: Indian English "pm" vs "PM", Italian grouping
  of 4-digit numbers, Hebrew brackets, commas in date-time joins. Measured on the test machines: Ubuntu's ICU 74 agreed
  with the built-in data in 947 of 986 results, macOS Foundation in 741 of 850.
- *Apple's own choices.* Foundation joins dates and times with "at" ("December 25, 2026 at 2:05 PM"), uses its own day
  periods in some languages ("p.m.", "μ.μ."), puts invisible isolation marks (U+2068/U+2069) around list items, and has no
  compact numbers (GMLocale then uses CLDR for those).
- *Device settings.* On Windows and macOS the player can change separators and formats in the system settings; ICU and
  Foundation follow the locale tag, not those overrides, so neither side reads them.
- *Language coverage.* An old system may not know a newer locale and falls back to its parent or to English.

Use `LocaleSource.Cldr` when the text must match across players (leaderboards, screenshots, tests); keep the default to
match the player's device.

## Fonts

`draw_text` needs a font with the letters. For Arabic it needs the **presentation forms** (U+FB50–U+FEFC), because
`locale_bidi_visual` / `locale_draw_text_bidi` turn Arabic into those joined forms; Noto Sans Arabic and Arial have them.
GMLocale orders and joins text; it does not shape scripts that need a full shaper (Devanagari conjuncts, Thai stacking
marks, Myanmar...): use GMHarfBuzz for those. Font resources (not `font_add`) are needed in HTML5. The demo's font is baked
by `tools/make_fonts.py` from Noto subsets.

## What already existed, and what this adds

Checked before building (December 2026):

- **GameMaker itself:** `os_get_language()` and `os_get_region()` (two-letter codes), nothing else.
- **GMHarfBuzz** (ours) uses SheenBidi inside its own text layouts; it has no runs or visual-order API for `draw_text`.
  **GMTextInput** (ours) is text entry with RTL support, not formatting. **GMTranslate** is machine translation.
- **Community string-table libraries** — GM-I18n, Polyglot, Lexicon, SLang, cmnLoc — load translations, and some pick a
  plural form (with rules you write yourself or a few built in). None formats numbers, money, dates or relative times per
  locale, sorts by language or orders mixed-direction text.
- **Arabic for GameMaker:** a free Marketplace port of an old Arabic-joining script, and a paid "Arabic support real time"
  asset. Both join Arabic letters; neither handles mixed Arabic/English order by the Unicode algorithm or Hebrew.

So everything here was built; it works next to a string-table library (use `locale_negotiate` to pick its language and
`locale_plural_format` for its plural strings).

## Testing

| Platform | Self-test (271 checks) | CLDR checksum | System side |
|---|---|---|---|
| Windows 10 x64 (GameMaker runtime 2024.14.4) | PASS | `44649a8c…` | Windows ICU 64.2 |
| macOS 27.2 arm64 (Mac mini) | PASS | `44649a8c…` | Foundation |
| Linux x64 (Ubuntu 24.04, library built for 22.04+) | PASS | `44649a8c…` | ICU 74.2 |
| HTML5 (headless Edge) | PASS | `44649a8c…` | Browser Intl |
| Android 15 emulator arm64 | PASS | `44649a8c…` | Android ICU 75.1 |
| iOS 27.2 simulator (iPhone 17) | PASS | `44649a8c…` | Foundation |
| Pixel 9 (real phone) | PASS | `44649a8c…` | Android ICU 78.3: sorting and language names; numbers, dates, lists and relative time from CLDR (see below) |
| iPhone 13 (real phone) | PASS | `44649a8c…` | Foundation |

Both phones also pressed all 39 buttons and asked for no permissions. On the Pixel 9 the system's ICU is found, but its
number, date, list and relative-time functions are not, so those come from the built-in CLDR data there (the Android 15
emulator's ICU 75.1 has them all). The results are still right; they just don't come from the phone's own formatter.

The C++ alone: `bash tests/run.sh` (127 fixed checks, checksum `352de39728e2abf1` on Linux x64
and macOS arm64, also under the address and undefined-behaviour sanitizers with `SAN=1`); `bash tests/run.sh compare` prints
the system's results next to the CLDR ones.

The demo tests itself with `GMLOCALE_AUTOTEST=1`, `-autotest` or `?autotest=1` (phones: the build scripts turn on the
`DEMO_AUTOTEST` macro): every function, fixed CLDR results in many languages, wrong input, an md5 over 40 locales, loose
checks of the system formatters (numbers read back, no time zone in dates, sorting agrees on plain words), a speed line,
pictures of every page and every button pressed once. It writes `gmlocale_autotest_log.txt` ending in `RESULT=PASS`.

## Speed

Measured by the self-test on the Windows PC (GameMaker 2024.14 VM runner, x64): microseconds per call, average of 300 calls,
or milliseconds per sort. "Plain GML" is the same job written in GML where GML can do it at all: grouping digits the
English way only, the Russian plural rule only, and `array_sort`, which sorts by character code (Ä after z) instead of by
language. Lower is faster.

| Case | GMLocale | Plain GML |
|---|---|---|
| 1234567.25 → "1,234,567.25" (en-US) | 14.5 µs | 10.9 µs |
| Plural form of a number (Russian) | 2.9 µs | 1.0 µs |
| Sorting 500 names (German order) | 2.8 ms | 0.13 ms (character order) |
| Mixed Arabic/English line → draw order, letters joined | 8.2 µs | no GML version |

GMLocale costs a little more than hand-written GML for one language, and gives every language. The same self-test on
the other machines (number / plural / sort / bidi): Mac mini 5.4 µs / 0.9 µs / 0.9 ms / 3.3 µs; Ubuntu VM 42.8 µs /
9.7 µs / 5.9 ms / 32.9 µs; HTML5 in Edge 60.3 µs / 26.8 µs / 5.1 ms / 39.0 µs; iOS simulator 9.8 µs / 4.6 µs / 1.0 ms / 16.5 µs; Android emulator
73.9 µs / 62.1 µs / 1.2 ms / 72.9 µs; Pixel 9 48.4 µs / 42.5 µs / 1.4 ms / 45.0 µs; iPhone 13 10.6 µs / 5.4 µs / 0.9 ms /
8.1 µs (on Android every extension call crosses Java, about 60 µs each, so prefer the
functions that take a whole list, such as `locale_sort`). Asking the system's formatter instead of
the built-in data costs about 25 µs per number on Windows and macOS (ICU, Foundation).

## Building

See [docs/HANDOFF.md](docs/HANDOFF.md). The C++ is in `source/GMLocale_gml/extensions/GMLocale/source/src`; the glue is
generated by extgen from `spec.gmidl`; the CLDR data is made by `tools/gen_cldr.py` from the cldr-json 49.1 packages.

## Support

GMLocale is free, also in games that you sell (see the licence). If it helps your game, you can support Kaguva Games
on Ko-fi: https://ko-fi.com/kaguva. Tips pay for new extensions and test devices. They are never required.

## Licence

GMLocale by Kaguva Games: free to use in any game, with credit (see [LICENSE](LICENSE)). It contains SheenBidi (Apache
License 2.0) and Unicode CLDR / UCD data (Unicode License v3): [LICENSE-THIRD-PARTY.txt](LICENSE-THIRD-PARTY.txt).
