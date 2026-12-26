/* SheenBidi 3.1.0 in one file, with every function of its own made static: on iOS all extensions are linked into one program, and
 * GMHarfBuzz and GMTextInput carry SheenBidi too. GMLocale reaches it only through the gmlc_sb_* functions at the end. */
#define SB_CONFIG_UNITY 1
#include <SheenBidi/SBBase.h>
#undef SB_PUBLIC
#define SB_PUBLIC static
#include "sheenbidi/Source/SheenBidi.c"

#include "gmlc_sheenbidi.h"

int gmlc_sb_runs(const unsigned int* text, size_t length, int baseDir, int* outBase, gmlc_sb_run* runs, int maxRuns,
                 unsigned int* mirrored)
{
    SBCodepointSequence seq;
    SBAlgorithmRef alg;
    SBParagraphRef para;
    SBLineRef line;
    SBMirrorLocatorRef ml;
    SBLevel base = baseDir == 1 ? 0 : baseDir == 2 ? 1 : SBLevelDefaultLTR;
    const SBRun* r;
    SBUInteger n, k;
    int count = 0;
    if (outBase)
        *outBase = 0;
    if (length == 0)
        return 0;
    seq.stringEncoding = SBStringEncodingUTF32;
    seq.stringBuffer = (void*)text;
    seq.stringLength = length;
    alg = SBAlgorithmCreate(&seq);
    if (!alg)
        return -1;
    para = SBAlgorithmCreateParagraph(alg, 0, length, base);
    if (!para)
    {
        SBAlgorithmRelease(alg);
        return -1;
    }
    if (outBase)
        *outBase = SBParagraphGetBaseLevel(para);
    line = SBParagraphCreateLine(para, 0, SBParagraphGetLength(para));
    if (!line)
    {
        SBParagraphRelease(para);
        SBAlgorithmRelease(alg);
        return -1;
    }
    n = SBLineGetRunCount(line);
    r = SBLineGetRunsPtr(line);
    for (k = 0; k < n; k++)
    {
        if (count < maxRuns)
        {
            runs[count].offset = (int)r[k].offset;
            runs[count].length = (int)r[k].length;
            runs[count].level = (int)r[k].level;
        }
        count++;
    }
    if (mirrored)
    {
        for (k = 0; k < length; k++)
            mirrored[k] = text[k];
        ml = SBMirrorLocatorCreate();
        if (ml)
        {
            SBMirrorLocatorLoadLine(ml, line, (void*)text);
            while (SBMirrorLocatorMoveNext(ml))
            {
                const SBMirrorAgent* a = SBMirrorLocatorGetAgent(ml);
                if (a->index < length)
                    mirrored[a->index] = a->mirror;
            }
            SBMirrorLocatorRelease(ml);
        }
    }
    SBLineRelease(line);
    SBParagraphRelease(para);
    SBAlgorithmRelease(alg);
    return count;
}

/* the length of the first paragraph (with its separator) starting at offset */
size_t gmlc_sb_paragraph(const unsigned int* text, size_t length, size_t offset, size_t* separator)
{
    SBCodepointSequence seq;
    SBAlgorithmRef alg;
    SBUInteger actual = length - offset, sep = 0;
    seq.stringEncoding = SBStringEncodingUTF32;
    seq.stringBuffer = (void*)text;
    seq.stringLength = length;
    alg = SBAlgorithmCreate(&seq);
    if (!alg)
    {
        if (separator)
            *separator = 0;
        return length - offset;
    }
    SBAlgorithmGetParagraphBoundary(alg, offset, length - offset, &actual, &sep);
    SBAlgorithmRelease(alg);
    if (separator)
        *separator = sep;
    return actual;
}

int gmlc_sb_bidi_type(unsigned int cp) { return (int)SBCodepointGetBidiType(cp); }
int gmlc_sb_category(unsigned int cp) { return (int)SBCodepointGetGeneralCategory(cp); }
unsigned int gmlc_sb_mirror(unsigned int cp) { return SBCodepointGetMirror(cp); }
int gmlc_sb_script(unsigned int cp) { return (int)SBCodepointGetScript(cp); }
int gmlc_sb_is_strong_rtl(unsigned int cp)
{
    SBBidiType t = SBCodepointGetBidiType(cp);
    return t == SBBidiTypeR || t == SBBidiTypeAL;
}
int gmlc_sb_is_strong_ltr(unsigned int cp) { return SBCodepointGetBidiType(cp) == SBBidiTypeL; }
