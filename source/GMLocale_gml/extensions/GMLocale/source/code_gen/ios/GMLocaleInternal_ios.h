// ##### extgen :: Auto-generated file do not edit!! #####

#import <Foundation/Foundation.h>

@interface GMLocaleInternal : NSObject
- (char*)__EXT_NATIVE__locale_get_version;
- (double)__EXT_NATIVE__locale_is_ready;
- (double)__EXT_NATIVE__locale_last_error_code;
- (char*)__EXT_NATIVE__locale_last_error;
- (double)__EXT_NATIVE__locale_set_source:(double)source;
- (double)__EXT_NATIVE__locale_get_source;
- (char*)__EXT_NATIVE__locale_get_backend;
- (char*)__EXT_NATIVE__locale_feature_source:(char*)kind;
- (char*)__EXT_NATIVE__locale_cldr_version;
- (char*)__EXT_NATIVE____locale_preferred_languages;
- (char*)__EXT_NATIVE__locale_get_device_locale;
- (char*)__EXT_NATIVE__locale_get_device_region;
- (double)__EXT_NATIVE__locale_set_current:(char*)tag;
- (char*)__EXT_NATIVE__locale_get_current;
- (char*)__EXT_NATIVE__locale_canonicalize:(char*)tag;
- (char*)__EXT_NATIVE__locale_maximize:(char*)tag;
- (char*)__EXT_NATIVE__locale_minimize:(char*)tag;
- (char*)__EXT_NATIVE____locale_negotiate:(char*)supported arg1:(char*)preferred arg2:(char*)fallback;
- (char*)__EXT_NATIVE__locale_get_display_name:(char*)tag arg1:(char*)in_tag;
- (double)__EXT_NATIVE__locale_is_right_to_left:(char*)tag;
- (double)__EXT_NATIVE__locale_get_first_day_of_week:(char*)tag;
- (double)__EXT_NATIVE__locale_uses_24_hour:(char*)tag;
- (char*)__EXT_NATIVE__locale_get_measurement_system:(char*)tag;
- (char*)__EXT_NATIVE__locale_get_currency:(char*)tag;
- (char*)__EXT_NATIVE____locale_available;
- (char*)__EXT_NATIVE__locale_plural:(double)number arg1:(char*)tag;
- (char*)__EXT_NATIVE__locale_plural_text:(char*)number arg1:(char*)tag;
- (char*)__EXT_NATIVE__locale_plural_ordinal:(double)number arg1:(char*)tag;
- (char*)__EXT_NATIVE____locale_plural_categories:(char*)tag arg1:(double)ordinal;
- (char*)__EXT_NATIVE____locale_format_number:(double)value arg1:(double)style arg2:(char*)options arg3:(char*)tag;
- (double)__EXT_NATIVE____locale_parse_number:(char*)text arg1:(char*)tag;
- (char*)__EXT_NATIVE____locale_symbols:(char*)tag;
- (char*)__EXT_NATIVE__locale_get_currency_symbol:(char*)code arg1:(double)display arg2:(char*)tag;
- (char*)__EXT_NATIVE____locale_format_date:(double)datetime arg1:(double)date_style arg2:(double)time_style arg3:(char*)tag;
- (char*)__EXT_NATIVE____locale_format_skeleton:(double)datetime arg1:(char*)skeleton arg2:(char*)tag;
- (char*)__EXT_NATIVE__locale_get_date_pattern:(double)date_style arg1:(double)time_style arg2:(char*)tag;
- (char*)__EXT_NATIVE__locale_get_month_name:(double)month arg1:(double)width arg2:(char*)tag;
- (char*)__EXT_NATIVE__locale_get_weekday_name:(double)day arg1:(double)width arg2:(char*)tag;
- (char*)__EXT_NATIVE____locale_format_relative:(double)value arg1:(char*)unit arg2:(double)flags arg3:(char*)tag;
- (char*)__EXT_NATIVE____locale_format_list:(char*)items arg1:(double)type arg2:(char*)tag;
- (double)__EXT_NATIVE____locale_compare:(char*)a arg1:(char*)b arg2:(double)options arg3:(char*)tag;
- (char*)__EXT_NATIVE____locale_sort:(char*)items arg1:(double)options arg2:(char*)tag;
- (char*)__EXT_NATIVE__locale_bidi_visual:(char*)text arg1:(double)base_direction arg2:(double)shape;
- (char*)__EXT_NATIVE____locale_bidi_runs:(char*)text arg1:(double)base_direction;
- (double)__EXT_NATIVE__locale_bidi_direction:(char*)text;
- (char*)__EXT_NATIVE__locale_shape_arabic:(char*)text;
@end

