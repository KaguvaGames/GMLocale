// ##### extgen :: Auto-generated file do not edit!! #####

#pragma once
#include <cstdint>
#include <string_view>
#include <vector>
#include <array>
#include <optional>
#include "core/GMExtWire.h"

namespace gm_consts
{
}


namespace gm_enums
{
    enum class LocaleError : std::int32_t
    {
        Ok = 0,
        InvalidArgument = -1,
        NotReady = -2,
        Failed = -3
    };

    enum class LocaleSource : std::int32_t
    {
        System = 0,
        Cldr = 1
    };

    enum class LocaleNumberStyle : std::int32_t
    {
        Decimal = 0,
        Percent = 1,
        Currency = 2,
        CompactShort = 3,
        CompactLong = 4,
        Scientific = 5
    };

    enum class LocaleDateStyle : std::int32_t
    {
        None = -1,
        Full = 0,
        Long = 1,
        Medium = 2,
        Short = 3
    };

    enum class LocaleStrength : std::int32_t
    {
        Primary = 0,
        Secondary = 1,
        Tertiary = 2
    };

    enum class LocaleDirection : std::int32_t
    {
        Auto = 0,
        LeftToRight = 1,
        RightToLeft = 2
    };

}


namespace gm_structs
{

}

namespace gm::wire::codec
{
}

namespace gm::wire::details
{
}

std::string locale_get_version();
bool locale_is_ready();
std::int32_t locale_last_error_code();
std::string locale_last_error();
std::int32_t locale_set_source(std::int32_t source);
std::int32_t locale_get_source();
std::string locale_get_backend();
std::string locale_feature_source(std::string_view kind);
std::string locale_cldr_version();
std::string __locale_preferred_languages();
std::string locale_get_device_locale();
std::string locale_get_device_region();
std::int32_t locale_set_current(std::string_view tag);
std::string locale_get_current();
std::string locale_canonicalize(std::string_view tag);
std::string locale_maximize(std::string_view tag);
std::string locale_minimize(std::string_view tag);
std::string __locale_negotiate(std::string_view supported, std::string_view preferred, std::string_view fallback);
std::string locale_get_display_name(std::string_view tag, std::string_view in_tag);
bool locale_is_right_to_left(std::string_view tag);
std::int32_t locale_get_first_day_of_week(std::string_view tag);
bool locale_uses_24_hour(std::string_view tag);
std::string locale_get_measurement_system(std::string_view tag);
std::string locale_get_currency(std::string_view tag);
std::string __locale_available();
std::string locale_plural(double number, std::string_view tag);
std::string locale_plural_text(std::string_view number, std::string_view tag);
std::string locale_plural_ordinal(double number, std::string_view tag);
std::string __locale_plural_categories(std::string_view tag, bool ordinal);
std::string __locale_format_number(double value, std::int32_t style, std::string_view options, std::string_view tag);
double __locale_parse_number(std::string_view text, std::string_view tag);
std::string __locale_symbols(std::string_view tag);
std::string locale_get_currency_symbol(std::string_view code, std::int32_t display, std::string_view tag);
std::string __locale_format_date(double datetime, std::int32_t date_style, std::int32_t time_style, std::string_view tag);
std::string __locale_format_skeleton(double datetime, std::string_view skeleton, std::string_view tag);
std::string locale_get_date_pattern(std::int32_t date_style, std::int32_t time_style, std::string_view tag);
std::string locale_get_month_name(std::int32_t month, std::int32_t width, std::string_view tag);
std::string locale_get_weekday_name(std::int32_t day, std::int32_t width, std::string_view tag);
std::string __locale_format_relative(double value, std::string_view unit, std::int32_t flags, std::string_view tag);
std::string __locale_format_list(std::string_view items, std::int32_t type, std::string_view tag);
std::int32_t __locale_compare(std::string_view a, std::string_view b, std::int32_t options, std::string_view tag);
std::string __locale_sort(std::string_view items, std::int32_t options, std::string_view tag);
std::string locale_bidi_visual(std::string_view text, std::int32_t base_direction, bool shape);
std::string __locale_bidi_runs(std::string_view text, std::int32_t base_direction);
std::int32_t locale_bidi_direction(std::string_view text);
std::string locale_shape_arabic(std::string_view text);
