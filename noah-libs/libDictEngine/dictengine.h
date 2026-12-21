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
unsigned int NEC_GetDuplicatedEntryCount();             /* no argument: reads the engine's state */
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

/* Fuzzy (wildcard) search: FuzzySearchInit compiles word ('*' and '?'
   wildcards) into a PCRE pattern; NEC_FuzzySearchIndex steps through the
   matching entries. The caller allocates the context (newecdic mallocs it).
   Layout from libDictEngine's FuzzySearchInit/Final/NEC_FuzzySearchIndex
   (disassembly); field names ours. */
struct FuzzySearchContext {
    unsigned char active;       /* +0x000 set when the pattern compiled */
    char prefix[255];           /* +0x001 word up to the first wildcard */
    void *re;                   /* +0x100 compiled pattern (pcre *) */
    unsigned int total;         /* +0x104 matches found so far */
    unsigned int first;         /* +0x108 entry index of the first match */
    unsigned int current;       /* +0x10c where NEC_FuzzySearchIndex continues */
    unsigned char end;          /* +0x110 no more matches */
    unsigned int highest;       /* +0x111 highest entry index counted in total */
} __attribute__((packed));      /* 277 bytes */

/* Next (backward 0) or previous (backward 1) match: returns its entry index
   or -1, and copies its headword into word (strlen bytes, no NUL) unless it
   is longer than size. */
int NEC_FuzzySearchIndex(FuzzySearchContext *ctx, int backward, int size, char *word);

int NEC_DictInit_Add(const char *file);                     /* 0: success */
int NEC_DictFinal_Add();
unsigned int NEC_GetEntryCount_Add();
unsigned int NEC_GetEntryIndexByHeadword_Add(const char *word, unsigned int flags);
int NEC_GetEntryByIndex_Add(unsigned int index, char *buf);

/* Clears ctx and compiles word. 0: success, 1: bad pattern, -1: out of memory. */
int FuzzySearchInit(const char *word, FuzzySearchContext *ctx);
void FuzzySearchFinal(FuzzySearchContext *ctx);              /* frees the pattern */

/* 分级词典 (gradedic): GRADE_* over Data/FenJDict.bin. Every call but DictInit
   takes the grade level first (1..16; 0: all levels). */
int GRADE_DictInit(const char *file);           /* 1: already open, 0: fopen failed */
unsigned int GRADE_GetEntryCount(unsigned int grade);
unsigned int GRADE_GetEntryIndexByHeadword(unsigned int grade, const char *word,
                                           unsigned int flags);
int GRADE_GetEntryByIndex(unsigned int grade, unsigned int index, char *buf);
int GRADE_GetHeadwordByIndex(unsigned int grade, unsigned int index, unsigned int size,
                             char *buf);
/* As NEC_FuzzySearchIndex, within the grade. */
int GRADE_FuzzySearchIndex(unsigned int grade, FuzzySearchContext *ctx, int backward,
                           int size, char *word);

/* 常备 (standingdic): STD_* over one of the Data/CB_*.bin lists at a time
   (STD_DictFinal before opening the next). */
int STD_DictInit(const char *file);
int STD_DictFinal();                            /* 0, 3 (not open) or 8 (fclose failed) */
unsigned int STD_GetEntryCount();               /* a 24-bit count; 0 when not open */
int STD_GetEntryByIndex(unsigned int index, char *buf);
int STD_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf);
unsigned int STD_GetEntryIndexByHeadword(const char *word, unsigned int flags);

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
