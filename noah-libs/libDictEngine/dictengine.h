/*
 * dictengine.h: the part of libDictEngine's C API that the dictionary apps
 * use, one section per dictionary, then the parts they share (the CB*
 * search of the 诺亚词霸 dictionary file, the HR_* history record). The
 * library ships without a header: the signatures follow the calls in the
 * vendor binaries, the parameter names are ours.
 */
#ifndef DICTENGINE_H
#define DICTENGINE_H

extern "C" {

/* 汉英大辞典 (cedict): Lmce_* over Data/hydcd.bin. */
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

/* 新英汉 (newecdic): NEC_* over Data/NewNec.bin (the main dictionary) and
   NEC_*_Add over Data/NecSpd.bin (the second one), the fuzzy search.
   Provisional: the newecdic reconstruction is in progress, signatures are
   from the first reading of the call sites. */
int NEC_DictInit(const char *file, const char *spdFile);  /* 0: success */
int NEC_DictFinal();
unsigned int NEC_GetEntryCount();
unsigned int NEC_GetEntryIndexByHeadword(const char *word, unsigned int flags);
int NEC_GetEntryByIndex(unsigned int index, char *buf);
int NEC_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf);
int NEC_GetDuplicatedEntryCount(unsigned int index);
int NEC_GetDuplicatedEntryByIndex(unsigned int index, char *buf);
int NEC_GetDuplicatedHeadwordByIndex(unsigned int index, unsigned int size, char *buf);
int NEC_GetExampleCount(unsigned int offset);
int NEC_GetExample(unsigned int offset, int index, unsigned int size, char *buf);
int NEC_GetCompoundAttr(unsigned int offset, char *buf);
int NEC_GetPhraseAttr(unsigned int offset, char *buf);
int NEC_GetDerivativeAttr(unsigned int offset, char *buf);
int NEC_GetSynonymAttr(unsigned int offset, char *buf);
int NEC_GetAntonymAttr(unsigned int offset, char *buf);
int NEC_GetWordrootAttr(unsigned int offset, char *buf);
int NEC_GetWordBuildingAttr(unsigned int offset, unsigned int size, char *buf, char *buf2);
int NEC_GetDiscrimination(unsigned int offset, unsigned int size, char *buf);
int NEC_GetClassification(unsigned int offset, unsigned int size, char *buf);
int NEC_FuzzySearchIndex(void *handle, int forward, int count, char *word);

int NEC_DictInit_Add(const char *file);                     /* 0: success */
int NEC_DictFinal_Add();
unsigned int NEC_GetEntryCount_Add();
unsigned int NEC_GetEntryIndexByHeadword_Add(const char *word, unsigned int flags);
int NEC_GetEntryByIndex_Add(unsigned int index, char *buf);

void *FuzzySearchInit(const char *word, void *handle);
void FuzzySearchFinal(void *handle);

/* Shared: the 诺亚词霸 dictionary file. */
int CBInit(const char *file);                           /* non-zero: success */
int CBSearchWordIndexByEnter(const char *word, unsigned int *index);

/* Shared: the history record. */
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
