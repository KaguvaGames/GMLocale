// ##### extgen :: Auto-generated file do not edit!! #####

#include "GMLocaleInternal_native.h"
#include "GMLocaleInternal_exports.h"

using namespace gm_structs;
using namespace gm::wire::codec;

GMEXPORT char* __EXT_NATIVE__locale_get_version()
{
    static std::string __result;
    __result = locale_get_version();
    return (char*)__result.c_str();
}

GMEXPORT double __EXT_NATIVE__locale_is_ready()
{
    auto&& __result = locale_is_ready();
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__locale_last_error_code()
{
    auto&& __result = locale_last_error_code();
    return static_cast<double>(__result);
}

GMEXPORT char* __EXT_NATIVE__locale_last_error()
{
    static std::string __result;
    __result = locale_last_error();
    return (char*)__result.c_str();
}

GMEXPORT double __EXT_NATIVE__locale_set_source(double source)
{
    auto&& __result = locale_set_source(static_cast<std::int32_t>(source));
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__locale_get_source()
{
    auto&& __result = locale_get_source();
    return static_cast<double>(__result);
}

GMEXPORT char* __EXT_NATIVE__locale_get_backend()
{
    static std::string __result;
    __result = locale_get_backend();
    return (char*)__result.c_str();
}

GMEXPORT char* __EXT_NATIVE__locale_feature_source(char* kind)
{
    static std::string __result;
    __result = locale_feature_source(kind);
    return (char*)__result.c_str();
}

GMEXPORT char* __EXT_NATIVE__locale_cldr_version()
{
    static std::string __result;
    __result = locale_cldr_version();
    return (char*)__result.c_str();
}

GMEXPORT char* __EXT_NATIVE____locale_preferred_languages()
{
    static std::string __result;
    __result = __locale_preferred_languages();
    return (char*)__result.c_str();
}

GMEXPORT char* __EXT_NATIVE__locale_get_device_locale()
{
    static std::string __result;
    __result = locale_get_device_locale();
    return (char*)__result.c_str();
}

GMEXPORT char* __EXT_NATIVE__locale_get_device_region()
{
    static std::string __result;
    __result = locale_get_device_region();
    return (char*)__result.c_str();
}

GMEXPORT double __EXT_NATIVE__locale_set_current(char* tag)
{
    auto&& __result = locale_set_current(tag);
    return static_cast<double>(__result);
}

GMEXPORT char* __EXT_NATIVE__locale_get_current()
{
    static std::string __result;
    __result = locale_get_current();
    return (char*)__result.c_str();
}

GMEXPORT char* __EXT_NATIVE__locale_canonicalize(char* tag)
{
    static std::string __result;
    __result = locale_canonicalize(tag);
    return (char*)__result.c_str();
}

GMEXPORT char* __EXT_NATIVE__locale_maximize(char* tag)
{
    static std::string __result;
    __result = locale_maximize(tag);
    return (char*)__result.c_str();
}

GMEXPORT char* __EXT_NATIVE__locale_minimize(char* tag)
{
    static std::string __result;
    __result = locale_minimize(tag);
    return (char*)__result.c_str();
}

GMEXPORT char* __EXT_NATIVE____locale_negotiate(char* supported, char* preferred, char* fallback)
{
    static std::string __result;
    __result = __locale_negotiate(supported, preferred, fallback);
    return (char*)__result.c_str();
}

GMEXPORT char* __EXT_NATIVE__locale_get_display_name(char* tag, char* in_tag)
{
    static std::string __result;
    __result = locale_get_display_name(tag, in_tag);
    return (char*)__result.c_str();
}

GMEXPORT double __EXT_NATIVE__locale_is_right_to_left(char* tag)
{
    auto&& __result = locale_is_right_to_left(tag);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__locale_get_first_day_of_week(char* tag)
{
    auto&& __result = locale_get_first_day_of_week(tag);
    return static_cast<double>(__result);
}

GMEXPORT double __EXT_NATIVE__locale_uses_24_hour(char* tag)
{
    auto&& __result = locale_uses_24_hour(tag);
    return static_cast<double>(__result);
}

GMEXPORT char* __EXT_NATIVE__locale_get_measurement_system(char* tag)
{
    static std::string __result;
    __result = locale_get_measurement_system(tag);
    return (char*)__result.c_str();
}

GMEXPORT char* __EXT_NATIVE__locale_get_currency(char* tag)
{
    static std::string __result;
    __result = locale_get_currency(tag);
    return (char*)__result.c_str();
}

GMEXPORT char* __EXT_NATIVE____locale_available()
{
    static std::string __result;
    __result = __locale_available();
    return (char*)__result.c_str();
}

GMEXPORT char* __EXT_NATIVE__locale_plural(double number, char* tag)
{
    static std::string __result;
    __result = locale_plural(static_cast<double>(number), tag);
    return (char*)__result.c_str();
}

GMEXPORT char* __EXT_NATIVE__locale_plural_text(char* number, char* tag)
{
    static std::string __result;
    __result = locale_plural_text(number, tag);
    return (char*)__result.c_str();
}

GMEXPORT char* __EXT_NATIVE__locale_plural_ordinal(double number, char* tag)
{
    static std::string __result;
    __result = locale_plural_ordinal(static_cast<double>(number), tag);
    return (char*)__result.c_str();
}

GMEXPORT char* __EXT_NATIVE____locale_plural_categories(char* tag, double ordinal)
{
    static std::string __result;
    __result = __locale_plural_categories(tag, static_cast<bool>(ordinal));
    return (char*)__result.c_str();
}

GMEXPORT char* __EXT_NATIVE____locale_format_number(double value, double style, char* options, char* tag)
{
    static std::string __result;
    __result = __locale_format_number(static_cast<double>(value), static_cast<std::int32_t>(style), options, tag);
    return (char*)__result.c_str();
}

GMEXPORT double __EXT_NATIVE____locale_parse_number(char* text, char* tag)
{
    auto&& __result = __locale_parse_number(text, tag);
    return static_cast<double>(__result);
}

GMEXPORT char* __EXT_NATIVE____locale_symbols(char* tag)
{
    static std::string __result;
    __result = __locale_symbols(tag);
    return (char*)__result.c_str();
}

GMEXPORT char* __EXT_NATIVE__locale_get_currency_symbol(char* code, double display, char* tag)
{
    static std::string __result;
    __result = locale_get_currency_symbol(code, static_cast<std::int32_t>(display), tag);
    return (char*)__result.c_str();
}

GMEXPORT char* __EXT_NATIVE____locale_format_date(double datetime, double date_style, double time_style, char* tag)
{
    static std::string __result;
    __result = __locale_format_date(static_cast<double>(datetime), static_cast<std::int32_t>(date_style), static_cast<std::int32_t>(time_style), tag);
    return (char*)__result.c_str();
}

GMEXPORT char* __EXT_NATIVE____locale_format_skeleton(double datetime, char* skeleton, char* tag)
{
    static std::string __result;
    __result = __locale_format_skeleton(static_cast<double>(datetime), skeleton, tag);
    return (char*)__result.c_str();
}

GMEXPORT char* __EXT_NATIVE__locale_get_date_pattern(double date_style, double time_style, char* tag)
{
    static std::string __result;
    __result = locale_get_date_pattern(static_cast<std::int32_t>(date_style), static_cast<std::int32_t>(time_style), tag);
    return (char*)__result.c_str();
}

GMEXPORT char* __EXT_NATIVE__locale_get_month_name(double month, double width, char* tag)
{
    static std::string __result;
    __result = locale_get_month_name(static_cast<std::int32_t>(month), static_cast<std::int32_t>(width), tag);
    return (char*)__result.c_str();
}

GMEXPORT char* __EXT_NATIVE__locale_get_weekday_name(double day, double width, char* tag)
{
    static std::string __result;
    __result = locale_get_weekday_name(static_cast<std::int32_t>(day), static_cast<std::int32_t>(width), tag);
    return (char*)__result.c_str();
}

GMEXPORT char* __EXT_NATIVE____locale_format_relative(double value, char* unit, double flags, char* tag)
{
    static std::string __result;
    __result = __locale_format_relative(static_cast<double>(value), unit, static_cast<std::int32_t>(flags), tag);
    return (char*)__result.c_str();
}

GMEXPORT char* __EXT_NATIVE____locale_format_list(char* items, double type, char* tag)
{
    static std::string __result;
    __result = __locale_format_list(items, static_cast<std::int32_t>(type), tag);
    return (char*)__result.c_str();
}

GMEXPORT double __EXT_NATIVE____locale_compare(char* a, char* b, double options, char* tag)
{
    auto&& __result = __locale_compare(a, b, static_cast<std::int32_t>(options), tag);
    return static_cast<double>(__result);
}

GMEXPORT char* __EXT_NATIVE____locale_sort(char* items, double options, char* tag)
{
    static std::string __result;
    __result = __locale_sort(items, static_cast<std::int32_t>(options), tag);
    return (char*)__result.c_str();
}

GMEXPORT char* __EXT_NATIVE__locale_bidi_visual(char* text, double base_direction, double shape)
{
    static std::string __result;
    __result = locale_bidi_visual(text, static_cast<std::int32_t>(base_direction), static_cast<bool>(shape));
    return (char*)__result.c_str();
}

GMEXPORT char* __EXT_NATIVE____locale_bidi_runs(char* text, double base_direction)
{
    static std::string __result;
    __result = __locale_bidi_runs(text, static_cast<std::int32_t>(base_direction));
    return (char*)__result.c_str();
}

GMEXPORT double __EXT_NATIVE__locale_bidi_direction(char* text)
{
    auto&& __result = locale_bidi_direction(text);
    return static_cast<double>(__result);
}

GMEXPORT char* __EXT_NATIVE__locale_shape_arabic(char* text)
{
    static std::string __result;
    __result = locale_shape_arabic(text);
    return (char*)__result.c_str();
}

