package com.gamemaker.ExtensionCore.ExtBridge;
import java.lang.String;
import java.nio.ByteBuffer;
import ${YYAndroidPackageName}.GMExtUtils;

public final class GMLocaleBridge {
    static {
        // this is the extension lib name
        System.loadLibrary("GMLocale");
        nativeRegister();
    }
    // this registers the native functions on the C++ layer
    private static native void nativeRegister();

    public static String __EXT_JAVA__GetExtensionOption(String extName, String optName)
    {
        return GMExtUtils.GetExtensionOption(extName, optName);
    }

    public static native String __EXT_JNI__locale_get_version();
    public static native double __EXT_JNI__locale_is_ready();
    public static native double __EXT_JNI__locale_last_error_code();
    public static native String __EXT_JNI__locale_last_error();
    public static native double __EXT_JNI__locale_set_source(double source);
    public static native double __EXT_JNI__locale_get_source();
    public static native String __EXT_JNI__locale_get_backend();
    public static native String __EXT_JNI__locale_feature_source(String kind);
    public static native String __EXT_JNI__locale_cldr_version();
    public static native String __EXT_JNI____locale_preferred_languages();
    public static native String __EXT_JNI__locale_get_device_locale();
    public static native String __EXT_JNI__locale_get_device_region();
    public static native double __EXT_JNI__locale_set_current(String tag);
    public static native String __EXT_JNI__locale_get_current();
    public static native String __EXT_JNI__locale_canonicalize(String tag);
    public static native String __EXT_JNI__locale_maximize(String tag);
    public static native String __EXT_JNI__locale_minimize(String tag);
    public static native String __EXT_JNI____locale_negotiate(String supported, String preferred, String fallback);
    public static native String __EXT_JNI__locale_get_display_name(String tag, String in_tag);
    public static native double __EXT_JNI__locale_is_right_to_left(String tag);
    public static native double __EXT_JNI__locale_get_first_day_of_week(String tag);
    public static native double __EXT_JNI__locale_uses_24_hour(String tag);
    public static native String __EXT_JNI__locale_get_measurement_system(String tag);
    public static native String __EXT_JNI__locale_get_currency(String tag);
    public static native String __EXT_JNI____locale_available();
    public static native String __EXT_JNI__locale_plural(double number, String tag);
    public static native String __EXT_JNI__locale_plural_text(String number, String tag);
    public static native String __EXT_JNI__locale_plural_ordinal(double number, String tag);
    public static native String __EXT_JNI____locale_plural_categories(String tag, double ordinal);
    public static native String __EXT_JNI____locale_format_number(double value, double style, String options, String tag);
    public static native double __EXT_JNI____locale_parse_number(String text, String tag);
    public static native String __EXT_JNI____locale_symbols(String tag);
    public static native String __EXT_JNI__locale_get_currency_symbol(String code, double display, String tag);
    public static native String __EXT_JNI____locale_format_date(double datetime, double date_style, double time_style, String tag);
    public static native String __EXT_JNI____locale_format_skeleton(double datetime, String skeleton, String tag);
    public static native String __EXT_JNI__locale_get_date_pattern(double date_style, double time_style, String tag);
    public static native String __EXT_JNI__locale_get_month_name(double month, double width, String tag);
    public static native String __EXT_JNI__locale_get_weekday_name(double day, double width, String tag);
    public static native String __EXT_JNI____locale_format_relative(double value, String unit, double flags, String tag);
    public static native String __EXT_JNI____locale_format_list(String items, double type, String tag);
    public static native double __EXT_JNI____locale_compare(String a, String b, double options, String tag);
    public static native String __EXT_JNI____locale_sort(String items, double options, String tag);
    public static native String __EXT_JNI__locale_bidi_visual(String text, double base_direction, double shape);
    public static native String __EXT_JNI____locale_bidi_runs(String text, double base_direction);
    public static native double __EXT_JNI__locale_bidi_direction(String text);
    public static native String __EXT_JNI__locale_shape_arabic(String text);
}