/*
 * dictengine.h: the part of libDictEngine's C API that cedict uses: the
 * Lmce_* functions over the 汉英大辞典 data file (Data/hydcd.bin), the CB*
 * search of the 诺亚词霸 dictionary file and the HR_* history record. The
 * library ships without a header: the signatures follow the calls in the
 * vendor binary, the parameter names are ours.
 */
#ifndef CEDICT_DICTENGINE_H
#define CEDICT_DICTENGINE_H

extern "C" {
int Lmce_DictInit(const char *file);                    /* 0: success, else an error code (2..6) */
int Lmce_DictFinal();                                    /* result unused by cedict */
unsigned int Lmce_GetEntryCount();
unsigned int Lmce_GetEntryIndexByHeadword(const char *word, unsigned int flags);
int Lmce_GetEntryByIndex(unsigned int index, char *buf);   /* 0: failure */
int Lmce_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf);
int Lmce_GetExampleCount(unsigned int offset);
int Lmce_GetExample(unsigned int offset, int index, unsigned int size, char *buf);
int Lmce_GetCompoundAttr(unsigned int index, unsigned int size, char *buf);
int Lmce_GetSeealsoAttr(unsigned int index, unsigned int size, char *buf);
void Lmce_ConvertString(char *dst, const char *src);

int CBInit(const char *file);                           /* non-zero: success */
int CBSearchWordIndexByEnter(const char *word, unsigned int *index);

int HR_Init(const char *file);
void HR_UnInit();
/* A history record entry (packed; dict id, then the entry index). */
struct HRWord {
    unsigned short dict;
    unsigned int index;
} __attribute__((packed));
int HRAddAWord(HRWord *word);
}

#endif
