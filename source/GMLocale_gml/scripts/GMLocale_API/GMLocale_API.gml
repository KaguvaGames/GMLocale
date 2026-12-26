// ##### extgen :: Auto-generated file do not edit!! #####

// #####################################################################
// # Macros
// #####################################################################

// #####################################################################
// # Enums
// #####################################################################

enum LocaleError
{
    Ok = 0,
    InvalidArgument = -1,
    NotReady = -2,
    Failed = -3
}

enum LocaleSource
{
    System = 0,
    Cldr = 1
}

enum LocaleNumberStyle
{
    Decimal = 0,
    Percent = 1,
    Currency = 2,
    CompactShort = 3,
    CompactLong = 4,
    Scientific = 5
}

enum LocaleDateStyle
{
    None = -1,
    Full = 0,
    Long = 1,
    Medium = 2,
    Short = 3
}

enum LocaleStrength
{
    Primary = 0,
    Secondary = 1,
    Tertiary = 2
}

enum LocaleDirection
{
    Auto = 0,
    LeftToRight = 1,
    RightToLeft = 2
}

// #####################################################################
// # Constructors
// #####################################################################

// #####################################################################
// # Codecs
// #####################################################################

// #####################################################################
// # Functions
// #####################################################################

// Skipping function locale_get_version (no wrapper is required)


// Skipping function locale_is_ready (no wrapper is required)


// Skipping function locale_last_error_code (no wrapper is required)


// Skipping function locale_last_error (no wrapper is required)


// Skipping function locale_set_source (no wrapper is required)


// Skipping function locale_get_source (no wrapper is required)


// Skipping function locale_get_backend (no wrapper is required)


// Skipping function locale_feature_source (no wrapper is required)


// Skipping function locale_cldr_version (no wrapper is required)


// Skipping function __locale_preferred_languages (no wrapper is required)


// Skipping function locale_get_device_locale (no wrapper is required)


// Skipping function locale_get_device_region (no wrapper is required)


// Skipping function locale_set_current (no wrapper is required)


// Skipping function locale_get_current (no wrapper is required)


// Skipping function locale_canonicalize (no wrapper is required)


// Skipping function locale_maximize (no wrapper is required)


// Skipping function locale_minimize (no wrapper is required)


// Skipping function __locale_negotiate (no wrapper is required)


// Skipping function locale_get_display_name (no wrapper is required)


// Skipping function locale_is_right_to_left (no wrapper is required)


// Skipping function locale_get_first_day_of_week (no wrapper is required)


// Skipping function locale_uses_24_hour (no wrapper is required)


// Skipping function locale_get_measurement_system (no wrapper is required)


// Skipping function locale_get_currency (no wrapper is required)


// Skipping function __locale_available (no wrapper is required)


// Skipping function locale_plural (no wrapper is required)


// Skipping function locale_plural_text (no wrapper is required)


// Skipping function locale_plural_ordinal (no wrapper is required)


// Skipping function __locale_plural_categories (no wrapper is required)


// Skipping function __locale_format_number (no wrapper is required)


// Skipping function __locale_parse_number (no wrapper is required)


// Skipping function __locale_symbols (no wrapper is required)


// Skipping function locale_get_currency_symbol (no wrapper is required)


// Skipping function __locale_format_date (no wrapper is required)


// Skipping function __locale_format_skeleton (no wrapper is required)


// Skipping function locale_get_date_pattern (no wrapper is required)


// Skipping function locale_get_month_name (no wrapper is required)


// Skipping function locale_get_weekday_name (no wrapper is required)


// Skipping function __locale_format_relative (no wrapper is required)


// Skipping function __locale_format_list (no wrapper is required)


// Skipping function __locale_compare (no wrapper is required)


// Skipping function __locale_sort (no wrapper is required)


// Skipping function locale_bidi_visual (no wrapper is required)


// Skipping function __locale_bidi_runs (no wrapper is required)


// Skipping function locale_bidi_direction (no wrapper is required)


// Skipping function locale_shape_arabic (no wrapper is required)


/// @ignore
function __GMLocale_get_decoders()
{
    static __decoders__ = [];
    return __decoders__;
}
/// @ignore
function __GMLocale_is_available()
{
    static __available__ = extension_exists("GMLocale");
    return __available__;
}
// #####################################################################
// # Exports
// #####################################################################

#export LocaleError, LocaleSource, LocaleNumberStyle, LocaleDateStyle, LocaleStrength, LocaleDirection
