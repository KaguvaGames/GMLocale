// The demo's pages: the showcase (pick a language, see its numbers, money, dates, plurals and sorting), mixed text (Arabic and
// Hebrew with English, as stored and as drawn) and the self-test.

#macro DEMO_LANGS ["en-US", "en-GB", "es-ES", "es-MX", "fr-FR", "de-DE", "it-IT", "pt-BR", "nl-NL", "sv-SE", "pl-PL", "tr-TR", "ru-RU", "uk-UA", "el-GR", "ar-EG", "ar-SA", "fa-IR", "he-IL", "ja-JP", "zh-CN", "ko-KR"]

/// Draws a text that may hold right-to-left letters: ordered and joined for draw_text
function demo_bidi(_x, _y, _text, _color = DEMO_TEXT, _size = 22, _align = fa_left)
{
    demo_text(_x, _y, locale_bidi_cached(_text), _color, _size, _align);
}

/// The showcase: one language at a time, with the system's formatters or the built-in CLDR data
function DemoShowcasePage() constructor
{
    title = "Pick a language";
    langs = DEMO_LANGS;
    lang = 0;
    // the device's language when the demo has it
    var _best = locale_negotiate(langs, locale_get_preferred_languages(), "en-US");
    for (var _i = 0; _i < array_length(langs); _i++) if (langs[_i] == _best) lang = _i;
    source = locale_get_source();
    names = [];
    rows = [];
    key = "";

    static refresh = function()
    {
        var _key = string(lang) + "|" + string(source);
        if (_key == key) return;
        key = _key;
        locale_set_source(source);
        var _t = langs[lang];
        names = [];
        for (var _i = 0; _i < array_length(langs); _i++) array_push(names, locale_get_display_name(langs[_i], langs[_i]));
        var _d = date_current_datetime();
        var _fixed = 46381 + (14 * 3600 + 5 * 60 + 9) / 86400;
        var _apples = { one: "# apple", other: "# apples" };
        var _cats = locale_plural_categories(_t), _ords = locale_plural_categories(_t, true);
        var _pl = "";
        var _ns = [0, 1, 2, 3, 5, 11, 21, 1.5];
        for (var _i = 0; _i < array_length(_ns); _i++) _pl += (_i > 0 ? "   " : "") + locale_format_number(_ns[_i], undefined, _t) + " " + locale_plural(_ns[_i], _t);
        var _words = ["zebra", "Äpfel", "apple", "Zürich", "éclair", "eclair", "Ångström", "item 10", "item 2", "çay"];
        rows = [
            ["Language", $"{locale_get_display_name(_t, "en")}, {locale_is_right_to_left(_t) ? "right to left" : "left to right"}:  {names[lang]}"],
            ["Number", locale_format_number(1234567.891, undefined, _t) + "     " + locale_format_number(-0.5, undefined, _t)],
            ["Percent", locale_format_percent(0.256, undefined, _t) + "     " + locale_format_percent(1.5, undefined, _t)],
            ["Money", locale_format_currency(1234.5, "", undefined, _t) + "     " + locale_format_currency(-42, "EUR", { accounting: true }, _t) + "     " + locale_format_currency(9.99, "USD", undefined, _t)],
            ["Compact", locale_format_compact(1234, false, undefined, _t) + "   " + locale_format_compact(1500000, false, undefined, _t) + "   " + locale_format_compact(2500000000, false, undefined, _t) + "   " + locale_format_compact(1234, true, undefined, _t)],
            ["Parse back", string(locale_parse_number(locale_format_number(1234567.891, undefined, _t), _t))],
            ["Today", locale_format_date(_d, LocaleDateStyle.Full, _t)],
            ["Now", locale_format_datetime(_d, LocaleDateStyle.Medium, LocaleDateStyle.Short, _t) + "     " + locale_format_time(_d, LocaleDateStyle.Medium, _t)],
            ["Short / skeletons", locale_format_date(_fixed, LocaleDateStyle.Short, _t) + "     " + locale_format_skeleton(_fixed, "MMMMd", _t) + "     " + locale_format_skeleton(_fixed, "jm", _t)],
            ["Relative", locale_format_relative(-3, "minute", false, true, _t) + "  ·  " + locale_format_relative(-1, "day", false, true, _t) + "  ·  " + locale_format_relative(2, "week", false, true, _t)],
            ["List", locale_format_list(["Ana", "Ben", "Chen"], 0, _t) + "  ·  " + locale_format_list(["Ana", "Ben"], 1, _t)],
            ["Plural rules", string_join_ext(", ", _cats) + "   (ordinal: " + string_join_ext(", ", _ords) + ")"],
            ["Plural of", _pl],
            ["Plural text (en forms)", locale_plural_format(1, _apples, _t) + ", " + locale_plural_format(2, _apples, _t)],
            ["Months", locale_get_month_name(1, 0, _t) + ", " + locale_get_month_name(2, 1, _t) + ", " + locale_get_month_name(12, 0, _t)],
            ["Region", (locale_uses_24_hour(_t) ? "24-hour clock" : "12-hour clock") + ",  " + locale_get_measurement_system(_t) + " units,  " + locale_get_currency(_t) + ",  week starts on " + locale_get_weekday_name(locale_get_first_day_of_week(_t), 0, _t)],
            ["Sorted", string_join_ext("  ", locale_sort(_words, LocaleStrength.Tertiary, true, _t))],
            ["Made by", $"numbers: {locale_feature_source("number")},  dates: {locale_feature_source("date")},  sorting: {locale_feature_source("collation")},  plurals: cldr"]];
        locale_set_source(LocaleSource.System);
    };

    static step = function(_seconds) { refresh(); };
    static scene = function() {};
    static draw = function()
    {
        refresh();
        // the languages, in their own names
        demo_panel(12, 76, 356, 632);
        for (var _i = 0; _i < array_length(langs); _i++)
        {
            var _x = 20 + (_i mod 2) * 172, _y = 84 + (_i div 2) * 42;
            if (demo_button(_x, _y, 166, 36, locale_bidi_cached(names[_i]), _i == lang, 18)) lang = _i;
        }
        demo_text(24, 552, "Formatters", DEMO_SOFT, 18);
        var _s = demo_choice(24, 578, 332, ["System", "CLDR (same everywhere)"], source, 17);
        if (_s != source) source = _s;
        demo_text(24, 628, "Device: " + locale_get_device_locale(), DEMO_SOFT, 17);
        demo_text(24, 652, "System: " + locale_get_backend(), DEMO_SOFT, 17);
        demo_text(24, 676, langs[lang], DEMO_HOT, 17);
        // what the language looks like
        demo_panel(380, 76, 888, 632);
        for (var _i = 0; _i < array_length(rows); _i++)
        {
            var _y = 86 + _i * 34;
            demo_text(396, _y + 2, rows[_i][0], DEMO_SOFT, 18);
            demo_bidi(590, _y, rows[_i][1], _i == 0 ? DEMO_HOT : DEMO_TEXT, 21);
        }
    };
    static clean = function() { locale_set_source(LocaleSource.System); };
}

/// Mixed text: what draw_text shows for a text as stored, and for the same text ordered and joined by GMLocale
function DemoMixedPage() constructor
{
    title = "Mixed left-to-right and right-to-left text";
    samples = [
        "GMLocale يدعم العربية و English معاً: 123 نقطة",
        "שלום world! המחיר הוא 45.90 ₪ (כולל מע״מ)",
        "The word «مرحبا» means hello (in Arabic)",
        "سجل اللاعب 3 أهداف في 90 دقيقة!",
        "Level 12: אויב חדש הופיע [boss]"];
    sample = 0;
    base = LocaleDirection.Auto;
    ask = -1;
    custom = "";
    static text = function() { return custom != "" ? custom : samples[sample]; };
    static answer = function(_id, _ok, _result) { if (_id == ask && _ok) custom = _result; ask = -1; };
    static step = function(_seconds) {};
    static scene = function() {};
    static draw = function()
    {
        demo_panel(12, 76, 1256, 112);
        for (var _i = 0; _i < array_length(samples); _i++) if (demo_button(24 + _i * 160, 88, 150, 40, $"Sample {_i + 1}", custom == "" && _i == sample, 18)) { sample = _i; custom = ""; }
        if (demo_button(836, 88, 200, 40, "Type your own", custom != "", 18))
        {
            if (obj_lc_app.autotest) custom = "Score: 1500 نقطة";
            else ask = get_string_async("A text with Arabic or Hebrew and English", text());
        }
        demo_text(24, 140, "Base direction", DEMO_SOFT, 18);
        base = demo_choice(170, 136, 420, ["Auto", "Left to right", "Right to left"], base, 17);
        var _t = text();
        var _dir = locale_bidi_direction(_t);
        demo_text(620, 142, "First strong letter: " + ["none", "left to right", "right to left"][_dir], DEMO_SOFT, 18);

        demo_panel(12, 200, 1256, 508);
        demo_text(28, 212, "As stored, drawn with draw_text alone (letters in reading order, Arabic not joined):", DEMO_SOFT, 18);
        demo_text(28, 240, _t, DEMO_BAD, 26);
        demo_text(28, 300, "With locale_bidi_visual: runs ordered for display, Arabic letters joined:", DEMO_SOFT, 18);
        demo_text(28, 328, locale_bidi_cached(_t, base), DEMO_GOOD, 30);
        demo_text(28, 392, "The runs (locale_bidi_runs), in display order; orange = right to left:", DEMO_SOFT, 18);
        var _r = locale_bidi_runs(_t, base), _x = 28;
        for (var _i = 0; _i < array_length(_r.runs); _i++)
        {
            var _run = _r.runs[_i];
            var _rtl = (_run.level mod 2) == 1;
            var _v = locale_bidi_cached(_run.text, _rtl ? LocaleDirection.RightToLeft : LocaleDirection.LeftToRight);
            draw_set_font(fnt_lc);
            var _w = string_width(_v) * 26 / 32;
            demo_round(_x, 420, _w + 12, 44, _rtl ? #5a3a14 : #1d3a52, 8);
            demo_text(_x + 6, 426, _v, _rtl ? DEMO_HOT : DEMO_COOL, 26);
            demo_text(_x + 6, 468, $"{_run.start}+{_run.length}", DEMO_SOFT, 14);
            _x += _w + 18;
        }
        demo_text(28, 510, "Wrapped to 520 pixels (locale_bidi_wrap), each line ordered on its own:", DEMO_SOFT, 18);
        draw_set_font(fnt_lc);
        var _lines = locale_bidi_wrap(_t + " " + _t, 520 * 32 / 22, base);
        for (var _i = 0; _i < min(5, array_length(_lines)); _i++)
        {
            if (_dir == LocaleDirection.RightToLeft && base != LocaleDirection.LeftToRight) demo_text(568, 540 + _i * 30, _lines[_i], DEMO_TEXT, 22, fa_right);
            else demo_text(28, 540 + _i * 30, _lines[_i], DEMO_TEXT, 22);
        }
        demo_text(1240, 660, "SheenBidi " + "(Unicode Bidirectional Algorithm)", DEMO_SOFT, 16, fa_right);
    };
    static clean = function() {};
}

/// The self-test, with its log
function DemoTestsPage() constructor
{
    title = "Self-test";
    // opened again by a person: run again. In the autotest's button round the results stay
    if (!variable_global_exists("lc_state") || (global.lc_state.done && !obj_lc_app.autotest)) lc_tests_start();
    static step = function(_seconds) {};
    static scene = function() { lc_tests_step(); };
    static draw = function()
    {
        var _t = global.lc_state, _n = array_length(_t.lines), _first = max(0, _n - 24);
        demo_round(24, 72, 1232, 590, DEMO_PANEL, 18);
        for (var _i = _first; _i < _n; _i++)
        {
            var _bad = string_pos("FAILED", _t.lines[_i]) > 0, _c = _bad ? DEMO_BAD : (string_char_at(_t.lines[_i], 1) == " " ? DEMO_SOFT : DEMO_TEXT);
            demo_text(44, 80 + (_i - _first) * 24, locale_bidi_cached(string_copy(_t.lines[_i], 1, 150)), _c, 17);
        }
        demo_text(DEMO_W / 2, 670, _t.done ? (_t.failed == 0 ? $"All {_t.passed} checks passed" : $"{_t.failed} of {_t.passed + _t.failed} checks failed") : $"{_t.part}... {_t.passed} checks passed so far", _t.failed > 0 ? DEMO_BAD : (_t.done ? DEMO_GOOD : DEMO_SOFT), 28, fa_center);
    };
    static clean = function() {};
}
