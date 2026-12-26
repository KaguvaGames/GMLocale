// The self-test. The CLDR parts run with locale_set_source(LocaleSource.Cldr) and must give exactly the same text on every platform
// (fixed results and one checksum over 40 locales); the system part checks the platform's own formatters more loosely, because
// they differ by OS and version. lc_tests_step does one part in each frame.

#macro LC_CHECKS 271 // all checks of the self-test: a run that leaves something out is no pass
#macro LC_SUM_CLDR "44649a8c3a2be318d7d31e800b29ce81" // md5 of the CLDR grid, the same on every platform

function lc_tests_start()
{
    global.lc_state = {
        lines: [], passed: 0, failed: 0, bad: 0, done: false, part: "", index: -1, began: current_time, grid: "",
        parts: [
            ["Basics", lc_t_basics], ["Tags and regions", lc_t_tags], ["Plurals", lc_t_plurals], ["Numbers", lc_t_numbers],
            ["Parsing", lc_t_parsing], ["Dates", lc_t_dates], ["Relative time", lc_t_relative], ["Lists", lc_t_lists],
            ["Sorting", lc_t_sorting], ["Mixed text", lc_t_bidi], ["Tools", lc_t_tools], ["Wrong input", lc_t_wrong],
            ["CLDR checksum", lc_t_grid], ["System formatters", lc_t_system], ["Speed", lc_t_speed]]
    };
}
function lc_tests_step()
{
    var _t = global.lc_state;
    if (_t.done) return;
    if (!locale_is_ready()) return;
    if (_t.index >= 0) lc_log($"{_t.part}: {_t.failed == _t.bad ? "ok" : "FAILED"}");
    _t.index++;
    if (_t.index >= array_length(_t.parts))
    {
        _t.done = true;
        locale_set_source(LocaleSource.System);
        locale_set_current("");
        lc_log($"{_t.passed} checks passed, {_t.failed} failed, {(current_time - _t.began) / 1000} seconds");
        return;
    }
    _t.part = _t.parts[_t.index][0];
    _t.bad = _t.failed;
    locale_set_source(LocaleSource.Cldr); // every part but the system one compares with fixed CLDR results
    _t.parts[_t.index][1]();
}
function lc_log(_line)
{
    array_push(global.lc_state.lines, _line);
    show_debug_message("GLC: " + _line);
}
function lc_ok(_good, _what)
{
    if (_good)
    {
        global.lc_state.passed++;
        return true;
    }
    global.lc_state.failed++;
    if (global.lc_state.failed - global.lc_state.bad <= 20) lc_log($"  FAILED {global.lc_state.part}: {_what}   [{locale_last_error()}]");
    return false;
}
function lc_same(_value, _expected, _what)
{
    return lc_ok(is_array(_expected) ? is_array(_value) && array_equals(_value, _expected) : _value == _expected, $"{_what}: \"{_value}\", expected \"{_expected}\"");
}
/// The test date: 2026-12-25 14:05:09, a Friday
function lc_test_date() { return 46381 + (14 * 3600 + 5 * 60 + 9) / 86400; }
function lc_nb() { return chr(0xA0); }   // no-break space
function lc_nn() { return chr(0x202F); } // narrow no-break space

// ------------------------------------------------------------------------------------------------------------- parts

function lc_t_basics()
{
    lc_ok(string_pos("GMLocale 1.", locale_get_version()) == 1, "version " + locale_get_version());
    lc_same(locale_cldr_version(), "49.1.0", "CLDR version");
    lc_same(locale_get_source(), LocaleSource.Cldr, "source");
    lc_same(locale_get_backend(), "CLDR 49.1.0", "backend in CLDR mode");
    lc_same(locale_set_source(7), LocaleError.InvalidArgument, "bad source");
    lc_same(locale_last_error_code(), LocaleError.InvalidArgument, "error code");
    lc_ok(locale_last_error() != "", "error text");
    lc_same(locale_get_source(), LocaleSource.Cldr, "source kept");
    lc_same(locale_feature_source("plural"), "cldr", "plural source");
    lc_same(locale_feature_source("bidi"), "sheenbidi", "bidi source");
    lc_same(locale_feature_source("number"), "cldr", "number source in CLDR mode");
    lc_ok(array_length(locale_get_available()) >= 400, $"available {array_length(locale_get_available())}");
    lc_ok(array_length(locale_get_preferred_languages()) >= 1, "preferred languages");
    lc_ok(locale_get_device_locale() != "", "device locale");
    lc_same(locale_set_current("de_DE"), LocaleError.Ok, "set current");
    lc_same(locale_get_current(), "de-DE", "current");
    lc_same(locale_format_number(1234.5), "1.234,5", "current used for \"\"");
    locale_set_current("");
    lc_same(locale_get_current(), locale_get_device_locale(), "current back to the device's");
    lc_log($"  device {locale_get_device_locale()}, region {locale_get_device_region()}, preferred {locale_get_preferred_languages()}");
}

function lc_t_tags()
{
    lc_same(locale_canonicalize("EN_us"), "en-US", "canonicalize");
    lc_same(locale_canonicalize("de_DE.UTF-8@euro"), "de-DE", "POSIX name");
    lc_same(locale_canonicalize("iw-IL"), "he-IL", "old code");
    lc_same(locale_maximize("zh-TW"), "zh-Hant-TW", "maximize zh-TW");
    lc_same(locale_maximize("sr"), "sr-Cyrl-RS", "maximize sr");
    lc_same(locale_minimize("zh-Hant-TW"), "zh-TW", "minimize");
    lc_same(locale_minimize("en-Latn-US"), "en", "minimize en");
    lc_same(locale_negotiate(["pt-PT", "en"], ["en", "pt-BR", "es"], "en"), "en", "negotiate: first preferred wins");
    lc_same(locale_negotiate(["en", "pt-BR", "es"], ["pt-PT", "en"], "en"), "pt-BR", "negotiate pt");
    lc_same(locale_negotiate(["en", "es", "es-419"], ["es-AR"], "en"), "es-419", "negotiate es-AR");
    lc_same(locale_negotiate(["en", "fr"], ["ja"], "en"), "en", "negotiate none");
    lc_same(locale_get_display_name("es-MX", "es"), "español (México)", "autonym");
    lc_same(locale_get_display_name("de", "de"), "Deutsch", "autonym de");
    lc_same(locale_get_display_name("ja", "en"), "Japanese", "English name");
    lc_ok(locale_is_right_to_left("ar"), "ar right to left");
    lc_ok(locale_is_right_to_left("he-IL"), "he right to left");
    lc_ok(!locale_is_right_to_left("en"), "en left to right");
    lc_same(locale_get_first_day_of_week("en-US"), 0, "first day US");
    lc_same(locale_get_first_day_of_week("de-DE"), 1, "first day DE");
    lc_ok(!locale_uses_24_hour("en-US"), "12 hours US");
    lc_ok(locale_uses_24_hour("fr-FR"), "24 hours FR");
    lc_same(locale_get_measurement_system("en-US"), "US", "measurement US");
    lc_same(locale_get_measurement_system("de"), "metric", "measurement DE");
    lc_same(locale_get_currency("ja-JP"), "JPY", "currency JP");
    lc_same(locale_get_currency("pt-BR"), "BRL", "currency BR");
    lc_same(locale_get_currency("fr"), "EUR", "currency fr (France)");
}

function lc_t_plurals()
{
    var _cases = [
        ["en", 1, "one"], ["ru", 3, "few"], ["ru", 5, "many"], ["ru", 21, "one"], ["ru", 1.5, "other"], ["ar", 0, "zero"],
        ["ar", 2, "two"], ["ar", 11, "many"], ["ar", 103, "few"], ["fr", 1.5, "one"], ["fr", 1000000, "many"], ["ja", 1, "other"],
        ["pl", 22, "few"], ["pl", 25, "many"], ["cy", 3, "few"], ["he", 2, "two"], ["lt", 1.5, "many"], ["ga", 7, "many"]];
    for (var _i = 0; _i < array_length(_cases); _i++) lc_same(locale_plural(_cases[_i][1], _cases[_i][0]), _cases[_i][2], $"plural {_cases[_i][0]} {_cases[_i][1]}");
    lc_same(locale_plural_text("1.0", "en"), "other", "1.0 in English");
    lc_same(locale_plural_text("1", "en"), "one", "1 in English");
    lc_same(locale_plural_ordinal(1, "en"), "one", "1st");
    lc_same(locale_plural_ordinal(22, "en"), "two", "22nd");
    lc_same(locale_plural_ordinal(13, "en"), "other", "13th");
    lc_same(locale_plural_ordinal(23, "en"), "few", "23rd");
    lc_same(locale_plural_categories("en"), ["one", "other"], "categories en");
    lc_same(locale_plural_categories("ru"), ["one", "few", "many", "other"], "categories ru");
    lc_same(locale_plural_categories("ar"), ["zero", "one", "two", "few", "many", "other"], "categories ar");
    lc_same(locale_plural_categories("ja"), ["other"], "categories ja");
    lc_same(locale_plural_categories("en", true), ["one", "two", "few", "other"], "ordinal categories en");
    locale_set_source(LocaleSource.System);
    lc_same(locale_plural(3, "ru"), "few", "plurals in system mode are CLDR too");
    locale_set_source(LocaleSource.Cldr);
}

function lc_t_numbers()
{
    var _nb = lc_nb(), _nn = lc_nn();
    lc_same(locale_format_number(1234567.891, undefined, "en"), "1,234,567.891", "en");
    lc_same(locale_format_number(1.0005, undefined, "en"), "1.001", "en rounding");
    lc_same(locale_format_number(1.005, { max_fraction: 2 }, "en"), "1.01", "half up");
    lc_same(locale_format_number(-2.5, { max_fraction: 0 }, "en"), "-3", "half away from zero");
    lc_same(locale_format_number(1234567.891, undefined, "de"), "1.234.567,891", "de");
    lc_same(locale_format_number(1234567.891, undefined, "fr"), $"1{_nn}234{_nn}567,891", "fr");
    lc_same(locale_format_number(1234, undefined, "es"), "1234", "es 4 digits");
    lc_same(locale_format_number(12345, undefined, "es"), "12.345", "es 5 digits");
    lc_same(locale_format_number(12345678, undefined, "hi"), "1,23,45,678", "hi lakh");
    lc_same(locale_format_number(1234.5, undefined, "ar-EG"), "١٬٢٣٤٫٥", "ar-EG digits");
    lc_same(locale_format_number(1234.5, { latin_digits: true }, "ar-EG"), "1,234.5", "ar-EG latin");
    lc_same(locale_format_number(1234.5, undefined, "fa"), "۱٬۲۳۴٫۵", "fa digits");
    lc_same(locale_format_percent(0.256, undefined, "en"), "26%", "en percent");
    lc_same(locale_format_percent(0.256, undefined, "de"), $"26{_nb}%", "de percent");
    lc_same(locale_format_currency(1234.5, "USD", undefined, "en"), "$1,234.50", "en USD");
    lc_same(locale_format_currency(-1234.5, "USD", undefined, "en"), "-$1,234.50", "en -USD");
    lc_same(locale_format_currency(-5, "USD", { accounting: true }, "en"), "($5.00)", "accounting");
    lc_same(locale_format_currency(1234.5, "EUR", undefined, "de"), $"1.234,50{_nb}€", "de EUR");
    lc_same(locale_format_currency(1234.5, "JPY", undefined, "ja"), "￥1,235", "ja JPY");
    lc_same(locale_format_currency(1234.5, "JPY", undefined, "en"), "¥1,235", "en JPY");
    lc_same(locale_format_currency(5, "USD", undefined, "en-CA"), "US$5.00", "en-CA USD");
    lc_same(locale_format_currency(5, "USD", undefined, "fr"), $"5,00{_nb}$US", "fr USD");
    lc_same(locale_format_currency(5, "EUR", { currency_display: "code" }, "en"), $"EUR{_nb}5.00", "code");
    lc_same(locale_format_currency(5, "", undefined, "ja-JP"), "￥5", "region's currency");
    lc_same(locale_format_compact(1234, false, undefined, "en"), "1.2K", "compact");
    lc_same(locale_format_compact(12345, false, undefined, "en"), "12K", "compact 12345");
    lc_same(locale_format_compact(999999, false, undefined, "en"), "1M", "compact carry");
    lc_same(locale_format_compact(1500000000, false, undefined, "en"), "1.5B", "compact B");
    lc_same(locale_format_compact(1234, true, undefined, "en"), "1.2 thousand", "compact long");
    lc_same(locale_format_compact(1234567, false, undefined, "de"), $"1,2{_nb}Mio.", "de compact");
    lc_same(locale_format_compact(12345, false, undefined, "ja"), "1.2万", "ja compact");
    lc_same(locale_format_compact(1234, false, undefined, "ja"), "1234", "ja compact small");
    lc_same(locale_format_scientific(12345, undefined, "en"), "1.235E4", "scientific");
    lc_same(locale_format_number(5, { sign_display: "always" }, "en"), "+5", "sign always");
    lc_same(locale_format_number(5, { min_fraction: 2 }, "en"), "5.00", "min fraction");
    lc_same(locale_format_number(12345, { grouping: false }, "en"), "12345", "no grouping");
    lc_same(locale_format_number(123456, { significant: 2 }, "en"), "120,000", "significant");
    lc_same(locale_format_number(7, { min_integer: 3 }, "en"), "007", "min integer");
    lc_same(locale_format_number(infinity, undefined, "en"), "∞", "infinity");
    lc_same(locale_format_number(-0, undefined, "en"), "0", "minus zero");
    var _s = locale_get_symbols("de");
    lc_ok(is_struct(_s) && _s.decimal == "," && _s.group == ".", "de symbols");
    _s = locale_get_symbols("ar-EG");
    lc_ok(is_struct(_s) && _s.numbering_system == "arab" && _s.digits == "٠١٢٣٤٥٦٧٨٩", "ar-EG symbols");
    lc_same(locale_get_currency_symbol("USD", 0, "en"), "$", "symbol");
    lc_same(locale_get_currency_symbol("USD", 0, "en-CA"), "US$", "symbol en-CA");
    lc_same(locale_get_currency_symbol("USD", 2, "en"), "USD", "code");
}

function lc_t_parsing()
{
    lc_same(locale_parse_number("1.234,5", "de"), 1234.5, "de");
    lc_same(locale_parse_number("٣٫٥", "ar-EG"), 3.5, "ar digits");
    lc_same(locale_parse_number("25" + lc_nb() + "%", "fr"), 0.25, "percent");
    lc_same(locale_parse_number("-$1,234.50", "en"), -1234.5, "money");
    lc_same(locale_parse_number("(5.00)", "en"), -5, "accounting");
    lc_same(locale_parse_number("1 234,5", "fr"), 1234.5, "plain space as group");
    lc_ok(is_nan(locale_parse_number("abc", "en")), "no number");
    lc_same(locale_last_error_code(), LocaleError.InvalidArgument, "no number error");
    // round trips in 8 locales
    var _tags = ["en", "de", "fr", "ar-EG", "fa", "hi", "ja", "ru"];
    for (var _i = 0; _i < array_length(_tags); _i++)
    {
        var _txt = locale_format_number(-12345.678, undefined, _tags[_i]);
        lc_same(locale_parse_number(_txt, _tags[_i]), -12345.678, $"round trip {_tags[_i]} \"{_txt}\"");
    }
}

function lc_t_dates()
{
    var _d = lc_test_date(), _nn = lc_nn();
    lc_same(locale_format_date(_d, LocaleDateStyle.Full, "en"), "Friday, December 25, 2026", "en full");
    lc_same(locale_format_datetime(_d, LocaleDateStyle.Short, LocaleDateStyle.Short, "en-US"), $"12/25/26, 2:05{_nn}PM", "en short");
    lc_same(locale_format_date(_d, LocaleDateStyle.Short, "en-GB"), "25/12/2026", "en-GB short");
    lc_same(locale_format_datetime(_d, LocaleDateStyle.Medium, LocaleDateStyle.Medium, "de"), "25.12.2026, 14:05:09", "de medium");
    lc_same(locale_format_date(_d, LocaleDateStyle.Long, "fr"), "25 décembre 2026", "fr long");
    lc_same(locale_format_date(_d, LocaleDateStyle.Full, "ja"), "2026年12月25日金曜日", "ja full");
    lc_same(locale_format_time(_d, LocaleDateStyle.Full, "en"), $"2:05:09{_nn}PM", "en time full (no zone)");
    lc_same(locale_format_time(_d, LocaleDateStyle.Full, "es"), "14:05:09", "es time full");
    lc_same(locale_format_skeleton(_d, "yMMMd", "en"), "Dec 25, 2026", "skeleton en");
    lc_same(locale_format_skeleton(_d, "yMMMd", "fr"), "25 déc. 2026", "skeleton fr");
    lc_same(locale_format_skeleton(_d, "jm", "en-US"), $"2:05{_nn}PM", "jm en-US");
    lc_same(locale_format_skeleton(_d, "jm", "de"), "14:05", "jm de");
    lc_same(locale_get_month_name(3, 0, "ru"), "март", "month ru");
    lc_same(locale_get_month_name(12, 1, "en"), "Dec", "month short");
    lc_same(locale_get_weekday_name(5, 0, "de"), "Freitag", "weekday de");
    lc_same(locale_get_weekday_name(0, 2, "en"), "S", "weekday narrow");
    lc_same(locale_get_date_pattern(LocaleDateStyle.Medium, LocaleDateStyle.None, "en"), "MMM d, y", "pattern");
    lc_same(date_get_weekday(_d), 5, "GameMaker agrees it is a Friday");
}

function lc_t_relative()
{
    lc_same(locale_format_relative(-3, "minute", false, false, "en"), "3 minutes ago", "ago");
    lc_same(locale_format_relative(1, "day", false, false, "en"), "in 1 day", "in");
    lc_same(locale_format_relative(-1, "day", false, true, "en"), "yesterday", "words");
    lc_same(locale_format_relative(-2, "hour", true, false, "en"), "2 hr. ago", "short");
    lc_same(locale_format_relative(-5, "minute", false, false, "ru"), "5 минут назад", "ru");
    lc_same(locale_format_relative(2, "week", false, true, "de"), "in 2 Wochen", "de");
    var _d = lc_test_date();
    lc_same(locale_format_time_ago(_d - 3 / 1440, _d, false, "en"), "3 minutes ago", "time ago minutes");
    lc_same(locale_format_time_ago(_d - 1, _d, false, "en"), "yesterday", "time ago day");
    lc_same(locale_format_time_ago(_d + 15, _d, false, "en"), "in 2 weeks", "time ago weeks");
    lc_same(locale_format_time_ago(_d, _d, false, "en"), "now", "time ago now");
}

function lc_t_lists()
{
    lc_same(locale_format_list(["a", "b", "c"], 0, "en"), "a, b, and c", "and");
    lc_same(locale_format_list(["a", "b", "c"], 1, "en"), "a, b, or c", "or");
    lc_same(locale_format_list(["a", "b"], 0, "en"), "a and b", "two");
    lc_same(locale_format_list(["a"], 0, "en"), "a", "one");
    lc_same(locale_format_list([], 0, "en"), "", "none");
    lc_same(locale_format_list(["agua", "hilo"], 0, "es"), "agua e hilo", "es y -> e");
    lc_same(locale_format_list(["agua", "hielo"], 0, "es"), "agua y hielo", "es hie keeps y");
    lc_same(locale_format_list(["uno", "otro"], 1, "es"), "uno u otro", "es o -> u");
    lc_same(locale_format_list(["א", "B"], 0, "he"), "א ו-B", "he");
    lc_same(locale_format_list(["a", "b", "c"], 0, "de"), "a, b und c", "de");
}

function lc_t_sorting()
{
    lc_same(locale_compare("apple", "Banana", LocaleStrength.Tertiary, false, "en"), -1, "a < B");
    lc_same(locale_compare("a", "A", LocaleStrength.Tertiary, false, "en"), -1, "a < A");
    lc_same(locale_compare("a", "A", LocaleStrength.Primary, false, "en"), 0, "a = A primary");
    lc_same(locale_compare("e", "é", LocaleStrength.Tertiary, false, "en"), -1, "e < é");
    lc_same(locale_compare("é", "f", LocaleStrength.Tertiary, false, "en"), -1, "é < f");
    lc_same(locale_compare("ä", "z", LocaleStrength.Tertiary, false, "sv"), 1, "sv ä > z");
    lc_same(locale_compare("ä", "z", LocaleStrength.Tertiary, false, "de"), -1, "de ä < z");
    lc_same(locale_compare("ñ", "nz", LocaleStrength.Tertiary, false, "es"), 1, "es ñ > nz");
    lc_same(locale_compare("chata", "hrad", LocaleStrength.Tertiary, false, "cs"), 1, "cs ch > h");
    lc_same(locale_compare("item 10", "item 2", LocaleStrength.Tertiary, true, "en"), 1, "numeric");
    lc_same(locale_compare("item 10", "item 2", LocaleStrength.Tertiary, false, "en"), -1, "not numeric");
    lc_same(locale_compare("ı", "i", LocaleStrength.Tertiary, false, "tr"), -1, "tr ı < i");
    lc_same(locale_compare("zebra", "еж", LocaleStrength.Tertiary, false, "ru"), 1, "ru Cyrillic first");
    lc_same(locale_compare("zebra", "еж", LocaleStrength.Tertiary, false, "en"), -1, "en Latin first");
    lc_same(locale_compare("か", "カ", LocaleStrength.Primary, false, "ja"), 0, "kana");
    var _words = ["zebra", "Äpfel", "apple", "Zürich", "éclair", "eclair", "item 10", "item 2", "Ångström"];
    lc_same(locale_sort(_words, LocaleStrength.Tertiary, true, "de"), ["Ångström", "Äpfel", "apple", "eclair", "éclair", "item 2", "item 10", "zebra", "Zürich"], "sort de");
    lc_same(locale_sort(_words, LocaleStrength.Tertiary, true, "sv"), ["apple", "eclair", "éclair", "item 2", "item 10", "zebra", "Zürich", "Ångström", "Äpfel"], "sort sv");
    lc_same(_words[0], "zebra", "the array given is not changed");
}

function lc_t_bidi()
{
    lc_same(locale_bidi_direction("123 سلام"), LocaleDirection.RightToLeft, "direction ar");
    lc_same(locale_bidi_direction("hello שלום"), LocaleDirection.LeftToRight, "direction en");
    lc_same(locale_bidi_direction("123 !"), LocaleDirection.Auto, "no strong letter");
    lc_same(locale_bidi_visual("abc אבג def", LocaleDirection.Auto, false), "abc גבא def", "visual");
    lc_same(locale_bidi_visual("אב 12 cd", LocaleDirection.RightToLeft, false), "cd 12 בא", "right-to-left base");
    lc_same(locale_bidi_visual("א(ב)", LocaleDirection.RightToLeft, false), "(ב)א", "mirrored brackets");
    lc_same(locale_bidi_visual("abc\nאב", LocaleDirection.Auto, false), "abc\nבא", "lines on their own");
    lc_same(locale_shape_arabic("لا"), "ﻻ", "lam-alef");
    lc_same(locale_shape_arabic("بسم"), "ﺑﺴﻢ", "joined forms");
    lc_same(locale_bidi_visual("بسم", LocaleDirection.Auto, true), "ﻢﺴﺑ", "visual and joined");
    var _r = locale_bidi_runs("abc אבג def", LocaleDirection.Auto);
    lc_same(_r.base, LocaleDirection.LeftToRight, "runs base");
    lc_same(array_length(_r.runs), 3, "runs count");
    lc_ok(array_length(_r.runs) == 3 && _r.runs[1].level == 1 && _r.runs[1].text == "אבג" && _r.runs[1].start == 4 && _r.runs[1].length == 3, "middle run");
    var _lines = locale_bidi_wrap("one two three four five", string_width("one two three") + 1, LocaleDirection.LeftToRight);
    lc_same(_lines, ["one two three", "four five"], "wrap");
}

function lc_t_tools()
{
    var _forms = { one: "# apple", other: "# apples" };
    lc_same(locale_plural_format(1, _forms, "en"), "1 apple", "plural format one");
    lc_same(locale_plural_format(1234, _forms, "en"), "1,234 apples", "plural format other");
    lc_same(locale_plural_format(0, { "=0": "no apples", one: "# apple", other: "# apples" }, "en"), "no apples", "exact form");
    var _ru = { one: "# яблоко", few: "# яблока", many: "# яблок", other: "# яблока" };
    lc_same(locale_plural_format(5, _ru, "ru"), "5 яблок", "ru many");
    lc_same(locale_plural_format(22, _ru, "ru"), "22 яблока", "ru few");
    lc_same(locale_plural_format(3, { other: "# 個" }, "ja"), "3 個", "ja");
}

function lc_t_wrong()
{
    lc_same(locale_format_number(1234.5, undefined, "xx-YY"), "1,234.5", "unknown language falls back to root");
    lc_same(locale_format_number(1234.5, undefined, "!!"), "1,234.5", "bad tag");
    lc_same(locale_format_relative(3, "fortnight"), "", "bad unit");
    lc_same(locale_last_error_code(), LocaleError.InvalidArgument, "bad unit error");
    lc_same(__locale_format_number(1, 9, "", "en"), "", "bad style");
    lc_same(locale_last_error_code(), LocaleError.InvalidArgument, "bad style error");
    lc_same(__locale_format_number(1, LocaleNumberStyle.Currency, "", "en"), "", "money without currency");
    lc_same(__locale_format_date(lc_test_date(), LocaleDateStyle.None, LocaleDateStyle.None, "en"), "", "no date and no time");
    lc_same(locale_format_skeleton(lc_test_date(), "", "en"), "", "empty skeleton");
    lc_same(locale_format_number(NaN, undefined, "en"), "NaN", "NaN");
    lc_same(locale_format_number(power(10, 300), { grouping: false, max_fraction: 0 }, "en"), "1" + string_repeat("0", 300), "huge");
    lc_same(locale_plural(-1, "en"), "one", "negative plural");
    lc_same(locale_bidi_visual("", LocaleDirection.Auto, true), "", "empty bidi");
    lc_same(locale_sort([], LocaleStrength.Tertiary, false, "en"), [], "empty sort");
    lc_same(locale_compare("", "a", LocaleStrength.Tertiary, false, "en"), -1, "empty compare");
    lc_same(locale_get_month_name(13, 0, "en"), "", "month 13");
    lc_ok(locale_last_error_code() == LocaleError.InvalidArgument, "month 13 error");
    lc_same(locale_format_number(1, undefined, "en"), "1", "works after errors");
    lc_same(locale_last_error_code(), LocaleError.Ok, "error cleared");
}

/// One md5 over many results in 40 locales: equal on every platform, because it is all CLDR data and the same C++
function lc_t_grid()
{
    var _tags = ["en-US", "en-GB", "en-IN", "es-ES", "es-MX", "fr-FR", "fr-CA", "de-DE", "de-CH", "it-IT", "pt-BR", "pt-PT", "nl-NL",
        "sv-SE", "da-DK", "nb-NO", "fi-FI", "pl-PL", "cs-CZ", "tr-TR", "ru-RU", "uk-UA", "el-GR", "ar-EG", "ar-SA", "fa-IR", "he-IL",
        "hi-IN", "bn-BD", "th-TH", "vi-VN", "id-ID", "ms-MY", "ja-JP", "ko-KR", "zh-CN", "zh-TW", "sw-KE", "am-ET", "sr-Latn-RS"];
    var _d = lc_test_date(), _out = "";
    var _words = ["zebra", "Äpfel", "apple", "Zürich", "éclair", "eclair", "item 10", "item 2", "Ångström", "çay", "ıslak", "über"];
    for (var _i = 0; _i < array_length(_tags); _i++)
    {
        var _t = _tags[_i];
        _out += _t + "|" + locale_format_number(-1234567.891, undefined, _t) + "|" + locale_format_percent(0.4567, undefined, _t);
        _out += "|" + locale_format_currency(-9876.543, "", undefined, _t) + "|" + locale_format_currency(42, "EUR", { currency_display: "narrow" }, _t);
        _out += "|" + locale_format_compact(1234, false, undefined, _t) + "|" + locale_format_compact(5500000, true, undefined, _t) + "|" + locale_format_compact(2500000000, false, undefined, _t);
        _out += "|" + locale_format_scientific(0.000123, undefined, _t);
        for (var _s = 0; _s < 4; _s++) _out += "|" + locale_format_datetime(_d, _s, _s, _t);
        var _sk = ["yMMMd", "MMMMEEEEd", "jm", "Hms", "yM", "MMMd", "yQQQ"];
        for (var _k = 0; _k < array_length(_sk); _k++) _out += "|" + locale_format_skeleton(_d, _sk[_k], _t);
        _out += "|" + locale_format_relative(-3, "minute", false, false, _t) + "|" + locale_format_relative(1, "day", false, true, _t) + "|" + locale_format_relative(2, "month", true, false, _t);
        _out += "|" + locale_format_list(["A", "B", "C"], 0, _t) + "|" + locale_format_list(["A", "B"], 1, _t);
        _out += "|" + string(locale_plural_categories(_t)) + "|" + locale_get_month_name(5, 0, _t) + "|" + locale_get_weekday_name(3, 1, _t);
        _out += "|" + string(locale_sort(_words, LocaleStrength.Tertiary, true, _t)) + "|" + locale_get_display_name(_t, _t) + "\n";
    }
    global.lc_state.grid = _out;
    var _sum = md5_string_utf8(_out);
    lc_log($"  CLDR grid: {string_length(_out)} characters, md5 {_sum}");
    lc_same(_sum, LC_SUM_CLDR, "CLDR grid checksum");
}

/// The platform's own formatters: what they give differs by OS and version, so these checks are loose
function lc_t_system()
{
    locale_set_source(LocaleSource.System);
    var _backend = locale_get_backend();
    lc_log($"  system: {_backend}");
    var _kinds = ["number", "currency", "compact", "date", "relative", "list", "collation", "display_name"];
    var _from = "";
    for (var _i = 0; _i < array_length(_kinds); _i++) _from += $"{_kinds[_i]}={locale_feature_source(_kinds[_i])} ";
    lc_log("  " + _from);
    lc_ok(_backend != "", "backend named");
    var _d = lc_test_date();
    var _tags = ["en-US", "de-DE", "fr-FR", "es-MX", "ar-EG", "he-IL", "ja-JP", "ru-RU", "hi-IN", "zh-CN"];
    for (var _i = 0; _i < array_length(_tags); _i++)
    {
        var _t = _tags[_i];
        var _n = locale_format_number(-12345.678, undefined, _t);
        var _back = locale_parse_number(_n, _t);
        lc_ok(_n != "" && abs(_back + 12345.678) < 0.0001, $"{_t} number \"{_n}\" reads back as {_back}");
        var _m = locale_format_currency(1234.5, "", undefined, _t);
        var _date = locale_format_date(_d, LocaleDateStyle.Long, _t);
        var _rel = locale_format_relative(-3, "minute", false, false, _t);
        var _list = locale_format_list(["A", "B", "C"], 0, _t);
        lc_ok(_m != "" && _date != "" && _rel != "" && _list != "", $"{_t} money / date / relative / list not empty");
        lc_ok(string_pos("GMT", _date) == 0 && string_pos("UTC", _date) == 0, $"{_t} no time zone in \"{_date}\"");
        if (_i < 4) lc_log($"  {_t}: {_n} | {_m} | {_date} | {locale_format_time(_d, LocaleDateStyle.Short, _t)} | {_rel} | {_list} | {locale_format_compact(1234567, false, undefined, _t)}");
    }
    lc_same(locale_compare("a", "b", LocaleStrength.Tertiary, false, "en"), -1, "system a < b");
    lc_same(locale_compare("b", "a", LocaleStrength.Tertiary, false, "en"), 1, "system b > a");
    lc_same(locale_compare("ä", "z", LocaleStrength.Tertiary, false, "sv"), 1, "system sv ä > z");
    lc_same(locale_compare("item 10", "item 2", LocaleStrength.Tertiary, true, "en"), 1, "system numeric");
    var _words = ["pear", "Apple", "banana", "cherry", "apple", "Banana"];
    var _sys = locale_sort(_words, LocaleStrength.Tertiary, false, "en");
    locale_set_source(LocaleSource.Cldr);
    lc_same(_sys, locale_sort(_words, LocaleStrength.Tertiary, false, "en"), "system sort agrees with CLDR on plain words");
    locale_set_source(LocaleSource.System);
    lc_same(locale_plural(2, "ar"), "two", "plurals stay CLDR");
    lc_ok(locale_get_display_name("fr", "en") != "", "display name");
    locale_set_source(LocaleSource.Cldr);
}

function lc_t_speed()
{
    var _rounds = 300;
    var _t0 = get_timer();
    for (var _i = 0; _i < _rounds; _i++) locale_format_number(_i * 1.25, undefined, "de");
    var _cldr = (get_timer() - _t0) / _rounds;
    locale_set_source(LocaleSource.System);
    _t0 = get_timer();
    for (var _i = 0; _i < _rounds; _i++) locale_format_number(_i * 1.25, undefined, "de");
    var _sys = (get_timer() - _t0) / _rounds;
    locale_set_source(LocaleSource.Cldr);
    _t0 = get_timer();
    for (var _i = 0; _i < _rounds; _i++) locale_bidi_visual($"GMLocale يدعم {_i} English", LocaleDirection.Auto, true);
    var _bidi = (get_timer() - _t0) / _rounds;
    lc_log($"  speed per call: number CLDR {string_format(_cldr, 1, 1)} us, system {string_format(_sys, 1, 1)} us, bidi {string_format(_bidi, 1, 1)} us");
    // the same jobs in plain GML, where GML can do them: English grouping, the Russian plural rule, sorting (byte order only)
    var _opt = { max_fraction: 2 };
    _t0 = get_timer();
    for (var _i = 0; _i < _rounds; _i++) locale_format_number(_i * 1234.25, _opt, "en-US");
    var _num_lc = (get_timer() - _t0) / _rounds;
    _t0 = get_timer();
    for (var _i = 0; _i < _rounds; _i++) lc_gml_group(_i * 1234.25);
    var _num_gml = (get_timer() - _t0) / _rounds;
    lc_same(lc_gml_group(1234567.25), locale_format_number(1234567.25, _opt, "en-US"), "plain GML grouping gives the same text");
    _t0 = get_timer();
    for (var _i = 0; _i < _rounds * 4; _i++) locale_plural(_i, "ru");
    var _pl_lc = (get_timer() - _t0) / (_rounds * 4);
    _t0 = get_timer();
    for (var _i = 0; _i < _rounds * 4; _i++) lc_gml_plural_ru(_i);
    var _pl_gml = (get_timer() - _t0) / (_rounds * 4);
    var _names = [];
    for (var _i = 0; _i < 500; _i++) array_push(_names, choose("Zoe", "Ängel", "émile", "Bob", "álvaro", "Chloé", "zack", "Ana") + string(_i * 7919 mod 1000));
    _t0 = get_timer();
    for (var _r = 0; _r < 5; _r++) locale_sort(_names, LocaleStrength.Tertiary, false, "de");
    var _sort_lc = (get_timer() - _t0) / 5000;
    _t0 = get_timer();
    for (var _r = 0; _r < 5; _r++) { var _c = array_create(500); array_copy(_c, 0, _names, 0, 500); array_sort(_c, true); }
    var _sort_gml = (get_timer() - _t0) / 5000;
    lc_log($"  speed vs GML: number {string_format(_num_lc, 1, 1)} us / GML {string_format(_num_gml, 1, 1)} us; plural ru {string_format(_pl_lc, 1, 2)} us / GML {string_format(_pl_gml, 1, 2)} us; sort 500 names {string_format(_sort_lc, 1, 2)} ms / GML byte order {string_format(_sort_gml, 1, 2)} ms");
    lc_ok(_cldr > 0 && _bidi > 0, "measured");
}
// en-US grouping with up to 2 decimals, written in plain GML (for the speed comparison only)
function lc_gml_group(_v)
{
    var _neg = _v < 0;
    _v = round(abs(_v) * 100) / 100;
    var _int = floor(_v);
    var _frac = round((_v - _int) * 100);
    var _s = string(_int);
    var _out = "";
    var _n = string_length(_s);
    for (var _k = 1; _k <= _n; _k++)
    {
        _out += string_char_at(_s, _k);
        if ((_n - _k) mod 3 == 0 && _k < _n) _out += ",";
    }
    if (_frac > 0)
    {
        var _f = string_replace_all(string_format(_frac, 2, 0), " ", "0");
        if (string_char_at(_f, 2) == "0") _f = string_char_at(_f, 1);
        _out += "." + _f;
    }
    return (_neg ? "-" : "") + _out;
}
// the CLDR cardinal rule of Russian for whole numbers, written in plain GML
function lc_gml_plural_ru(_n)
{
    var _m10 = _n mod 10, _m100 = _n mod 100;
    if (_m10 == 1 && _m100 != 11) return "one";
    if (_m10 >= 2 && _m10 <= 4 && (_m100 < 12 || _m100 > 14)) return "few";
    return "many";
}
