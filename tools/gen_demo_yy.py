"""Writes the demo's .yy files and GMLocale.yyp by hand (never gm-cli resourcetool): python tools/gen_demo_yy.py"""
import os, sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
G = os.path.join(ROOT, 'source', 'GMLocale_gml')
sys.path.insert(0, os.path.join(ROOT, 'tools'))
from demo_templates import *

# event file -> (number, type)
EV = {"Create_0": (0, 0), "Other_63": (63, 7), "Step_0": (0, 3), "Draw_0": (0, 8), "Draw_64": (64, 8), "Draw_75": (75, 8), "CleanUp_0": (0, 12)}
d = os.path.join(G, 'objects', 'obj_lc_app')
write(os.path.join(d, 'obj_lc_app.yy'), object_yy('obj_lc_app', [EV[f[:-4]] for f in sorted(os.listdir(d)) if f.endswith('.gml')], None))
SCRIPTS = ["scr_lc_demo", "scr_lc_pages", "scr_lc_tests"]
for s in SCRIPTS:
    write(os.path.join(G, 'scripts', s, s + '.yy'), script_yy(s))
write(os.path.join(G, 'rooms', 'rm_lc_demo', 'rm_lc_demo.yy'), room_yy('rm_lc_demo', ['obj_lc_app']))

res = [("ExtensionCore", "extensions/ExtensionCore/ExtensionCore.yy"), ("GMLocale", "extensions/GMLocale/GMLocale.yy")]
res += [(s, f"scripts/{s}/{s}.yy") for s in ["ExtensionCore_api", "ExtensionCore_exports", "GMLocale_API", "GMLocale_Tools"] + SCRIPTS]
res += [("obj_lc_app", "objects/obj_lc_app/obj_lc_app.yy"), ("rm_lc_demo", "rooms/rm_lc_demo/rm_lc_demo.yy")]
res += [(f, f"fonts/{f}/{f}.yy") for f in ["fnt_lc"]]  # tools/make_fonts.py
write(os.path.join(G, 'GMLocale.yyp'), project_yy('GMLocale', res, ['rm_lc_demo']))
print('ok', len(res), 'resources')
