/**
 * @function_partial locale_get_version
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial locale_is_ready
 * @returns {Bool}
 * @function_end
 */

/**
 * @function_partial locale_last_error_code
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial locale_last_error
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial locale_set_source
 * @param {Real} source
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial locale_get_source
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial locale_get_backend
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial locale_feature_source
 * @param {String} kind
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial locale_cldr_version
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial __locale_preferred_languages
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial locale_get_device_locale
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial locale_get_device_region
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial locale_set_current
 * @param {String} tag
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial locale_get_current
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial locale_canonicalize
 * @param {String} tag
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial locale_maximize
 * @param {String} tag
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial locale_minimize
 * @param {String} tag
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial __locale_negotiate
 * @param {String} supported
 * @param {String} preferred
 * @param {String} fallback
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial locale_get_display_name
 * @param {String} tag
 * @param {String} in_tag
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial locale_is_right_to_left
 * @param {String} tag
 * @returns {Bool}
 * @function_end
 */

/**
 * @function_partial locale_get_first_day_of_week
 * @param {String} tag
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial locale_uses_24_hour
 * @param {String} tag
 * @returns {Bool}
 * @function_end
 */

/**
 * @function_partial locale_get_measurement_system
 * @param {String} tag
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial locale_get_currency
 * @param {String} tag
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial __locale_available
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial locale_plural
 * @param {Real} number
 * @param {String} tag
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial locale_plural_text
 * @param {String} number
 * @param {String} tag
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial locale_plural_ordinal
 * @param {Real} number
 * @param {String} tag
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial __locale_plural_categories
 * @param {String} tag
 * @param {Bool} ordinal
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial __locale_format_number
 * @param {Real} value
 * @param {Real} style
 * @param {String} options
 * @param {String} tag
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial __locale_parse_number
 * @param {String} text
 * @param {String} tag
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial __locale_symbols
 * @param {String} tag
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial locale_get_currency_symbol
 * @param {String} code
 * @param {Real} display
 * @param {String} tag
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial __locale_format_date
 * @param {Real} datetime
 * @param {Real} date_style
 * @param {Real} time_style
 * @param {String} tag
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial __locale_format_skeleton
 * @param {Real} datetime
 * @param {String} skeleton
 * @param {String} tag
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial locale_get_date_pattern
 * @param {Real} date_style
 * @param {Real} time_style
 * @param {String} tag
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial locale_get_month_name
 * @param {Real} month
 * @param {Real} width
 * @param {String} tag
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial locale_get_weekday_name
 * @param {Real} day
 * @param {Real} width
 * @param {String} tag
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial __locale_format_relative
 * @param {Real} value
 * @param {String} unit
 * @param {Real} flags
 * @param {String} tag
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial __locale_format_list
 * @param {String} items
 * @param {Real} type
 * @param {String} tag
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial __locale_compare
 * @param {String} a
 * @param {String} b
 * @param {Real} options
 * @param {String} tag
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial __locale_sort
 * @param {String} items
 * @param {Real} options
 * @param {String} tag
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial locale_bidi_visual
 * @param {String} text
 * @param {Real} base_direction
 * @param {Bool} shape
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial __locale_bidi_runs
 * @param {String} text
 * @param {Real} base_direction
 * @returns {String}
 * @function_end
 */

/**
 * @function_partial locale_bidi_direction
 * @param {String} text
 * @returns {Real}
 * @function_end
 */

/**
 * @function_partial locale_shape_arabic
 * @param {String} text
 * @returns {String}
 * @function_end
 */

/**
 * @enum_partial LocaleError
 * @member Ok
 * @member InvalidArgument
 * @member NotReady
 * @member Failed
 * @enum_end
 */

/**
 * @enum_partial LocaleSource
 * @member System
 * @member Cldr
 * @enum_end
 */

/**
 * @enum_partial LocaleNumberStyle
 * @member Decimal
 * @member Percent
 * @member Currency
 * @member CompactShort
 * @member CompactLong
 * @member Scientific
 * @enum_end
 */

/**
 * @enum_partial LocaleDateStyle
 * @member None
 * @member Full
 * @member Long
 * @member Medium
 * @member Short
 * @enum_end
 */

/**
 * @enum_partial LocaleStrength
 * @member Primary
 * @member Secondary
 * @member Tertiary
 * @enum_end
 */

/**
 * @enum_partial LocaleDirection
 * @member Auto
 * @member LeftToRight
 * @member RightToLeft
 * @enum_end
 */

