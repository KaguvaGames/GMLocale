"""Bakes the demo's font resource fnt_lc from tools/assets (Noto fonts, SIL Open Font License): Latin, Greek and Cyrillic from Noto
Sans, Arabic with its presentation forms (what locale_bidi_visual draws) from Noto Sans Arabic, Hebrew from Noto Sans Hebrew, and
the kana, Han and Hangul letters that the demo's Japanese, Chinese and Korean data use, from Noto Sans SC and KR. One font
resource, because an HTML5 game can't draw a font that font_add made. Needs Pillow and fontTools.

    python tools/make_fonts.py                       then: python tools/gen_demo_yy.py
    python tools/make_fonts.py --subset <folder>     first makes tools/assets/*-demo.ttf from the full fonts in <folder>
                                                     (NotoSans.ttf, NotoSansArabic.ttf, NotoSansHebrew.ttf, NotoSansSC.ttf,
                                                     NotoSansKR.ttf from github.com/google/fonts): the Regular weight, only the
                                                     letters the demo can draw
"""
import os, re, sys
from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ASSETS = os.path.join(ROOT, "tools", "assets")
PX = 30   # letters drawn at 30 pixels; demo_text scales them by size / 32
W = 2048


def ranges(*pairs):
    out = []
    for a, b in pairs:
        out += list(range(a, b + 1))
    return out


LATIN = ranges((0x20, 0x7E), (0xA0, 0x17F), (0x218, 0x21B), (0x2B9, 0x2DD), (0x370, 0x3CE), (0x400, 0x45F), (0x490, 0x491),
               (0x2000, 0x206F), (0x20A0, 0x20C0), (0x2100, 0x2122), (0x2190, 0x2199), (0x2212, 0x2212),
               (0x221E, 0x221E), (0x2248, 0x2248), (0x2260, 0x2265), (0x25CF, 0x25CF))
HEBREW = ranges((0x591, 0x5F4))


def shaped_forms():
    """The presentation forms that GMLocale's Arabic shaping writes (src/core/lc_unicode.inc)"""
    text = open(os.path.join(ROOT, "source/GMLocale_gml/extensions/GMLocale/source/src/core/lc_unicode.inc"), encoding="utf-8").read()
    text = text[text.index("kArabic[]"):]
    return sorted({int(h, 16) for h in re.findall(r"0x(F[BCDE][0-9A-F]{2})", text)})


ARABIC = ranges((0x600, 0x6FF)) + shaped_forms()
KANA_PUNCT = ranges((0x3000, 0x303F), (0x3040, 0x30FF), (0xFF01, 0xFF5E), (0xFFE0, 0xFFE6))


def cjk_letters():
    """The Han and Hangul letters in the CLDR data of the demo's Japanese, Chinese and Korean (src/core/lc_data.inc)"""
    text = open(os.path.join(ROOT, "source/GMLocale_gml/extensions/GMLocale/source/src/core/lc_data.inc"), encoding="utf-8").read()
    data = bytes(int(x) for x in re.findall(r"\d+", text[text.index("{") + 1:text.rindex("}")])).decode("utf-8")
    want = {"ja", "ja-JP", "zh", "zh-Hans", "zh-Hans-CN", "ko", "ko-KR"}
    han, hangul = set(), set()
    for block in data.split("\n@"):
        tag = block.split("\t", 1)[0]
        letters = {ord(c) for c in block}
        if tag in want:
            han |= {c for c in letters if 0x3400 <= c < 0xA000 or 0xF900 <= c < 0xFB00}
            hangul |= {c for c in letters if 0xAC00 <= c < 0xD7A4 or 0x3130 <= c < 0x3190}
        # every locale's own name (the language buttons)
        for line in block.split("\n"):
            if line.startswith("name\t"):
                han |= {ord(c) for c in line if 0x3400 <= ord(c) < 0xA000}
                hangul |= {ord(c) for c in line if 0xAC00 <= ord(c) < 0xD7A4}
    # what the system formatters write for the same things (ICU, Apple, browsers), and the demo's own words
    for c in "年月日時分秒午前後曜週今明昨天周星期上下个小時间時間毫刻钟鐘中国國語文字本日韓한국어대민년월일시분초오전후요일주어제내모레지금":
        (hangul if 0xAC00 <= ord(c) < 0xD7A4 else han).add(ord(c))
    return sorted(han), sorted(hangul)


def subset(folder):
    from fontTools import subset as fs
    han, hangul = cjk_letters()
    jobs = [("NotoSans.ttf", "notosans-demo.ttf", LATIN), ("NotoSansArabic.ttf", "notosansarabic-demo.ttf", ARABIC + [0x20]), ("NotoSansHebrew.ttf", "notosanshebrew-demo.ttf", HEBREW + [0x20]),
            ("NotoSansSC.ttf", "notosanssc-demo.ttf", KANA_PUNCT + han + [0x20]), ("NotoSansKR.ttf", "notosanskr-demo.ttf", hangul + [0x20])]
    for src, dst, letters in jobs:
        opts = fs.Options()
        opts.layout_features = []
        opts.name_IDs = ["*"]
        opts.notdef_outline = True
        from fontTools.ttLib import TTFont
        font = TTFont(os.path.join(folder, src), lazy=False)
        if "fvar" in font: # the variable fonts' default is Thin for some (SC, KR, Hebrew): take Regular, normal width
            from fontTools.varLib import instancer
            axes = {a.axisTag: a.defaultValue for a in font["fvar"].axes}
            axes.update({k: v for k, v in {"wght": 400, "wdth": 100}.items() if k in axes})
            instancer.instantiateVariableFont(font, axes, inplace=True)
        s = fs.Subsetter(opts)
        s.populate(unicodes=letters)
        s.subset(font)
        fs.save_font(font, os.path.join(ASSETS, dst), opts)
        print(dst, os.path.getsize(os.path.join(ASSETS, dst)) // 1024, "KB")


def bake():
    from fontTools.ttLib import TTFont
    han, hangul = cjk_letters()
    # each letter from the first font that has it
    sources = [("notosans-demo.ttf", LATIN), ("notosansarabic-demo.ttf", ARABIC), ("notosanshebrew-demo.ttf", HEBREW),
               ("notosanssc-demo.ttf", KANA_PUNCT + han), ("notosanskr-demo.ttf", hangul)]
    ascent, descent = round(PX * 1.1), round(PX * 0.42)
    height = ascent + descent
    im = Image.new("L", (W, 4096), 0)
    draw = ImageDraw.Draw(im)
    x = y = 2
    rows, done = [], set()
    for file, letters in sources:
        path = os.path.join(ASSETS, file)
        cmap = TTFont(path).getBestCmap()
        font = ImageFont.truetype(path, PX)
        fa, _fd = font.getmetrics()
        for c in letters:
            if c in done or c not in cmap:
                continue
            done.add(c)
            ch = chr(c)
            left, _t, right, _b = font.getbbox(ch)
            advance = round(font.getlength(ch))
            w = max(1, right - left)
            if right <= left: # a space or a mark that draws nothing at this place
                left, w = 0, 1
            if x + w + 2 > W:
                x, y = 2, y + height + 2
            cell = Image.new("L", (w, height), 0)
            ImageDraw.Draw(cell).text((-left, ascent - fa), ch, font=font, fill=255)
            im.paste(cell, (x, y))
            rows.append('    "%d":{"character":%d,"h":%d,"offset":%d,"shift":%d,"w":%d,"x":%d,"y":%d,},' % (c, c, height, left, advance, w, x, y))
            x += w + 2
    tall = 128
    while tall < y + height + 2:
        tall *= 2
    im = im.crop((0, 0, W, tall))
    out = Image.new("RGBA", im.size, (255, 255, 255, 0))
    out.putalpha(im)
    name = "fnt_lc"
    folder = os.path.join(ROOT, "source", "GMLocale_gml", "fonts", name)
    os.makedirs(folder, exist_ok=True)
    out.save(os.path.join(folder, name + ".png"), optimize=True)
    with open(os.path.join(folder, name + ".yy"), "w", newline="\n", encoding="utf-8") as f:
        f.write('''{
  "$GMFont":"",
  "%%Name":"%s",
  "AntiAlias":1,
  "applyKerning":0,
  "ascender":%d,
  "ascenderOffset":0,
  "bold":false,
  "canGenerateBitmap":false,
  "charset":0,
  "first":0,
  "fontName":"Noto Sans",
  "glyphOperations":0,
  "glyphs":{
%s
  },
  "hinting":0,
  "includeTTF":false,
  "interpreter":0,
  "italic":false,
  "kerningPairs":[],
  "last":0,
  "lineHeight":%d,
  "maintainGms1Font":false,
  "name":"%s",
  "parent":{
    "name":"Fonts",
    "path":"folders/Demo/Fonts.yy",
  },
  "pointRounding":0,
  "ranges":[
    {"lower":32,"upper":65500,},
  ],
  "regenerateBitmap":false,
  "resourceType":"GMFont",
  "resourceVersion":"2.0",
  "sampleText":"abcdef ABCDEF 0123456789",
  "sdfSpread":8,
  "size":%.1f,
  "styleName":"Regular",
  "textureGroupId":{
    "name":"Default",
    "path":"texturegroups/Default",
  },
  "TTFName":"",
  "usesSDF":false,
}''' % (name, ascent, "\n".join(rows), height, name, PX * 0.75))
    print(name, len(rows), "letters,", out.size, os.path.getsize(os.path.join(folder, name + ".png")) // 1024, "KB")


if __name__ == "__main__":
    if sys.argv[1:2] == ["--subset"]:
        subset(sys.argv[2])
    bake()
