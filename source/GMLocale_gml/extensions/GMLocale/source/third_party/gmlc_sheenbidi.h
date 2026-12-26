/* GMLocale's door into its private SheenBidi copy (gmlc_sheenbidi.c). */
#pragma once
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct
{
    int offset, length, level;
} gmlc_sb_run;
/* Runs of one paragraph in visual order. baseDir 0 auto (first strong letter, else LTR), 1 LTR, 2 RTL. Returns the number of runs
 * (may be more than maxRuns: call again with more room), -1 on failure. mirrored (length entries or NULL) gets the text with mirrored
 * brackets in right-to-left runs. */
int gmlc_sb_runs(const unsigned int* text, size_t length, int baseDir, int* outBase, gmlc_sb_run* runs, int maxRuns,
                 unsigned int* mirrored);
size_t gmlc_sb_paragraph(const unsigned int* text, size_t length, size_t offset, size_t* separator);
int gmlc_sb_bidi_type(unsigned int cp);
int gmlc_sb_category(unsigned int cp); /* SheenBidi's SBGeneralCategory: 1-5 letters, 6-8 marks, 9-11 numbers, 12-18 punctuation, 19-22 symbols, 23-25 separators */
unsigned int gmlc_sb_mirror(unsigned int cp);
int gmlc_sb_script(unsigned int cp);
int gmlc_sb_is_strong_rtl(unsigned int cp);
int gmlc_sb_is_strong_ltr(unsigned int cp);
#ifdef __cplusplus
}
#endif
