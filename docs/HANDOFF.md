# Notes for developers

## Where things are

E = `source/GMLocale_gml/extensions/GMLocale`, S = `E/source`.

| | |
|---|---|
| `S/spec.gmidl` | the functions. extgen makes `S/code_gen`, the script `GMLocale_API` and most of `E/*.yy` from it |
| `S/src/core` | everything that needs no system: tags, likely subtags and negotiation (`lc_data.cpp`), CLDR plural rules (`lc_plural.cpp`), numbers (`lc_number.cpp`), dates, relative time and lists (`lc_date.cpp`), collation, Arabic shaping and bidi (`lc_text.cpp`). No GameMaker in it |
| `S/src/core/lc_data.inc` | CLDR 49.1 as one text blob (764 KB; each locale stored as its differences from its parent). Made by `tools/gen_cldr.py` |
| `S/src/core/lc_unicode.inc` | letter decompositions for sorting, Arabic joining forms. Made by `tools/gen_unicode.py` |
| `S/src/platform` | the system side: `lc_sys_icu.cpp` (Windows, Linux, Android: ICU loaded at run time), `lc_sys_apple.mm` (Foundation), `lc_sys_web.cpp` (asks `tools/web/bridge.js`, which asks `Intl`), `lc_sys_none.cpp` |
| `S/src/native/GMLocale_native.cpp` | the functions of the spec: source choice (system or CLDR per call), the current locale, errors |
| `S/third_party/sheenbidi` | SheenBidi 3.1.0, unchanged; `gmlc_sheenbidi.c` builds it as one file with every function `static` and offers `gmlc_sb_*` |
| `tools/web` | the C++ as WebAssembly: `build_wasm.sh` (emsdk on the Mac), `bridge.js` (incl. the Intl side), `make_web.py` -> `E/GMLocale.js` |
| `scripts/GMLocale_Tools` | the functions with optional arguments, option structs and arrays |
| `scripts/scr_lc_*`, `objects/obj_lc_app` | demo and self-test. `tools/gen_demo_yy.py` makes their .yy files, `tools/make_fonts.py` the font |
| `tests/core_test.cpp` | the C++ alone: fixed checks with one checksum, and `compare` (system next to CLDR) |

## How it works

- **One choice per call.** `useSystem(feature)` is true when the source is `System` and the backend has the feature. Then
  the system is asked; if it fails (an option it doesn't know, an old OS), the CLDR side answers. Plurals and bidi never
  ask the system.
- **ICU without linking it.** `lc_sys_icu.cpp` opens `icu.dll` (or `icuuc.dll` + `icuin.dll`) on Windows, `libicu.so` on
  Android (public NDK API since Android 12), and `libicuuc.so.NN`/`libicui18n.so.NN` on Linux, whose functions carry the
  version as a suffix (`u_getVersion_74`); the suffix is found by trying versions. Numbers use number skeletons
  (`unumf_*`, with `rounding-mode-half-up`), dates `udat_*` with the pattern's zone fields removed and
  `@calendar=gregorian`, relative time `ureldatefmt_*`, lists `ulistfmt_*`, sorting a cached `ucol` per locale/strength.
- **Device languages.** Windows `GetUserPreferredUILanguages` / `GetUserDefaultLocaleName`; Apple `NSLocale
  preferredLanguages` / `currentLocale`; Android through JNI (`LocaleList.getDefault()`, the JavaVM found with
  `JNI_GetCreatedJavaVMs` from libnativehelper), `persist.sys.locale` as a fallback; Linux `LANGUAGE`, `LC_ALL`,
  `LC_MESSAGES`, `LANG`; browsers `navigator.languages`.
- **Dates** are GameMaker dates read as wall-clock fields (days since 1899-12-30); the system formatters get them as UTC
  milliseconds and format in UTC, so no zone shifts anything.
- **CLDR numbers** follow the locale's patterns (grouping sizes, minimum grouping digits, accounting, currency digits and
  spacing, compact patterns by plural form). Rounding is half away from zero on the decimal digits of the shortest
  round-trip form of the double, so 1.005 rounds to 1.01 as a person expects.
- **Sorting** (CLDR side) is GMLocale's own: base letters from decompositions, three levels, digits by value with the
  numeric option, per-language tailorings (Swedish å ä ö after z, Spanish ñ, Czech ch, Turkish ı, Danish æ ø å...), the
  locale's own script first. `locale_sort` makes each text's key once (`sortOrder`), not per comparison: 500 names
  went from 40 ms to 2.8 ms on the PC. On the test machines it agreed with ICU on all 4,840 pairs of the comparison test.
- **Bidi**: SheenBidi gives the runs and levels per line; `bidiVisual` reverses odd-level runs by grapheme, mirrors
  brackets and removes bidi controls. Shaping maps Arabic letters to presentation forms by joining type, with lam-alef
  ligatures.
- **Names.** On iOS all extensions are linked into one program, and GMHarfBuzz and GMTextInput carry SheenBidi too: ours is
  compiled with every function `static` inside `gmlc_sheenbidi.c`, so no SheenBidi symbol leaves the library.
- **The web build** compiles the same C++ without exceptions; `lc_sys_web.cpp` sends each request as fields joined by
  0x1F to `gmlc_js` in `bridge.js`, which answers from `Intl` (`NumberFormat` with `roundingMode: "halfExpand"`,
  `DateTimeFormat` in UTC with `timeZoneName` parts removed, `RelativeTimeFormat`, `ListFormat`, `Collator`,
  `DisplayNames`) or says it can't.

## Build

| | |
|---|---|
| CLDR data | download the cldr-json packages (cldr-core, -numbers-full, -dates-full, -misc-full, -localenames-full 49.1.0 from npm), unpack, `python tools/gen_cldr.py <folder>` (about 3 minutes) |
| glue code, after a change of the spec | `bash tools/mac/extgen.sh` (runs extgen on the Mac and brings the files back) |
| Windows | `tools/windows/sync_to_windowspc.sh`, then on the PC `lc_build.ps1`; with Igor and the self-test: `lc_task.ps1` |
| Linux | `tools/linux/lc_build.sh` on the Ubuntu machine (inside 22.04 for its older glibc); with the self-test: `tools/linux/run_linux.sh` |
| macOS, with the self-test | `tools/mac/lc_run_mac.sh` |
| Android | `tools/windows/lc_android.ps1` (CMake), or `tools/windows/lc_android_ndk.sh` (only an NDK), then `lc_apk.ps1 -Autotest` |
| iOS | `AUTOTEST=1 tools/mac/lc_ios_build.sh`, then `lc_ios_sim.sh` |
| HTML5 | `tools/web/build_wasm.sh`, then `run_web.sh` |
| demo font | `python tools/make_fonts.py` (`--subset <folder>` to remake the Noto subsets in `tools/assets` from full fonts) |

Never run `gm-cli resourcetool` on the project. Igor builds a copy, never this folder.

## Test

- `bash tests/run.sh` and `SAN=1 bash tests/run.sh`: the C++ alone, 127 fixed checks; checksum `352de39728e2abf1` on every
  platform. `bash tests/run.sh compare` prints the system's results next to the CLDR ones for 34 locales.
- The demo tests itself with `GMLOCALE_AUTOTEST=1`, `-autotest` or `?autotest=1` (phones: the build scripts set
  `DEMO_AUTOTEST`). 271 checks (`LC_CHECKS`) and the md5 of the CLDR grid (`LC_SUM_CLDR`,
  `44649a8c3a2be318d7d31e800b29ce81`); then a picture of each page and every button pressed once. It writes
  `gmlocale_autotest_log.txt`, ending in `RESULT=PASS` or `FAIL`.
- After new CLDR data the grid's md5 changes: find out why, then take the new value only when all platforms agree on it.

## Traps that cost time

- **`other` in a struct literal on HTML5.** GameMaker 2024.14's HTML5 compiler gives the field `other:` (a keyword) an
  internal name that is not in its name table: `s[$ "other"]` and `struct_foreach` don't see it; `s.other` does.
  `locale_plural_format` reads it that way.
- No exponent literals in GML (`2.5e9` doesn't compile): write the number out or use `power`.
- Struct keys and JSON fields must not be GML built-in names (`min`, `max`, `sign`, `infinity`, `nan`...): HTML5 builds
  can't read them by name. Hence `min_fraction`, `sign_display`, `infinity_sign`.
- Noto Sans SC, KR and Hebrew are variable fonts whose default instance is Thin: `make_fonts.py` takes the Regular
  instance before subsetting.
- The GM font page must fit one texture page with its padding: 2048×2048 does not, so the demo font stays 2048×1024.
- extgen allows at most 4 arguments in a function with a string argument; lists therefore travel as text.
- The iOS simulator's app data folder is not always found by `simctl get_app_container`; `lc_ios_sim.sh` also reads the
  result from the app's console.
