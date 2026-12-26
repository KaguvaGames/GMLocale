// ##### extgen :: Auto-generated file do not edit!! #####

#pragma once
#include "core/GMExtUtils.h"

GMEXPORT char* __EXT_NATIVE__locale_get_version();
GMEXPORT double __EXT_NATIVE__locale_is_ready();
GMEXPORT double __EXT_NATIVE__locale_last_error_code();
GMEXPORT char* __EXT_NATIVE__locale_last_error();
GMEXPORT double __EXT_NATIVE__locale_set_source(double source);
GMEXPORT double __EXT_NATIVE__locale_get_source();
GMEXPORT char* __EXT_NATIVE__locale_get_backend();
GMEXPORT char* __EXT_NATIVE__locale_feature_source(char* kind);
GMEXPORT char* __EXT_NATIVE__locale_cldr_version();
GMEXPORT char* __EXT_NATIVE____locale_preferred_languages();
GMEXPORT char* __EXT_NATIVE__locale_get_device_locale();
GMEXPORT char* __EXT_NATIVE__locale_get_device_region();
GMEXPORT double __EXT_NATIVE__locale_set_current(char* tag);
GMEXPORT char* __EXT_NATIVE__locale_get_current();
GMEXPORT char* __EXT_NATIVE__locale_canonicalize(char* tag);
GMEXPORT char* __EXT_NATIVE__locale_maximize(char* tag);
GMEXPORT char* __EXT_NATIVE__locale_minimize(char* tag);
GMEXPORT char* __EXT_NATIVE____locale_negotiate(char* supported, char* preferred, char* fallback);
GMEXPORT char* __EXT_NATIVE__locale_get_display_name(char* tag, char* in_tag);
GMEXPORT double __EXT_NATIVE__locale_is_right_to_left(char* tag);
GMEXPORT double __EXT_NATIVE__locale_get_first_day_of_week(char* tag);
GMEXPORT double __EXT_NATIVE__locale_uses_24_hour(char* tag);
GMEXPORT char* __EXT_NATIVE__locale_get_measurement_system(char* tag);
GMEXPORT char* __EXT_NATIVE__locale_get_currency(char* tag);
GMEXPORT char* __EXT_NATIVE____locale_available();
GMEXPORT char* __EXT_NATIVE__locale_plural(double number, char* tag);
GMEXPORT char* __EXT_NATIVE__locale_plural_text(char* number, char* tag);
GMEXPORT char* __EXT_NATIVE__locale_plural_ordinal(double number, char* tag);
GMEXPORT char* __EXT_NATIVE____locale_plural_categories(char* tag, double ordinal);
GMEXPORT char* __EXT_NATIVE____locale_format_number(double value, double style, char* options, char* tag);
GMEXPORT double __EXT_NATIVE____locale_parse_number(char* text, char* tag);
GMEXPORT char* __EXT_NATIVE____locale_symbols(char* tag);
GMEXPORT char* __EXT_NATIVE__locale_get_currency_symbol(char* code, double display, char* tag);
GMEXPORT char* __EXT_NATIVE____locale_format_date(double datetime, double date_style, double time_style, char* tag);
GMEXPORT char* __EXT_NATIVE____locale_format_skeleton(double datetime, char* skeleton, char* tag);
GMEXPORT char* __EXT_NATIVE__locale_get_date_pattern(double date_style, double time_style, char* tag);
GMEXPORT char* __EXT_NATIVE__locale_get_month_name(double month, double width, char* tag);
GMEXPORT char* __EXT_NATIVE__locale_get_weekday_name(double day, double width, char* tag);
GMEXPORT char* __EXT_NATIVE____locale_format_relative(double value, char* unit, double flags, char* tag);
GMEXPORT char* __EXT_NATIVE____locale_format_list(char* items, double type, char* tag);
GMEXPORT double __EXT_NATIVE____locale_compare(char* a, char* b, double options, char* tag);
GMEXPORT char* __EXT_NATIVE____locale_sort(char* items, double options, char* tag);
GMEXPORT char* __EXT_NATIVE__locale_bidi_visual(char* text, double base_direction, double shape);
GMEXPORT char* __EXT_NATIVE____locale_bidi_runs(char* text, double base_direction);
GMEXPORT double __EXT_NATIVE__locale_bidi_direction(char* text);
GMEXPORT char* __EXT_NATIVE__locale_shape_arabic(char* text);

