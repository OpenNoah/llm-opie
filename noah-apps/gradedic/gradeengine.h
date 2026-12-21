/*
 * gradeengine.h: PROVISIONAL declarations of libDictEngine's GRADE_* API
 * (分级词典, Data/FenJDict.bin) until dictengine.h has them (requested from
 * the library side). Signatures from gradedic's call sites and the argument
 * use in libDictEngine; parameter names are ours. Every call but DictInit
 * passes the grade level (g_tGrade.grade) first.
 */
#ifndef GRADEENGINE_H
#define GRADEENGINE_H

#include "dictengine.h"

extern "C" {
int GRADE_DictInit(const char *file);                   /* != 0: success */
unsigned int GRADE_GetEntryCount(unsigned int grade);
unsigned int GRADE_GetEntryIndexByHeadword(unsigned int grade, const char *word, unsigned int flags);
int GRADE_GetEntryByIndex(unsigned int grade, unsigned int index, char *buf);
int GRADE_GetHeadwordByIndex(unsigned int grade, unsigned int index, unsigned int size, char *buf);
int GRADE_FuzzySearchIndex(unsigned int grade, FuzzySearchContext *ctx, int backward, int size, char *word);
}

#endif
