// ##### extgen :: Auto-generated file do not edit!! #####

#import "GMLocaleInternal_ios.h"
#import "native/GMLocaleInternal_exports.h"
#import <objc/runtime.h>


extern "C" const char* extOptGetString(char* _ext, char* _opt);

// Adapter: matches const signature expected by the C++ API
static const char* ExtOptGetString(const char* ext, const char* opt)
{
    return extOptGetString(const_cast<char*>(ext), const_cast<char*>(opt));
}

static BOOL GMIsSubclassOf(Class cls, Class base)
{
    for (Class c = cls; c != Nil; c = class_getSuperclass(c)) {
        if (c == base) return YES;
    }
    return NO;
}

static void GMInjectSelectorsIntoSubclass(Class subclass, Class base)
{
    // Build set of methods already defined on subclass
    unsigned subCount = 0;
    Method *subList = class_copyMethodList(subclass, &subCount);

    CFMutableSetRef owned = CFSetCreateMutable(kCFAllocatorDefault, 0, NULL);
    for (unsigned i = 0; i < subCount; ++i) {
        CFSetAddValue(owned, method_getName(subList[i]));
    }

    // Walk base class methods
    unsigned baseCount = 0;
    Method *baseList = class_copyMethodList(base, &baseCount);

    for (unsigned i = 0; i < baseCount; ++i) {
        SEL sel = method_getName(baseList[i]);
        const char *name = sel_getName(sel);

        // Only inject extension selectors (methods prefixed with __EXT_NATIVE__)
        if (!name || strncmp(name, "__EXT_NATIVE__", 13) != 0) continue;

        // Add only if subclass doesn't already have it
        if (!CFSetContainsValue(owned, sel)) {
            IMP imp = method_getImplementation(baseList[i]);
            const char *types = method_getTypeEncoding(baseList[i]);
            if (class_addMethod(subclass, sel, imp, types)) {
                CFSetAddValue(owned, sel);
            }
        }
    }

    if (subList) free(subList);
    if (baseList) free(baseList);
    if (owned) CFRelease(owned);
}

@implementation GMLocaleInternal

+ (void)load
{
    // Find all loaded classes
    int num = objc_getClassList(NULL, 0);
    if (num <= 0) return;

    Class *classes = (Class *)malloc(sizeof(Class) * (unsigned)num);
    num = objc_getClassList(classes, num);

    Class base = [GMLocaleInternal class];

    for (int i = 0; i < num; ++i) {
        Class cls = classes[i];
        if (cls == base) continue;

        // We only care about direct or indirect subclasses
        if (GMIsSubclassOf(cls, base)) {
            GMInjectSelectorsIntoSubclass(cls, base);
        }
    }

    free(classes);

    gm::details::GMRTRunnerInterface ri{};
    ri.ExtOptGetString = &ExtOptGetString;
    GMExtensionInitialise(&ri, sizeof(ri));
}

- (char*)__EXT_NATIVE__locale_get_version
{
    return __EXT_NATIVE__locale_get_version();
}
- (double)__EXT_NATIVE__locale_is_ready
{
    return __EXT_NATIVE__locale_is_ready();
}
- (double)__EXT_NATIVE__locale_last_error_code
{
    return __EXT_NATIVE__locale_last_error_code();
}
- (char*)__EXT_NATIVE__locale_last_error
{
    return __EXT_NATIVE__locale_last_error();
}
- (double)__EXT_NATIVE__locale_set_source:(double)source
{
    return __EXT_NATIVE__locale_set_source(source);
}
- (double)__EXT_NATIVE__locale_get_source
{
    return __EXT_NATIVE__locale_get_source();
}
- (char*)__EXT_NATIVE__locale_get_backend
{
    return __EXT_NATIVE__locale_get_backend();
}
- (char*)__EXT_NATIVE__locale_feature_source:(char*)kind
{
    return __EXT_NATIVE__locale_feature_source(kind);
}
- (char*)__EXT_NATIVE__locale_cldr_version
{
    return __EXT_NATIVE__locale_cldr_version();
}
- (char*)__EXT_NATIVE____locale_preferred_languages
{
    return __EXT_NATIVE____locale_preferred_languages();
}
- (char*)__EXT_NATIVE__locale_get_device_locale
{
    return __EXT_NATIVE__locale_get_device_locale();
}
- (char*)__EXT_NATIVE__locale_get_device_region
{
    return __EXT_NATIVE__locale_get_device_region();
}
- (double)__EXT_NATIVE__locale_set_current:(char*)tag
{
    return __EXT_NATIVE__locale_set_current(tag);
}
- (char*)__EXT_NATIVE__locale_get_current
{
    return __EXT_NATIVE__locale_get_current();
}
- (char*)__EXT_NATIVE__locale_canonicalize:(char*)tag
{
    return __EXT_NATIVE__locale_canonicalize(tag);
}
- (char*)__EXT_NATIVE__locale_maximize:(char*)tag
{
    return __EXT_NATIVE__locale_maximize(tag);
}
- (char*)__EXT_NATIVE__locale_minimize:(char*)tag
{
    return __EXT_NATIVE__locale_minimize(tag);
}
- (char*)__EXT_NATIVE____locale_negotiate:(char*)supported arg1:(char*)preferred arg2:(char*)fallback
{
    return __EXT_NATIVE____locale_negotiate(supported, preferred, fallback);
}
- (char*)__EXT_NATIVE__locale_get_display_name:(char*)tag arg1:(char*)in_tag
{
    return __EXT_NATIVE__locale_get_display_name(tag, in_tag);
}
- (double)__EXT_NATIVE__locale_is_right_to_left:(char*)tag
{
    return __EXT_NATIVE__locale_is_right_to_left(tag);
}
- (double)__EXT_NATIVE__locale_get_first_day_of_week:(char*)tag
{
    return __EXT_NATIVE__locale_get_first_day_of_week(tag);
}
- (double)__EXT_NATIVE__locale_uses_24_hour:(char*)tag
{
    return __EXT_NATIVE__locale_uses_24_hour(tag);
}
- (char*)__EXT_NATIVE__locale_get_measurement_system:(char*)tag
{
    return __EXT_NATIVE__locale_get_measurement_system(tag);
}
- (char*)__EXT_NATIVE__locale_get_currency:(char*)tag
{
    return __EXT_NATIVE__locale_get_currency(tag);
}
- (char*)__EXT_NATIVE____locale_available
{
    return __EXT_NATIVE____locale_available();
}
- (char*)__EXT_NATIVE__locale_plural:(double)number arg1:(char*)tag
{
    return __EXT_NATIVE__locale_plural(number, tag);
}
- (char*)__EXT_NATIVE__locale_plural_text:(char*)number arg1:(char*)tag
{
    return __EXT_NATIVE__locale_plural_text(number, tag);
}
- (char*)__EXT_NATIVE__locale_plural_ordinal:(double)number arg1:(char*)tag
{
    return __EXT_NATIVE__locale_plural_ordinal(number, tag);
}
- (char*)__EXT_NATIVE____locale_plural_categories:(char*)tag arg1:(double)ordinal
{
    return __EXT_NATIVE____locale_plural_categories(tag, ordinal);
}
- (char*)__EXT_NATIVE____locale_format_number:(double)value arg1:(double)style arg2:(char*)options arg3:(char*)tag
{
    return __EXT_NATIVE____locale_format_number(value, style, options, tag);
}
- (double)__EXT_NATIVE____locale_parse_number:(char*)text arg1:(char*)tag
{
    return __EXT_NATIVE____locale_parse_number(text, tag);
}
- (char*)__EXT_NATIVE____locale_symbols:(char*)tag
{
    return __EXT_NATIVE____locale_symbols(tag);
}
- (char*)__EXT_NATIVE__locale_get_currency_symbol:(char*)code arg1:(double)display arg2:(char*)tag
{
    return __EXT_NATIVE__locale_get_currency_symbol(code, display, tag);
}
- (char*)__EXT_NATIVE____locale_format_date:(double)datetime arg1:(double)date_style arg2:(double)time_style arg3:(char*)tag
{
    return __EXT_NATIVE____locale_format_date(datetime, date_style, time_style, tag);
}
- (char*)__EXT_NATIVE____locale_format_skeleton:(double)datetime arg1:(char*)skeleton arg2:(char*)tag
{
    return __EXT_NATIVE____locale_format_skeleton(datetime, skeleton, tag);
}
- (char*)__EXT_NATIVE__locale_get_date_pattern:(double)date_style arg1:(double)time_style arg2:(char*)tag
{
    return __EXT_NATIVE__locale_get_date_pattern(date_style, time_style, tag);
}
- (char*)__EXT_NATIVE__locale_get_month_name:(double)month arg1:(double)width arg2:(char*)tag
{
    return __EXT_NATIVE__locale_get_month_name(month, width, tag);
}
- (char*)__EXT_NATIVE__locale_get_weekday_name:(double)day arg1:(double)width arg2:(char*)tag
{
    return __EXT_NATIVE__locale_get_weekday_name(day, width, tag);
}
- (char*)__EXT_NATIVE____locale_format_relative:(double)value arg1:(char*)unit arg2:(double)flags arg3:(char*)tag
{
    return __EXT_NATIVE____locale_format_relative(value, unit, flags, tag);
}
- (char*)__EXT_NATIVE____locale_format_list:(char*)items arg1:(double)type arg2:(char*)tag
{
    return __EXT_NATIVE____locale_format_list(items, type, tag);
}
- (double)__EXT_NATIVE____locale_compare:(char*)a arg1:(char*)b arg2:(double)options arg3:(char*)tag
{
    return __EXT_NATIVE____locale_compare(a, b, options, tag);
}
- (char*)__EXT_NATIVE____locale_sort:(char*)items arg1:(double)options arg2:(char*)tag
{
    return __EXT_NATIVE____locale_sort(items, options, tag);
}
- (char*)__EXT_NATIVE__locale_bidi_visual:(char*)text arg1:(double)base_direction arg2:(double)shape
{
    return __EXT_NATIVE__locale_bidi_visual(text, base_direction, shape);
}
- (char*)__EXT_NATIVE____locale_bidi_runs:(char*)text arg1:(double)base_direction
{
    return __EXT_NATIVE____locale_bidi_runs(text, base_direction);
}
- (double)__EXT_NATIVE__locale_bidi_direction:(char*)text
{
    return __EXT_NATIVE__locale_bidi_direction(text);
}
- (char*)__EXT_NATIVE__locale_shape_arabic:(char*)text
{
    return __EXT_NATIVE__locale_shape_arabic(text);
}
@end

