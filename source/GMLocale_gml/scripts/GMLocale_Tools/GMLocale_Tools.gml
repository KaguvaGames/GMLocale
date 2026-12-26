// GMLocale_Tools: the functions most games use. They take optional arguments, structs and arrays, and call the extension's
// functions (GMLocale_API). Every tag argument may be "" for the current locale (locale_set_current, at first the device's).
//
// Option structs for numbers (every field optional; the names avoid GameMaker's own functions such as min, max and sign):
//     { min_fraction: 0, max_fraction: 2, min_integer: 1, significant: 3, grouping: false, sign_display: "always" | "never" |
//       "except_zero", latin_digits: true, currency_display: "symbol" | "narrow" | "code" | "name", accounting: true }

// ------------------------------------------------------------------------------------------------------------------ helpers

/// The extension's option text for a number option struct
function __locale_options(_options)
{
    if (!is_struct(_options)) return is_string(_options) ? _options : "";
    var _o = "";
    if (variable_struct_exists(_options, "min_fraction")) _o += $"min={_options.min_fraction};";
    if (variable_struct_exists(_options, "max_fraction")) _o += $"max={_options.max_fraction};";
    if (variable_struct_exists(_options, "min_integer")) _o += $"int={_options.min_integer};";
    if (variable_struct_exists(_options, "significant")) _o += $"sig={_options.significant};";
    if (variable_struct_exists(_options, "grouping")) _o += _options.grouping ? "group=1;" : "group=0;";
    if (variable_struct_exists(_options, "latin_digits")) _o += _options.latin_digits ? "latin=1;" : "latin=0;";
    if (variable_struct_exists(_options, "accounting")) _o += _options.accounting ? "acc=1;" : "acc=0;";
    if (variable_struct_exists(_options, "sign_display"))
    {
        var _s = _options.sign_display;
        _o += "sign=" + (_s == "except_zero" ? "exceptzero" : _s) + ";";
    }
    if (variable_struct_exists(_options, "currency_display"))
    {
        var _d = _options.currency_display;
        if (_d != "symbol") _o += "disp=" + _d + ";";
    }
    return _o;
}
/// A text the extension gave as items joined with "," (empty text: no items)
function __locale_list(_text) { return _text == "" ? [] : string_split(_text, ","); }
/// Items joined with the character 0x1F, as the extension takes lists
function __locale_join(_items)
{
    var _out = "", _sep = chr(0x1F);
    for (var _i = 0; _i < array_length(_items); _i++) _out += (_i > 0 ? _sep : "") + string(_items[_i]);
    return _out;
}

// ------------------------------------------------------------------------------------------------------------------ the device

/// The player's languages, best first: ["es-MX", "en-US"]
function locale_get_preferred_languages() { return __locale_list(__locale_preferred_languages()); }

/// The locales of the built-in CLDR data
function locale_get_available() { return __locale_list(__locale_available()); }

/// The best of the game's languages for the player. supported: the game's tags (["en", "es", "pt-BR"]); preferred: the player's
/// (by default locale_get_preferred_languages()); fallback: when nothing matches (by default the first supported).
/// locale_negotiate(["en", "es", "pt-BR"]) on a phone set to "es-MX" -> "es"
function locale_negotiate(_supported, _preferred = undefined, _fallback = undefined)
{
    if (!is_array(_supported) || array_length(_supported) == 0) return is_string(_fallback) ? _fallback : "";
    _preferred ??= locale_get_preferred_languages();
    _fallback ??= _supported[0];
    var _a = "", _b = "";
    for (var _i = 0; _i < array_length(_supported); _i++) _a += (_i > 0 ? "," : "") + _supported[_i];
    for (var _i = 0; _i < array_length(_preferred); _i++) _b += (_i > 0 ? "," : "") + _preferred[_i];
    return __locale_negotiate(_a, _b, _fallback);
}

// ------------------------------------------------------------------------------------------------------------------ plurals

/// The plural categories a language uses: ["one", "other"] for English, ["one", "few", "many", "other"] for Russian
function locale_plural_categories(_tag = "", _ordinal = false) { return __locale_list(__locale_plural_categories(_tag, _ordinal)); }

/// The right text for a number. forms: a struct with any of "zero", "one", "two", "few", "many", "other" and exact numbers as
/// "=0", "=1"...; "#" in the text becomes the number written in the language.
///     locale_plural_format(3, { one: "# apple", other: "# apples" }) -> "3 apples"
///     locale_plural_format(5, { one: "# яблоко", few: "# яблока", many: "# яблок", other: "# яблока" }, "ru") -> "5 яблок"
function locale_plural_format(_number, _forms, _tag = "", _options = undefined)
{
    // "other" is a GML keyword: GameMaker's HTML5 compiler (2024.14) gives a field written as other: an internal name of its own
    // that no lookup by name finds (and struct_foreach skips). So the forms are read with struct_foreach, and "other" falls back
    // to reading _forms.other directly
    var _pick = { want_exact: "=" + string(_number), want_cat: locale_plural(_number, _tag), exact_text: undefined, cat_text: undefined, other_text: undefined, unknown_text: undefined };
    struct_foreach(_forms, method(_pick, function(_name, _value)
    {
        if (_name == want_exact) exact_text = _value;
        if (_name == want_cat) cat_text = _value;
        if (_name == "other") other_text = _value;
        else if (_name != "zero" && _name != "one" && _name != "two" && _name != "few" && _name != "many" && string_char_at(_name, 1) != "=") unknown_text = _value;
    }));
    if (_pick.want_cat == "other" && _pick.cat_text == undefined) _pick.cat_text = _pick.other_text ?? _pick.unknown_text;
    var _text = _pick.exact_text ?? (_pick.cat_text ?? (_pick.other_text ?? _pick.unknown_text));
    if (_text == undefined)
    {
        // HTML5: struct_foreach does not list that field either, but reading it as .other compiles to the same internal name
        try { _text = _forms.other; } catch (_e) { _text = undefined; }
    }
    if (!is_string(_text)) return "";
    if (string_pos("#", _text) == 0) return _text;
    return string_replace_all(_text, "#", locale_format_number(_number, _options, _tag));
}

// ------------------------------------------------------------------------------------------------------------------ numbers

/// 1234567.891 -> "1,234,567.891" (en), "1.234.567,891" (de), "١٬٢٣٤٬٥٦٧٫٨٩١" (ar-EG)
function locale_format_number(_value, _options = undefined, _tag = "") { return __locale_format_number(_value, LocaleNumberStyle.Decimal, __locale_options(_options), _tag); }

/// 0.256 -> "26%" (en), "26 %" (de, fr). The value is a fraction: 1 is 100%
function locale_format_percent(_value, _options = undefined, _tag = "") { return __locale_format_number(_value, LocaleNumberStyle.Percent, __locale_options(_options), _tag); }

/// Money: (1234.5, "EUR") -> "€1,234.50" (en), "1.234,50 €" (de). currency "" = the region's own (locale_get_currency)
function locale_format_currency(_value, _currency = "", _options = undefined, _tag = "")
{
    if (_currency == "") _currency = locale_get_currency(_tag);
    return __locale_format_number(_value, LocaleNumberStyle.Currency, "cur=" + _currency + ";" + __locale_options(_options), _tag);
}

/// 1234 -> "1.2K" (en), "1234" (ja: 12345 -> "1.2万"); long: "1.2 thousand"
function locale_format_compact(_value, _long = false, _options = undefined, _tag = "")
{
    return __locale_format_number(_value, _long ? LocaleNumberStyle.CompactLong : LocaleNumberStyle.CompactShort, __locale_options(_options), _tag);
}

/// 12345 -> "1.235E4"
function locale_format_scientific(_value, _options = undefined, _tag = "") { return __locale_format_number(_value, LocaleNumberStyle.Scientific, __locale_options(_options), _tag); }

/// A number as the player types it: "1.234,5" -> 1234.5 (de), "٣٫٥" -> 3.5 (ar), "25 %" -> 0.25. NaN when there is none
function locale_parse_number(_text, _tag = "") { return __locale_parse_number(_text, _tag); }

/// The number symbols: { decimal, group, percent, plus, minus, exponential, per_mille, infinity_sign, nan_sign, time_separator,
/// digits (the ten digits the locale writes), numbering_system ("latn", "arab"...) }
function locale_get_symbols(_tag = "")
{
    var _j = __locale_symbols(_tag);
    if (_j == "") return undefined;
    return json_parse(_j);
}

// ------------------------------------------------------------------------------------------------------------------ dates

/// A GameMaker date (date_current_datetime()) in the locale's way: "Dec 25, 2026" (en, Medium), "25.12.2026" (de)
function locale_format_date(_datetime, _style = LocaleDateStyle.Medium, _tag = "") { return __locale_format_date(_datetime, _style, LocaleDateStyle.None, _tag); }
/// "2:05 PM" (en), "14:05" (de)
function locale_format_time(_datetime, _style = LocaleDateStyle.Short, _tag = "") { return __locale_format_date(_datetime, LocaleDateStyle.None, _style, _tag); }
/// "Dec 25, 2026, 2:05 PM"
function locale_format_datetime(_datetime, _date_style = LocaleDateStyle.Medium, _time_style = LocaleDateStyle.Short, _tag = "")
{
    return __locale_format_date(_datetime, _date_style, _time_style, _tag);
}
/// By the fields wanted, in the locale's own order: "yMMMd" -> "Dec 25, 2026" / "25 déc. 2026"; "MMMMd"; "EEEE"; "jm" (the
/// locale's 12 or 24 hours); "Hms"; "yM"
function locale_format_skeleton(_datetime, _skeleton, _tag = "") { return __locale_format_skeleton(_datetime, _skeleton, _tag); }

/// "in 3 days", "5 minutes ago". unit: "year", "quarter", "month", "week", "day", "hour", "minute", "second".
/// short: "3 hr. ago"; words: "yesterday" / "tomorrow" / "now" where the language has them
function locale_format_relative(_value, _unit, _short = false, _words = true, _tag = "")
{
    return __locale_format_relative(_value, _unit, (_short ? 1 : 0) + (_words ? 2 : 0), _tag);
}

/// How long ago a date was (or how far ahead), in the unit that fits: "3 minutes ago", "yesterday", "in 2 weeks"
function locale_format_time_ago(_datetime, _now = undefined, _short = false, _tag = "")
{
    _now ??= date_current_datetime();
    var _s = (_datetime - _now) * 86400; // seconds, negative in the past
    var _a = abs(_s), _value, _unit;
    if (_a < 60) { _value = _s; _unit = "second"; }
    else if (_a < 3600) { _value = _s / 60; _unit = "minute"; }
    else if (_a < 86400) { _value = _s / 3600; _unit = "hour"; }
    else if (_a < 7 * 86400) { _value = _s / 86400; _unit = "day"; }
    else if (_a < 30 * 86400) { _value = _s / (7 * 86400); _unit = "week"; }
    else if (_a < 365 * 86400) { _value = _s / (30.436875 * 86400); _unit = "month"; }
    else { _value = _s / (365.2425 * 86400); _unit = "year"; }
    _value = _value < 0 ? -round(-_value) : round(_value); // halves away from zero, the same on every platform
    if (_unit == "second" && abs(_value) < 1) _value = 0;
    return locale_format_relative(_value, _unit, _short, true, _tag);
}

// ------------------------------------------------------------------------------------------------------------------ lists

/// ["a", "b", "c"] -> "a, b, and c" (en), "a, b y c" (es). type: 0 and, 1 or, 2 units ("3 ft, 7 in"), 3 short and
function locale_format_list(_items, _type = 0, _tag = "") { return __locale_format_list(__locale_join(_items), _type, _tag); }

// ------------------------------------------------------------------------------------------------------------------ sorting

/// -1, 0 or 1 in the language's order: "ä" after "z" in Swedish, before it in German. numeric: "item 2" before "item 10"
function locale_compare(_a, _b, _strength = LocaleStrength.Tertiary, _numeric = false, _tag = "")
{
    return __locale_compare(string(_a), string(_b), _strength + (_numeric ? 4 : 0), _tag);
}

/// A new array with the texts in the language's order (the array given is not changed; equal texts keep their order)
function locale_sort(_items, _strength = LocaleStrength.Tertiary, _numeric = false, _tag = "")
{
    var _order = __locale_list(__locale_sort(__locale_join(_items), _strength + (_numeric ? 4 : 0), _tag));
    var _out = array_create(array_length(_order));
    for (var _i = 0; _i < array_length(_order); _i++) _out[_i] = _items[real(_order[_i])];
    return _out;
}

// ------------------------------------------------------------------------------------------------------------------ mixed text

/// The runs of a text in display order: { base: LocaleDirection, runs: [{ text, start, length, level }] } (level odd = right to left)
function locale_bidi_runs(_text, _base = LocaleDirection.Auto)
{
    var _j = __locale_bidi_runs(_text, _base);
    if (_j == "") return { base: LocaleDirection.LeftToRight, runs: [] };
    return json_parse(_j);
}

/// The text as draw_text must draw it (runs ordered, Arabic joined), kept for the next frames: drawing the same text again costs
/// nothing. base: LocaleDirection.Auto (from the first strong letter), LeftToRight or RightToLeft
function locale_bidi_cached(_text, _base = LocaleDirection.Auto)
{
    static _cache = {};
    static _count = 0;
    var _key = string(_base) + _text;
    var _v = _cache[$ _key];
    if (_v == undefined)
    {
        if (_count >= 512)
        {
            _cache = {};
            _count = 0;
        }
        _v = locale_bidi_visual(_text, _base, true);
        _cache[$ _key] = _v;
        _count++;
    }
    return _v;
}

/// draw_text for any text, Arabic and Hebrew mixed with English included. With fa_left alignment a right-to-left text is drawn
/// ending at x when right_align_rtl is true (as a right-to-left reader expects)
function locale_draw_text_bidi(_x, _y, _text, _base = LocaleDirection.Auto, _right_align_rtl = false)
{
    var _v = locale_bidi_cached(_text, _base);
    if (_right_align_rtl && draw_get_halign() == fa_left)
    {
        var _dir = _base == LocaleDirection.Auto ? locale_bidi_direction(_text) : _base;
        if (_dir == LocaleDirection.RightToLeft)
        {
            draw_set_halign(fa_right);
            draw_text(_x, _y, _v);
            draw_set_halign(fa_left);
            return;
        }
    }
    draw_text(_x, _y, _v);
}

/// A text broken into lines no wider than width (in the current font), each line ready for draw_text. Lines break between words,
/// in reading order, and each one is then ordered for display on its own
function locale_bidi_wrap(_text, _width, _base = LocaleDirection.Auto)
{
    if (_base == LocaleDirection.Auto) _base = locale_bidi_direction(_text);
    if (_base == LocaleDirection.Auto) _base = LocaleDirection.LeftToRight;
    var _out = [];
    var _paragraphs = string_split(_text, "\n");
    for (var _p = 0; _p < array_length(_paragraphs); _p++)
    {
        var _words = string_split(_paragraphs[_p], " ");
        var _line = "";
        for (var _w = 0; _w < array_length(_words); _w++)
        {
            var _try = _line == "" ? _words[_w] : _line + " " + _words[_w];
            if (_line != "" && string_width(locale_shape_arabic(_try)) > _width)
            {
                array_push(_out, locale_bidi_visual(_line, _base, true));
                _line = _words[_w];
            }
            else _line = _try;
        }
        array_push(_out, locale_bidi_visual(_line, _base, true));
    }
    return _out;
}
