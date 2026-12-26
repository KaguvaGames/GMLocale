package ${YYAndroidPackageName};
import static com.gamemaker.ExtensionCore.ExtBridge.GMLocaleBridge.*;
import java.lang.String;
import java.nio.ByteBuffer;

public class GMLocaleInternal extends RunnerSocial {
    public String __EXT_NATIVE__locale_get_version()
    {
        return __EXT_JNI__locale_get_version();
    }
    public double __EXT_NATIVE__locale_is_ready()
    {
        return __EXT_JNI__locale_is_ready();
    }
    public double __EXT_NATIVE__locale_last_error_code()
    {
        return __EXT_JNI__locale_last_error_code();
    }
    public String __EXT_NATIVE__locale_last_error()
    {
        return __EXT_JNI__locale_last_error();
    }
    public double __EXT_NATIVE__locale_set_source(double source)
    {
        return __EXT_JNI__locale_set_source(source);
    }
    public double __EXT_NATIVE__locale_get_source()
    {
        return __EXT_JNI__locale_get_source();
    }
    public String __EXT_NATIVE__locale_get_backend()
    {
        return __EXT_JNI__locale_get_backend();
    }
    public String __EXT_NATIVE__locale_feature_source(String kind)
    {
        return __EXT_JNI__locale_feature_source(kind);
    }
    public String __EXT_NATIVE__locale_cldr_version()
    {
        return __EXT_JNI__locale_cldr_version();
    }
    public String __EXT_NATIVE____locale_preferred_languages()
    {
        return __EXT_JNI____locale_preferred_languages();
    }
    public String __EXT_NATIVE__locale_get_device_locale()
    {
        return __EXT_JNI__locale_get_device_locale();
    }
    public String __EXT_NATIVE__locale_get_device_region()
    {
        return __EXT_JNI__locale_get_device_region();
    }
    public double __EXT_NATIVE__locale_set_current(String tag)
    {
        return __EXT_JNI__locale_set_current(tag);
    }
    public String __EXT_NATIVE__locale_get_current()
    {
        return __EXT_JNI__locale_get_current();
    }
    public String __EXT_NATIVE__locale_canonicalize(String tag)
    {
        return __EXT_JNI__locale_canonicalize(tag);
    }
    public String __EXT_NATIVE__locale_maximize(String tag)
    {
        return __EXT_JNI__locale_maximize(tag);
    }
    public String __EXT_NATIVE__locale_minimize(String tag)
    {
        return __EXT_JNI__locale_minimize(tag);
    }
    public String __EXT_NATIVE____locale_negotiate(String supported, String preferred, String fallback)
    {
        return __EXT_JNI____locale_negotiate(supported, preferred, fallback);
    }
    public String __EXT_NATIVE__locale_get_display_name(String tag, String in_tag)
    {
        return __EXT_JNI__locale_get_display_name(tag, in_tag);
    }
    public double __EXT_NATIVE__locale_is_right_to_left(String tag)
    {
        return __EXT_JNI__locale_is_right_to_left(tag);
    }
    public double __EXT_NATIVE__locale_get_first_day_of_week(String tag)
    {
        return __EXT_JNI__locale_get_first_day_of_week(tag);
    }
    public double __EXT_NATIVE__locale_uses_24_hour(String tag)
    {
        return __EXT_JNI__locale_uses_24_hour(tag);
    }
    public String __EXT_NATIVE__locale_get_measurement_system(String tag)
    {
        return __EXT_JNI__locale_get_measurement_system(tag);
    }
    public String __EXT_NATIVE__locale_get_currency(String tag)
    {
        return __EXT_JNI__locale_get_currency(tag);
    }
    public String __EXT_NATIVE____locale_available()
    {
        return __EXT_JNI____locale_available();
    }
    public String __EXT_NATIVE__locale_plural(double number, String tag)
    {
        return __EXT_JNI__locale_plural(number, tag);
    }
    public String __EXT_NATIVE__locale_plural_text(String number, String tag)
    {
        return __EXT_JNI__locale_plural_text(number, tag);
    }
    public String __EXT_NATIVE__locale_plural_ordinal(double number, String tag)
    {
        return __EXT_JNI__locale_plural_ordinal(number, tag);
    }
    public String __EXT_NATIVE____locale_plural_categories(String tag, double ordinal)
    {
        return __EXT_JNI____locale_plural_categories(tag, ordinal);
    }
    public String __EXT_NATIVE____locale_format_number(double value, double style, String options, String tag)
    {
        return __EXT_JNI____locale_format_number(value, style, options, tag);
    }
    public double __EXT_NATIVE____locale_parse_number(String text, String tag)
    {
        return __EXT_JNI____locale_parse_number(text, tag);
    }
    public String __EXT_NATIVE____locale_symbols(String tag)
    {
        return __EXT_JNI____locale_symbols(tag);
    }
    public String __EXT_NATIVE__locale_get_currency_symbol(String code, double display, String tag)
    {
        return __EXT_JNI__locale_get_currency_symbol(code, display, tag);
    }
    public String __EXT_NATIVE____locale_format_date(double datetime, double date_style, double time_style, String tag)
    {
        return __EXT_JNI____locale_format_date(datetime, date_style, time_style, tag);
    }
    public String __EXT_NATIVE____locale_format_skeleton(double datetime, String skeleton, String tag)
    {
        return __EXT_JNI____locale_format_skeleton(datetime, skeleton, tag);
    }
    public String __EXT_NATIVE__locale_get_date_pattern(double date_style, double time_style, String tag)
    {
        return __EXT_JNI__locale_get_date_pattern(date_style, time_style, tag);
    }
    public String __EXT_NATIVE__locale_get_month_name(double month, double width, String tag)
    {
        return __EXT_JNI__locale_get_month_name(month, width, tag);
    }
    public String __EXT_NATIVE__locale_get_weekday_name(double day, double width, String tag)
    {
        return __EXT_JNI__locale_get_weekday_name(day, width, tag);
    }
    public String __EXT_NATIVE____locale_format_relative(double value, String unit, double flags, String tag)
    {
        return __EXT_JNI____locale_format_relative(value, unit, flags, tag);
    }
    public String __EXT_NATIVE____locale_format_list(String items, double type, String tag)
    {
        return __EXT_JNI____locale_format_list(items, type, tag);
    }
    public double __EXT_NATIVE____locale_compare(String a, String b, double options, String tag)
    {
        return __EXT_JNI____locale_compare(a, b, options, tag);
    }
    public String __EXT_NATIVE____locale_sort(String items, double options, String tag)
    {
        return __EXT_JNI____locale_sort(items, options, tag);
    }
    public String __EXT_NATIVE__locale_bidi_visual(String text, double base_direction, double shape)
    {
        return __EXT_JNI__locale_bidi_visual(text, base_direction, shape);
    }
    public String __EXT_NATIVE____locale_bidi_runs(String text, double base_direction)
    {
        return __EXT_JNI____locale_bidi_runs(text, base_direction);
    }
    public double __EXT_NATIVE__locale_bidi_direction(String text)
    {
        return __EXT_JNI__locale_bidi_direction(text);
    }
    public String __EXT_NATIVE__locale_shape_arabic(String text)
    {
        return __EXT_JNI__locale_shape_arabic(text);
    }
}