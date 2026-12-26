#!/bin/bash
# Copies what extgen generated on the Mac (and the Mac/iOS binaries) back into this repo.
# Run it after every extgen run, before the next sync_to_mac.sh / sync_to_windowspc.sh: those send this repo's
# GMLocale.yy, which must be the one extgen patched.
set -e
cd "$(dirname "$0")/../../.."
E=GMLocale/source/GMLocale_gml/extensions/GMLocale
ssh macmini "cd ~/Github && tar cf - GMLocale/docs GMLocale/source/GMLocale_gml/scripts/GMLocale_API GMLocale/source/GMLocale_gml/scripts/ExtensionCore_api \
  $E/GMLocale.yy $E/injections $E/AndroidSource/Java $E/source/code_gen $E/source/cmake $E/source/CMakeLists.txt \
  $E/source/CMakePresets.json $E/source/extgen.schema.json \
  \$(ls -d $E/libGMLocale.dylib $E/iOSSourceFromMac 2>/dev/null)" | tar xf -
