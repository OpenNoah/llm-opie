/*
 * ntengine.h: PROVISIONAL local declarations of libDictEngine's 新科技
 * (newtech) API and headword helpers, until dictengine.h has them (library
 * request filed). Types from newtech's call sites and the library's entry
 * code (argument masking).
 */
#ifndef NTENGINE_H
#define NTENGINE_H

#include "dictengine.h"

extern "C" {

/* English->Chinese */
int NTInit(const char *file);
void NTUnInit(void);
unsigned int NTGetWordListByIndex(unsigned int index, unsigned short count, char *buf,
                                  unsigned int size);
int NTGetWordContentByIndex(unsigned int index, void *buf);
int NTSearchWordIndexByEnter(const char *word, int flag, unsigned int *index);
int NTGetWordByIndex(unsigned int index, char *buf, unsigned int size);

/* Chinese->English */
unsigned int NTCEGetWordListByIndex(unsigned int index, unsigned short count, char *buf,
                                    unsigned int size);
int NTCEGetWordContentByIndex(unsigned int index, void *buf);
int NTCESearchWordIndexByEnter(const char *word, int flag, unsigned int *index);
int NTCEGetAttrIndex(long addr, unsigned short n, unsigned int *index);

/* headword comparison */
int GetSortHeadWordOption(void);
void SetSortHeadWordOption(int option);
void PreprocHeadword(char *s);
bool StartsWith(const char *s, const char *prefix);  /* bool: newtech uses the result unconverted */

}

#endif
