/*
 * dictengine.h: the part of libDictEngine's C API that the dictionary apps
 * use, one section per dictionary, then the parts they share (the CB*
 * search of the 诺亚词霸 dictionary file, the headword helpers, the HR_*
 * history record, the WB* word book that libDictQueryClient uses). The
 * library ships without a header: the signatures follow the calls in the
 * vendor binaries, the parameter names are ours.
 */
#ifndef DICTENGINE_H
#define DICTENGINE_H

/* The library returns a narrower type than declared here for the apps, which
 * the o32 calls do not show (the callee extends the value); x86-64's leave
 * the upper bits undefined. */
#ifndef NOAH_NARROW
#if defined(__LP64__) || defined(_WIN64)
#define NOAH_NARROW(narrow, vendor) narrow
#else
#define NOAH_NARROW(narrow, vendor) vendor
#endif
#endif

extern "C" {

/* 汉英大辞典 (cedict): Lmce_* over Data/hydcd.bin. */
int Lmce_DictInit(const char *file);                    /* 0: success, else an error code (2..6) */
int Lmce_DictFinal();                                    /* result unused by cedict */
unsigned int Lmce_GetEntryCount();
unsigned int Lmce_GetEntryIndexByHeadword(const char *word, unsigned int flags);
int Lmce_GetEntryByIndex(unsigned int index, char *buf);   /* 0: failure */
int Lmce_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf);
NOAH_NARROW(unsigned char, int) Lmce_GetExampleCount(unsigned int offset);
int Lmce_GetExample(unsigned int offset, int index, unsigned int size, char *buf);
int Lmce_GetCompoundAttr(unsigned int index, unsigned int size, char *buf);
int Lmce_GetSeealsoAttr(unsigned int index, unsigned int size, char *buf);
void Lmce_ConvertString(char *dst, const char *src);

/* 新英汉 (newecdic): NEC_* over Data/NewNec.bin (the main dictionary) and
   NEC_*_Add over Data/NecBu.bin (the second one), the fuzzy search.
   Provisional: the newecdic reconstruction is in progress, signatures are
   from the first reading of the call sites. */
int NEC_DictInit(const char *file, const char *spdFile);  /* 0: success */
int NEC_DictFinal();
unsigned int NEC_GetEntryCount();
unsigned int NEC_GetEntryIndexByHeadword(const char *word, unsigned int flags);
int NEC_GetEntryByIndex(unsigned int index, char *buf);
int NEC_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf);
unsigned int NEC_GetDuplicatedEntryCount();             /* no argument: reads the engine's state */
NOAH_NARROW(unsigned char, int) NEC_GetDuplicatedEntryByIndex(unsigned int index, char *buf);
int NEC_GetDuplicatedHeadwordByIndex(unsigned int index, unsigned int size, char *buf);
NOAH_NARROW(unsigned char, int) NEC_GetExampleCount(unsigned int offset);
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

int NEC_DictInit_Add(const char *file);                     /* 1: success */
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

/* 古汉语 (ancientchi): GC* over Data/GuChnDic.bin. */
int GCInit(const char *file);                   /* 1: success (also when open), 0: failure */
void GCUnInit(void);
/* Up to count headwords of 51 bytes from index on (count * 51 <= size);
   returns the number of headwords. */
NOAH_NARROW(unsigned short, unsigned int) GCGetWordListByIndex(unsigned int index, unsigned short count, char *buf,
                                  unsigned int size);
int GCGetWordContentByIndex(unsigned int index, void *buf);   /* buf: 0x4e8 bytes */
int GCSearchWordIndexByEnter(const char *word, int flag, unsigned int *index);  /* 1: found */
/* Reads one byte (the attribute count at addr) into *num. 1: success. */
int GCGetAttrNum(long addr, unsigned short *num);
int GCGetAttrContent(long addr, unsigned short index, char *buf, unsigned short size);

/* 常备 (standingdic): STD_* over one of the Data/CB_*.bin lists at a time
   (STD_DictFinal before opening the next). */
int STD_DictInit(const char *file);
int STD_DictFinal();                            /* 0, 3 (not open) or 8 (fclose failed) */
unsigned int STD_GetEntryCount();               /* a 24-bit count; 0 when not open */
int STD_GetEntryByIndex(unsigned int index, char *buf);
int STD_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf);
unsigned int STD_GetEntryIndexByHeadword(const char *word, unsigned int flags);

/* 新科技 (newtech): NT* (English->Chinese) and NTCE* (Chinese->English) over
   data/NTechCE.bin. count and n are masked to 16 bits in the code. newtech calls
   all but NTCEGetWordByIndex and the NTFuzzySearch* trio, which are declared
   anyway; NTConvertString(char *dst, const char *src) is not. Both choices keep
   the declaration count good for newecdic and ancientchi (notes 21,
   "Declaration-count effect"). */
int NTInit(const char *file);
void NTUnInit(void);
/* Up to count headwords from index into buf (size bytes); returns how many. */
NOAH_NARROW(unsigned short, unsigned int) NTGetWordListByIndex(unsigned int index, unsigned short count, char *buf,
                                  unsigned int size);
int NTGetWordContentByIndex(unsigned int index, void *buf);
int NTSearchWordIndexByEnter(const char *word, int flag, unsigned int *index);
int NTGetWordByIndex(unsigned int index, char *buf, unsigned int size);
NOAH_NARROW(unsigned short, unsigned int) NTCEGetWordListByIndex(unsigned int index, unsigned short count, char *buf,
                                    unsigned int size);
int NTCEGetWordByIndex(unsigned int index, char *buf, unsigned int size);
int NTCEGetWordContentByIndex(unsigned int index, void *buf);
int NTCESearchWordIndexByEnter(const char *word, int flag, unsigned int *index);
/* The entry index of attribute n (1-based) of the entry at addr. */
int NTCEGetAttrIndex(long addr, unsigned short n, unsigned int *index);
int NTFuzzySearchInit(const char *word, FuzzySearchContext *ctx);   /* = FuzzySearchInit */
int NTFuzzySearchIndex(FuzzySearchContext *ctx, int backward, int size, char *word);
void NTFuzzySearchFinal(FuzzySearchContext *ctx);                 /* does nothing */

/* Oxford (oxforddict): OX*. Types from oxforddict's call sites (argument
   masking not yet checked against the library code). OXGetAttrDataByAddr
   and OXGetWordByIndex are exported too but not declared (no caller). */
int OXInit(const char *file);                   /* 0: failure */
void OXUnInit(void);
unsigned int OXGetWordCount(void);
/* Up to count headwords of 128 bytes from index on; returns their number. */
NOAH_NARROW(unsigned short, unsigned int) OXGetWordListByIndex(unsigned int index, unsigned short count, char *buf,
                                  unsigned int size);
/* buf: 0x538c bytes (headword[128], phonetic[256], definition). */
int OXGetWordContentByIndex(unsigned int index, void *buf);
int OXSearchWordIndexByEnter(const char *word, int flag, unsigned int *index);  /* 1: found */
/* The headword src in the form the input is compared with. */
void OXConvertString(char *dst, const char *src);
int OXFuzzySearchIndex(FuzzySearchContext *ctx, int backward, int size, char *word);

/* Shared: headword comparison. The sort option is a plain word (newtech sets
   0x100 around its prefix test, then restores it). */
int GetSortHeadWordOption(void);
void SetSortHeadWordOption(int option);
void PreprocHeadword(char *s);
/* 1 if s starts with prefix, else 0. bool: newtech returns it unconverted. */
bool StartsWith(const char *s, const char *prefix);

/* Shared: the 诺亚词霸 dictionary file. */
NOAH_NARROW(unsigned char, int) CBInit(const char *file);                           /* non-zero: success */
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

/* Word book (Settings/WordBook.bin): WB*. libDictQueryClient's newword dialog uses
   these (arities and argument widths from libDictEngine's code, return codes from
   newword's call sites). */
/* Word book: 0 English, 1 Chinese (AddWordToNewWord's first argument: newecdic
   passes 0, cedict and ancientchi 1). */
enum E_WB_Dict {
    WB_DICT_ENGLISH = 0,
    WB_DICT_CHINESE = 1
};

/* A word book entry: the dictionary and the entry index (6 bytes, packed:
   the index is stored unaligned at +2). */
struct tagWord {
    unsigned short wDict;
    unsigned int dwIndex;
} __attribute__((packed));

/* WB* return codes seen here (names ours). */
#define WB_NODEFAULT    14      /* WBGetDefaultGroup: no default group */
#define WB_EXIST        17      /* WBAddWordToGroup: the word is already in the group */
#define WB_OK           22

/* Group names are 32-byte strings. */
#define WB_NAME_LEN     32

int WBInit(const char *file);
int WBUnInit(void);
int WBGetGroupNum(E_WB_Dict dict, unsigned short *num);
int WBCreateNewGroup(E_WB_Dict dict, const char *name);
int WBGetDefaultGroup(E_WB_Dict dict, char *name, unsigned short size);
/* Up to num names of WB_NAME_LEN bytes into buf (size bytes); *count: names read. */
int WBReadGroupList(E_WB_Dict dict, unsigned short num, unsigned short *count, char *buf, unsigned int size);
int WBGetTotalNumOfGroup(E_WB_Dict dict, const char *group, unsigned short *total);
int WBAddWordToGroup(E_WB_Dict dict, const char *group, tagWord *word);
}

#endif
