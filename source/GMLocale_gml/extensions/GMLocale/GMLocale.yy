{
  "$GMExtension": "",
  "%Name": "GMLocale",
  "androidactivityinject": null,
  "androidclassname": "GMLocale",
  "androidcodeinjection": "",
  "androidinject": null,
  "androidmanifestinject": null,
  "androidPermissions": [],
  "androidProps": true,
  "androidsourcedir": "",
  "author": "",
  "classname": "GMLocale",
  "copyToTargets": -1,
  "description": "Languages and regions, CLDR plurals, numbers, money, compact numbers, dates, relative time, lists, sorting and mixed RTL/LTR text. System formatters or built-in CLDR data",
  "exportToGame": true,
  "extensionVersion": "1.1.0",
  "files": [
    {
      "$GMExtensionFile": "v1",
      "%Name": "",
      "constants": [],
      "copyToTargets": -1,
      "filename": "GMLocale.ext",
      "final": "",
      "functions": [
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_get_version",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {String}",
          "externalName": "__EXT_NATIVE__locale_get_version",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_get_version",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_is_ready",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {Real}",
          "externalName": "__EXT_NATIVE__locale_is_ready",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_is_ready",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_last_error_code",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {Real}",
          "externalName": "__EXT_NATIVE__locale_last_error_code",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_last_error_code",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_last_error",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {String}",
          "externalName": "__EXT_NATIVE__locale_last_error",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_last_error",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_set_source",
          "argCount": 1,
          "args": [
            2
          ],
          "documentation": "@param {Real} source\n@returns {Real}",
          "externalName": "__EXT_NATIVE__locale_set_source",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_set_source",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_get_source",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {Real}",
          "externalName": "__EXT_NATIVE__locale_get_source",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_get_source",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_get_backend",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {String}",
          "externalName": "__EXT_NATIVE__locale_get_backend",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_get_backend",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_feature_source",
          "argCount": 1,
          "args": [
            1
          ],
          "documentation": "@param {String} kind\n@returns {String}",
          "externalName": "__EXT_NATIVE__locale_feature_source",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_feature_source",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_cldr_version",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {String}",
          "externalName": "__EXT_NATIVE__locale_cldr_version",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_cldr_version",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__locale_preferred_languages",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {String}",
          "externalName": "__EXT_NATIVE____locale_preferred_languages",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "__locale_preferred_languages",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_get_device_locale",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {String}",
          "externalName": "__EXT_NATIVE__locale_get_device_locale",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_get_device_locale",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_get_device_region",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {String}",
          "externalName": "__EXT_NATIVE__locale_get_device_region",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_get_device_region",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_set_current",
          "argCount": 1,
          "args": [
            1
          ],
          "documentation": "@param {String} tag\n@returns {Real}",
          "externalName": "__EXT_NATIVE__locale_set_current",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_set_current",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_get_current",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {String}",
          "externalName": "__EXT_NATIVE__locale_get_current",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_get_current",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_canonicalize",
          "argCount": 1,
          "args": [
            1
          ],
          "documentation": "@param {String} tag\n@returns {String}",
          "externalName": "__EXT_NATIVE__locale_canonicalize",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_canonicalize",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_maximize",
          "argCount": 1,
          "args": [
            1
          ],
          "documentation": "@param {String} tag\n@returns {String}",
          "externalName": "__EXT_NATIVE__locale_maximize",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_maximize",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_minimize",
          "argCount": 1,
          "args": [
            1
          ],
          "documentation": "@param {String} tag\n@returns {String}",
          "externalName": "__EXT_NATIVE__locale_minimize",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_minimize",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__locale_negotiate",
          "argCount": 3,
          "args": [
            1,
            1,
            1
          ],
          "documentation": "@param {String} supported\n@param {String} preferred\n@param {String} fallback\n@returns {String}",
          "externalName": "__EXT_NATIVE____locale_negotiate",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "__locale_negotiate",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_get_display_name",
          "argCount": 2,
          "args": [
            1,
            1
          ],
          "documentation": "@param {String} tag\n@param {String} in_tag\n@returns {String}",
          "externalName": "__EXT_NATIVE__locale_get_display_name",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_get_display_name",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_is_right_to_left",
          "argCount": 1,
          "args": [
            1
          ],
          "documentation": "@param {String} tag\n@returns {Real}",
          "externalName": "__EXT_NATIVE__locale_is_right_to_left",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_is_right_to_left",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_get_first_day_of_week",
          "argCount": 1,
          "args": [
            1
          ],
          "documentation": "@param {String} tag\n@returns {Real}",
          "externalName": "__EXT_NATIVE__locale_get_first_day_of_week",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_get_first_day_of_week",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_uses_24_hour",
          "argCount": 1,
          "args": [
            1
          ],
          "documentation": "@param {String} tag\n@returns {Real}",
          "externalName": "__EXT_NATIVE__locale_uses_24_hour",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_uses_24_hour",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_get_measurement_system",
          "argCount": 1,
          "args": [
            1
          ],
          "documentation": "@param {String} tag\n@returns {String}",
          "externalName": "__EXT_NATIVE__locale_get_measurement_system",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_get_measurement_system",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_get_currency",
          "argCount": 1,
          "args": [
            1
          ],
          "documentation": "@param {String} tag\n@returns {String}",
          "externalName": "__EXT_NATIVE__locale_get_currency",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_get_currency",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__locale_available",
          "argCount": 0,
          "args": [],
          "documentation": "@returns {String}",
          "externalName": "__EXT_NATIVE____locale_available",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "__locale_available",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_plural",
          "argCount": 2,
          "args": [
            2,
            1
          ],
          "documentation": "@param {Real} number\n@param {String} tag\n@returns {String}",
          "externalName": "__EXT_NATIVE__locale_plural",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_plural",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_plural_text",
          "argCount": 2,
          "args": [
            1,
            1
          ],
          "documentation": "@param {String} number\n@param {String} tag\n@returns {String}",
          "externalName": "__EXT_NATIVE__locale_plural_text",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_plural_text",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_plural_ordinal",
          "argCount": 2,
          "args": [
            2,
            1
          ],
          "documentation": "@param {Real} number\n@param {String} tag\n@returns {String}",
          "externalName": "__EXT_NATIVE__locale_plural_ordinal",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_plural_ordinal",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__locale_plural_categories",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {String} tag\n@param {Real} ordinal\n@returns {String}",
          "externalName": "__EXT_NATIVE____locale_plural_categories",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "__locale_plural_categories",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__locale_format_number",
          "argCount": 4,
          "args": [
            2,
            2,
            1,
            1
          ],
          "documentation": "@param {Real} value\n@param {Real} style\n@param {String} options\n@param {String} tag\n@returns {String}",
          "externalName": "__EXT_NATIVE____locale_format_number",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "__locale_format_number",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__locale_parse_number",
          "argCount": 2,
          "args": [
            1,
            1
          ],
          "documentation": "@param {String} text\n@param {String} tag\n@returns {Real}",
          "externalName": "__EXT_NATIVE____locale_parse_number",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "__locale_parse_number",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__locale_symbols",
          "argCount": 1,
          "args": [
            1
          ],
          "documentation": "@param {String} tag\n@returns {String}",
          "externalName": "__EXT_NATIVE____locale_symbols",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "__locale_symbols",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_get_currency_symbol",
          "argCount": 3,
          "args": [
            1,
            2,
            1
          ],
          "documentation": "@param {String} code\n@param {Real} display\n@param {String} tag\n@returns {String}",
          "externalName": "__EXT_NATIVE__locale_get_currency_symbol",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_get_currency_symbol",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__locale_format_date",
          "argCount": 4,
          "args": [
            2,
            2,
            2,
            1
          ],
          "documentation": "@param {Real} datetime\n@param {Real} date_style\n@param {Real} time_style\n@param {String} tag\n@returns {String}",
          "externalName": "__EXT_NATIVE____locale_format_date",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "__locale_format_date",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__locale_format_skeleton",
          "argCount": 3,
          "args": [
            2,
            1,
            1
          ],
          "documentation": "@param {Real} datetime\n@param {String} skeleton\n@param {String} tag\n@returns {String}",
          "externalName": "__EXT_NATIVE____locale_format_skeleton",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "__locale_format_skeleton",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_get_date_pattern",
          "argCount": 3,
          "args": [
            2,
            2,
            1
          ],
          "documentation": "@param {Real} date_style\n@param {Real} time_style\n@param {String} tag\n@returns {String}",
          "externalName": "__EXT_NATIVE__locale_get_date_pattern",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_get_date_pattern",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_get_month_name",
          "argCount": 3,
          "args": [
            2,
            2,
            1
          ],
          "documentation": "@param {Real} month\n@param {Real} width\n@param {String} tag\n@returns {String}",
          "externalName": "__EXT_NATIVE__locale_get_month_name",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_get_month_name",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_get_weekday_name",
          "argCount": 3,
          "args": [
            2,
            2,
            1
          ],
          "documentation": "@param {Real} day\n@param {Real} width\n@param {String} tag\n@returns {String}",
          "externalName": "__EXT_NATIVE__locale_get_weekday_name",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_get_weekday_name",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__locale_format_relative",
          "argCount": 4,
          "args": [
            2,
            1,
            2,
            1
          ],
          "documentation": "@param {Real} value\n@param {String} unit\n@param {Real} flags\n@param {String} tag\n@returns {String}",
          "externalName": "__EXT_NATIVE____locale_format_relative",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "__locale_format_relative",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__locale_format_list",
          "argCount": 3,
          "args": [
            1,
            2,
            1
          ],
          "documentation": "@param {String} items\n@param {Real} type\n@param {String} tag\n@returns {String}",
          "externalName": "__EXT_NATIVE____locale_format_list",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "__locale_format_list",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__locale_compare",
          "argCount": 4,
          "args": [
            1,
            1,
            2,
            1
          ],
          "documentation": "@param {String} a\n@param {String} b\n@param {Real} options\n@param {String} tag\n@returns {Real}",
          "externalName": "__EXT_NATIVE____locale_compare",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "__locale_compare",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__locale_sort",
          "argCount": 3,
          "args": [
            1,
            2,
            1
          ],
          "documentation": "@param {String} items\n@param {Real} options\n@param {String} tag\n@returns {String}",
          "externalName": "__EXT_NATIVE____locale_sort",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "__locale_sort",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_bidi_visual",
          "argCount": 3,
          "args": [
            1,
            2,
            2
          ],
          "documentation": "@param {String} text\n@param {Real} base_direction\n@param {Real} shape\n@returns {String}",
          "externalName": "__EXT_NATIVE__locale_bidi_visual",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_bidi_visual",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "__locale_bidi_runs",
          "argCount": 2,
          "args": [
            1,
            2
          ],
          "documentation": "@param {String} text\n@param {Real} base_direction\n@returns {String}",
          "externalName": "__EXT_NATIVE____locale_bidi_runs",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "__locale_bidi_runs",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_bidi_direction",
          "argCount": 1,
          "args": [
            1
          ],
          "documentation": "@param {String} text\n@returns {Real}",
          "externalName": "__EXT_NATIVE__locale_bidi_direction",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_bidi_direction",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 2
        },
        {
          "$GMExtensionFunction": "",
          "%Name": "locale_shape_arabic",
          "argCount": 1,
          "args": [
            1
          ],
          "documentation": "@param {String} text\n@returns {String}",
          "externalName": "__EXT_NATIVE__locale_shape_arabic",
          "help": "",
          "hidden": false,
          "kind": 4,
          "name": "locale_shape_arabic",
          "resourceType": "GMExtensionFunction",
          "resourceVersion": "2.0",
          "returnType": 1
        }
      ],
      "init": "",
      "kind": 4,
      "name": "",
      "origname": "",
      "ProxyFiles": [
        {
          "$GMProxyFile": "",
          "%Name": "GMLocale.js",
          "name": "GMLocale.js",
          "resourceType": "GMProxyFile",
          "resourceVersion": "2.0",
          "TargetMask": 5
        },
        {
          "$GMProxyFile": "",
          "%Name": "GMLocale.dll",
          "name": "GMLocale.dll",
          "resourceType": "GMProxyFile",
          "resourceVersion": "2.0",
          "TargetMask": 6
        },
        {
          "$GMProxyFile": "",
          "%Name": "libGMLocale.dylib",
          "name": "libGMLocale.dylib",
          "resourceType": "GMProxyFile",
          "resourceVersion": "2.0",
          "TargetMask": 1
        },
        {
          "$GMProxyFile": "",
          "%Name": "libGMLocale.so",
          "name": "libGMLocale.so",
          "resourceType": "GMProxyFile",
          "resourceVersion": "2.0",
          "TargetMask": 7
        }
      ],
      "resourceType": "GMExtensionFile",
      "resourceVersion": "2.0",
      "uncompress": false,
      "usesRunnerInterface": false
    }
  ],
  "gradleinject": null,
  "hasConvertedCodeInjection": true,
  "helpfile": "",
  "HTML5CodeInjection": "",
  "html5Props": false,
  "IncludedResources": [],
  "installdir": "",
  "iosCocoaPodDependencies": "",
  "iosCocoaPods": "",
  "ioscodeinjection": "",
  "iosdelegatename": "",
  "iosplistinject": "",
  "iosProps": true,
  "iosSystemFrameworkEntries": [],
  "iosThirdPartyFrameworkEntries": [
    {
      "$GMExtensionFrameworkEntry": "",
      "%Name": "GMLocale.xcframework",
      "embed": 0,
      "name": "GMLocale.xcframework",
      "resourceType": "GMExtensionFrameworkEntry",
      "resourceVersion": "2.0",
      "weakReference": false
    }
  ],
  "license": "Zlib",
  "maccompilerflags": "",
  "maclinkerflags": "-ObjC",
  "macsourcedir": "",
  "name": "GMLocale",
  "options": [],
  "optionsFile": "options.json",
  "packageId": "",
  "parent": {
    "name": "GMLocale",
    "path": "folders/GMLocale.yy"
  },
  "productId": "",
  "resourceType": "GMExtension",
  "resourceVersion": "2.0",
  "sourcedir": "",
  "supportedTargets": -1,
  "tvosclassname": null,
  "tvosCocoaPodDependencies": "",
  "tvosCocoaPods": "",
  "tvoscodeinjection": "",
  "tvosdelegatename": null,
  "tvosmaccompilerflags": "",
  "tvosmaclinkerflags": "",
  "tvosplistinject": null,
  "tvosProps": false,
  "tvosSystemFrameworkEntries": [],
  "tvosThirdPartyFrameworkEntries": []
}