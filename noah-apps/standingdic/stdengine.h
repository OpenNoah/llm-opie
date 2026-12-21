/*
 * stdengine.h: PROVISIONAL declarations of libDictEngine's STD_* API (the
 * 常备 dictionaries), until the library's dictengine.h declares them
 * (requested from the library side). Arities from libDictEngine's STD_*
 * code, return types from standingdic's call sites. One dictionary is open
 * at a time: STD_DictInit opens a CB_*.bin file, STD_DictFinal closes it.
 */
#ifndef STDENGINE_H
#define STDENGINE_H

extern "C" {
int STD_DictInit(const char *file);
int STD_DictFinal(void);
unsigned int STD_GetEntryCount(void);
int STD_GetEntryByIndex(unsigned int index, char *buf);
int STD_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf);
unsigned int STD_GetEntryIndexByHeadword(const char *word, unsigned int flags);
}

#endif
