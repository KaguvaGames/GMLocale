#!/bin/bash
# From the laptop: sends the C++ sources to the Mac and tests them there
cd "$(dirname "$0")/../.."; S="source/GMLocale_gml/extensions/GMLocale/source/src source/GMLocale_gml/extensions/GMLocale/source/third_party"
tar cf - tests $S | ssh macmini 'mkdir -p ~/Github/GMLocale && cd ~/Github/GMLocale && rm -rf '"$S"' && tar xf -' && ssh macmini "SAN=$SAN bash ~/tools/heavy.sh bash ~/Github/GMLocale/tests/run.sh $*"
