/*
 * meta.c: Meta_*, one interface to the dictionaries for the search across all
 * of them (searchall). A dictionary is a number (below); it is opened by the
 * first call that needs it, from the directory given to Meta_DictInit, or from
 * a fixed path if it is an additional one (动漫词典, 插图词典). It has no file of
 * its own. Names of variables, parameters, fields and constants are ours.
 */
#include "engine.h"

/* The dictionaries. The numbers 12, 19, 36, 41 and 43 are known and have
   none; all others are unknown. */
enum MetaDict {
    META_LMDD = 1,              /* longmandd.bin */
    META_LMEC = 2,              /* longman.bin */
    META_NEC = 3,               /* NewNec.bin, NecSpd.bin */
    META_NKB = 4,               /* NewKeBiao.bin */
    META_EE = 6,                /* EngEng.bin */
    META_XH = 7,                /* NewXHSJ.bin, words */
    META_IDIOM = 8,             /* idiom.bin */
    META_ZD = 9,                /* NewXHSJ.bin, characters */
    META_GC = 10,               /* GuChnDic.bin */
    META_LMCE = 11,             /* hydcd.bin */
    META_GRADE = 20,            /* 20 to 35: the grades of FenJDict.bin */
    META_GRADE_END = 36,
    META_ABBREV = 38,           /* breviary.bin */
    META_NT = 39,               /* NTechCE.bin */
    META_NTCE = 40,             /* the same, Chinese-English */
    META_NMD = 42,
    META_CT = 44,               /* pictures for longman.bin */
    META_COUNT = 58
};

/* A record of Meta_SearchWord (0x108 bytes). */
struct MetaWord {
    unsigned int dict;
    char unused[0x80];          /* not set */
    unsigned int index;         /* +0x84 */
    char word[0x80];            /* +0x88 */
} __attribute__((packed));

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

/* The engines. */
int BxckInit(const char *file);
int BxckFinal(void);
int LmddInit(const char *file);
void LmddUnInit(void);
unsigned int LmddSearchWordIndexByEnter(const char *word, int flag);
int LmddGetWordByIndex(unsigned int index, char *buf, unsigned int size);
int LmddGetWordContentByIndex(unsigned int index, void *entry, unsigned int size);
int Lmec_DictInit(const char *file);
void Lmec_DictFinal(void);
int Lmec_GetEntryByIndex(unsigned int index, void *entry);
int Lmec_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf);
unsigned int Lmec_GetEntryIndexByHeadword(const char *word, int nearest);
unsigned int Lmec_GetVersionIndexBySortIndex(unsigned int sort);
int NEC_DictInit(const char *file, const char *spdFile);
int NEC_DictFinal(void);
int NEC_GetEntryByIndex(unsigned int index, void *entry);
int NEC_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf);
unsigned int NEC_GetEntryIndexByHeadword(const char *word, int nearest);
int Nkb_DictInit(const char *file);
int Nkb_DictFinal(void);
int Nkb_GetEntryByIndex(unsigned int index, void *entry);
int Nkb_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf);
unsigned int Nkb_GetEntryIndexByHeadword(const char *word, int nearest);
int EE_EngineInit(const char *file);
int EE_EngineUninit(void);
int EE_GetEntryByIndex(unsigned int index, void *entry);
int EE_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf);
int EE_GetIndexByHeadword(const char *word, int nearest, unsigned int *index);
int XH_EngineInit(const char *file, int mode);
int XH_EngineUninit(unsigned char flags, int mode);
int XH_GetExplFromIndex(unsigned int index, int headOnly, void *entry);
unsigned int XH_GetWordHeadFromIndex(unsigned int index, unsigned int size, char *buf);
int XH_GetSortIndexFromWord(const char *word, int flag);
int XH_GetVersIndexFromSortIndex(unsigned int index);
int XH_CompareWord(const char *a, const char *b);
int ZD_GetExplFromIndex(unsigned short index, int headOnly, void *entry);
unsigned int ZD_GetWordHeadFromIndex(unsigned int index, unsigned int size, char *buf);
int ZD_GetIndexFromWord(const char *word, int flag);
int IdiomInit(const char *file);
int IdiomGetWordContentByIndex(unsigned int index, void *entry);
int IdiomGetWordByIndex_meta(unsigned int index, char *buf, unsigned int size);
int IdiomSearchWordIndexByEnter(const char *word, unsigned int *index);
int GCInit(const char *file);
void GCUnInit(void);
int GCGetWordContentByIndex(unsigned int index, void *entry);
int GCGetWordByIndex(unsigned int index, char *buf, unsigned int size);
int GCSearchWordIndexByEnter(const char *word, int flag, unsigned int *index);
void CHSUnInit(void);
int Lmce_DictInit(const char *file);
int Lmce_DictFinal(void);
int Lmce_GetEntryByIndex(unsigned int index, void *entry);
int Lmce_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf);
unsigned int Lmce_GetSortIndexByHeadword(const char *word, int nearest);
unsigned int Lmce_GetVersIndexFromSortIndex(unsigned int sort);
int Lmce_CompareWord(const char *a, const char *b);
int GRADE_GetEntryByIndex(unsigned int grade, unsigned int index, void *entry);
int GRADE_GetHeadwordByIndex(unsigned int grade, unsigned int index, unsigned int size, char *buf);
unsigned int GRADE_GetEntryIndexByHeadword(unsigned int grade, const char *word, int nearest);
int ABBREV_EngineInit(const char *file);
int ABBREV_GetEntryByIndex(unsigned int index, void *entry);
int ABBREV_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf);
int ABBREV_GetIndexByHeadword(const char *word, int nearest, unsigned int *index);
int NTInit(const char *file);
void NTUnInit(void);
int NTGetWordContentByIndex(unsigned int index, void *entry);
int NTGetWordByIndex(unsigned int index, char *buf, unsigned int size);
int NTSearchWordIndexByEnter(const char *word, int flag, unsigned int *index);
int NTCEGetWordContentByIndex(unsigned int index, void *entry);
int NTCEGetWordByIndex(unsigned int index, char *buf, unsigned int size);
int NTCESearchWordIndexByEnter(const char *word, int flag, unsigned int *index);
int NMD_EngineInit(const char *file);
int NMD_EngineUninit(void);
int NMD_GetDataByIndex(unsigned short index, int wordOnly, void *data);
int NMD_GetIndexByWordHead(const char *word, unsigned char exact);
int CT_EngineInit(const char *file);
int CT_EngineUninit(void);
NOAH_NARROW(unsigned short, int) CT_GetLmecIndexByIndex(unsigned short index);
int CT_GetIndexByLmecIndex(unsigned short index, unsigned short *pos);
/* Without the parameter: with a prototype Meta_SearchWord gets another frame
   than the vendor's. */
void WipeScript();              /* (char *s) */

/* The titles and the directory of the files. Vendor quirk: the titles do not
   follow the numbers above; up to 汉英词典 title[n] is that of n + 1 (新英汉,
   title[2], is NEC, 3), later there is no fixed distance. In the vendor's file
   the two are next to each other in .data although path is empty. */
static struct {
    char title[44][0x80];
    char path[0x100];
} s_meta = {
    {
        "简明汉英", "朗文双解", "新英汉", "新课标", "英汉词典", "英英词典", "现汉双语", "成语双解",
        "汉语字典", "古汉语", "汉英词典", "常备词典", "分类百科", "小学", "高频", "初中",
        "高中", "四级", "六级", "研究生", "托福", "雅思", "GRE", "GMAT",
        "新课标", "自建词典", "生词库", "网络词典", "新科技", "新科技汉英", "专业词典", "动漫词典",
        "图解词典", "插图词典", "日汉", "汉日", "韩汉", "汉韩", "俄汉", "汉俄",
        "德汉", "汉德", "法汉", "汉法"
    }
};

unsigned int Meta_GetVersIndexBySorIndex(enum MetaDict dict, unsigned int sort);
int Meta_GetDictTitle(enum MetaDict dict, unsigned int size, char *buf);
void Meta_FreeEntry(enum MetaDict dict, void *entry);
static int MetaDictInit(enum MetaDict dict);
void *Meta_GetEntryByIndex(enum MetaDict dict, int unused, unsigned int index);
static int MetaGetHeadword(enum MetaDict dict, int unused, unsigned int index, unsigned int size, char *buf);
int Meta_GetHeadwordByIndex(enum MetaDict dict, int unused, unsigned int index, unsigned int size, char *buf);
unsigned int Meta_SearchWord(int chinese, char *word, unsigned int max, struct MetaWord *list);
int Meta_DictFinal(void);
int Meta_DictInit(const char *path);
static inline unsigned int MetaSearch(enum MetaDict dict, const char *word);
static inline int MetaSameWord(enum MetaDict dict, char *a, char *b);
static inline int MetaHasLanguage(int chinese, enum MetaDict dict);

/* The place of word in the order of the dictionary, -1 if it is not there. */
static inline unsigned int MetaSearch(enum MetaDict dict, const char *word)
{
    unsigned int index = 0;
    unsigned short pos = 0;
    unsigned int i;

    switch (dict) {
    case META_LMDD:
        return LmddSearchWordIndexByEnter(word, 0);
    case META_LMEC:
        return Lmec_GetEntryIndexByHeadword(word, 0);
    case META_NEC:
        return NEC_GetEntryIndexByHeadword(word, 0);
    case META_NKB:
        return Nkb_GetEntryIndexByHeadword(word, 0);
    case META_EE:
        EE_GetIndexByHeadword(word, 0, &index);
        return index;
    case META_XH:
        index = XH_GetSortIndexFromWord(word, 1);
        return index;
    case META_IDIOM:
        if (IdiomSearchWordIndexByEnter(word, &index) != 1)
            return -1;
        return index;
    case META_ZD:
        index = ZD_GetIndexFromWord(word, 1);
        return index;
    case META_GC:
        if (GCSearchWordIndexByEnter(word, 1, &index) == 0)
            index = -1;
        return index;
    case META_LMCE:
        return Lmce_GetSortIndexByHeadword(word, 0);
    case META_ABBREV:
        ABBREV_GetIndexByHeadword(word, 0, &index);
        return index;
    case META_NT:
        if (NTSearchWordIndexByEnter(word, 1, &index) == 0)
            index = -1;
        return index;
    case META_NTCE:
        if (NTCESearchWordIndexByEnter(word, 1, &index) == 0)
            index = -1;
        return index;
    case META_NMD:
        index = NMD_GetIndexByWordHead(word, 1);
        return index;
    case META_CT:
        i = Lmec_GetEntryIndexByHeadword(word, 0);
        if (CT_GetIndexByLmecIndex(i, &pos) != 3)
            return -1;
        return pos;
    case 12:
    case 19:
    case 36:
    case 41:
    case 43:
        return -1;
    default:
        if (dict >= META_GRADE && dict < META_GRADE_END)
            return GRADE_GetEntryIndexByHeadword(dict - META_GRADE, word, 0);
        return -1;
    }
}

/* Are the two words the same for the dictionary? Vendor quirk: for NKB both
   are changed (WipeScript), a being the word given to Meta_SearchWord. */
static inline int MetaSameWord(enum MetaDict dict, char *a, char *b)
{
    unsigned int option;
    int same;

    switch (dict) {
    case META_LMDD:
        option = GetSortHeadWordOption();
        SetSortHeadWordOption(0x200);
        same = WordCmp(a, b) == 0;
        SetSortHeadWordOption(option);
        return same;
    case META_LMEC:
        option = GetSortHeadWordOption();
        SetSortHeadWordOption(0x40);
        same = WordCmp(a, b) == 0;
        SetSortHeadWordOption(option);
        return same;
    case META_NEC:
        option = GetSortHeadWordOption();
        SetSortHeadWordOption(4);
        same = WordCmp(a, b) == 0;
        SetSortHeadWordOption(option);
        return same;
    case META_NKB:
        WipeScript(a);
        WipeScript(b);
        return WordCmp(a, b) == 0;
    case META_XH:
    case META_ZD:
        return XH_CompareWord(a, b) == 0;
    case META_LMCE:
        return Lmce_CompareWord(a, b) == 0;
    case META_NT:
        option = GetSortHeadWordOption();
        SetSortHeadWordOption(0x100);
        same = WordCmp(a, b) == 0;
        SetSortHeadWordOption(option);
        return same;
    default:
        return StrCmpIgnoreCase(a, b) == 0;
    }
}

/* Is the dictionary one of those searched for words of the language? */
static inline int MetaHasLanguage(int chinese, enum MetaDict dict)
{
    switch (chinese) {
    case 0:
        switch (dict) {
        case META_LMDD:
        case META_NEC:
        case META_NKB:
        case META_EE:
        case META_ABBREV:
        case META_NT:
        case META_NMD:
            return 1;
        default:
            return 0;
        }
    case 1:
        switch (dict) {
        case META_XH:
        case META_IDIOM:
        case META_GC:
        case META_LMCE:
        case META_NTCE:
            return 1;
        default:
            return 0;
        }
    default:
        return 0;
    }
}

/* path: the directory of the dictionaries with a slash at the end, 256 bytes
   (all are copied). Returns 0, 1 (no path) or 9 (no Morphology.bin). */
int Meta_DictInit(const char *path)
{
    char file[0x100] = "";

    if (path == 0)
        return 1;
    memcpy(s_meta.path, path, sizeof(s_meta.path));
    strcat(file, s_meta.path);
    strcat(file, "Morphology.bin");
    if (BxckInit(file) == 0)
        return 9;
    return 0;
}

/* Returns not 0, 0 on failure. */
int Meta_GetHeadwordByIndex(enum MetaDict dict, int unused, unsigned int index, unsigned int size, char *buf)
{
    if (MetaDictInit(dict) == 0)
        return 0;
    return MetaGetHeadword(dict, unused, index, size, buf);
}

/* Closes the dictionaries. Vendor quirk: not those of IdiomInit and
   ABBREV_EngineInit, which stay open. */
int Meta_DictFinal(void)
{
    BxckFinal();
    LmddUnInit();
    Lmec_DictFinal();
    NEC_DictFinal();
    Nkb_DictFinal();
    NTUnInit();
    EE_EngineUninit();
    XH_EngineUninit(0, 1);
    XH_EngineUninit(0, 2);
    XH_EngineUninit(0, 3);
    GCUnInit();
    CHSUnInit();
    Lmce_DictFinal();
    NMD_EngineUninit();
    CT_EngineUninit();
    return 0;
}

/* The entries for word (chinese: 0 English, 1 Chinese) in all dictionaries, up
   to 10 of each and max in all. Returns their number. Residual, 119 lines:
   the order of blocks (the vendor has the return and the jump through the
   table of MetaSearch further back), the branch targets that follow from it,
   and the call for META_EE and META_ABBREV, which gcc merges in ours and not
   in the vendor's. Checked: the harness runs 39 of the 44 branch directions, identical; the
   other five are the grades and META_CT, which MetaHasLanguage excludes. */
unsigned int Meta_SearchWord(int chinese, char *word, unsigned int max, struct MetaWord *list)
{
    unsigned int count = 0;
    unsigned int dict;
    unsigned int sort;
    unsigned int index;
    unsigned int n;

    if (*word && max) {
        for (dict = 0; dict < META_COUNT && count < max; dict++) {
            if (!MetaHasLanguage(chinese, dict))
                continue;
            if (MetaDictInit(dict) == 0)
                continue;
            sort = MetaSearch(dict, word);
            if (sort == -1)
                continue;
            index = Meta_GetVersIndexBySorIndex(dict, sort);
            memset(list[count].word, 0, sizeof(list[count].word));
            if (MetaGetHeadword(dict, 0, index, sizeof(list[count].word), list[count].word) == 0)
                continue;
            list[count].index = index;
            list[count].dict = dict;
            n = count + 1;
            sort++;
            while (n < max) {
                index = Meta_GetVersIndexBySorIndex(dict, sort);
                if (MetaGetHeadword(dict, 0, index, sizeof(list[n].word), list[n].word) == 0)
                    break;
                if (!MetaSameWord(dict, word, list[n].word))
                    break;
                list[n].index = index;
                list[n].dict = dict;
                n++;
                if (n == count + 10)
                    break;
                sort++;
            }
            count = n;
        }
    }
    return count;
}

/* Opens a dictionary, if it is not open. Returns 1, 0 on failure. Vendor
   quirk: for the grades it opens FenJDict.bin with the engine of longman.bin,
   so GRADE_* works only if the application has opened that itself. */
static int MetaDictInit(enum MetaDict dict)
{
    char file[0x100] = "";
    char file2[0x100] = "";
    int r;
    int r2;
    int ok;

    switch (dict) {
    case META_LMDD:
        strcat(file, s_meta.path);
        strcat(file, "longmandd.bin");
        return LmddInit(file) == 1;
    case META_LMEC:
        strcat(file, s_meta.path);
        strcat(file, "longman.bin");
        return Lmec_DictInit(file) == 1;
    case META_NEC:
        strcat(file, s_meta.path);
        strcat(file, "NewNec.bin");
        strcat(file2, s_meta.path);
        strcat(file2, "NecSpd.bin");
        return NEC_DictInit(file, file2) == 0;
    case META_NKB:
        strcat(file, s_meta.path);
        strcat(file, "NewKeBiao.bin");
        return Nkb_DictInit(file) == 0;
    case META_EE:
        strcat(file, s_meta.path);
        strcat(file, "EngEng.bin");
        return EE_EngineInit(file) == 0;
    case META_XH:
        strcat(file, s_meta.path);
        strcat(file, "NewXHSJ.bin");
        return XH_EngineInit(file, 1) == 0;
    case META_IDIOM:
        strcat(file, s_meta.path);
        strcat(file, "idiom.bin");
        return IdiomInit(file) == 1;
    case META_ZD:
        strcat(file, s_meta.path);
        strcat(file, "NewXHSJ.bin");
        return XH_EngineInit(file, 3) == 0;
    case META_GC:
        strcat(file, s_meta.path);
        strcat(file, "GuChnDic.bin");
        return GCInit(file) == 1;
    case META_LMCE:
        strcat(file, s_meta.path);
        strcat(file, "hydcd.bin");
        return Lmce_DictInit(file) == 0;
    case META_ABBREV:
        strcat(file, s_meta.path);
        strcat(file, "breviary.bin");
        return ABBREV_EngineInit(file) == 0;
    case META_NT:
    case META_NTCE:
        strcat(file, s_meta.path);
        strcat(file, "NTechCE.bin");
        return NTInit(file) == 1;
    case META_NMD:
        memset(file, 0, sizeof(file));
        strcpy(file, "/mnt/UsrDisk/辞典/其他辞典/动漫词典/动漫词典.bin");
        if (NMD_EngineInit(file) == 0)
            return 1;
        memset(file, 0, sizeof(file));
        strcpy(file, "/mnt/mmc/辞典/其他辞典/动漫词典/动漫词典.bin");
        return NMD_EngineInit(file) == 0;
    case META_CT:
        strcat(file, s_meta.path);
        strcat(file, "longman.bin");
        r = Lmec_DictInit(file);
        memset(file, 0, sizeof(file));
        strcpy(file, "/mnt/UsrDisk/辞典/插图词典/插图词典.ctd");
        return (CT_EngineInit(file) == 0) & (r == 1);
    case 12:
    case 19:
    case 36:
    case 41:
    case 43:
        return 0;
    default:
        if (dict >= META_GRADE && dict < META_GRADE_END) {
            strcat(file, s_meta.path);
            strcat(file, "FenJDict.bin");
            return Lmec_DictInit(file) == 1;
        }
        return 0;
    }
}

/* The entry of a dictionary in new memory (its layout is that of the engine),
   0 if the dictionary cannot be opened. Vendor quirks: malloc and the engine
   are not checked; and the memory for Lmec_GetEntryByIndex, which or-s values
   into it, is not cleared. */
void *Meta_GetEntryByIndex(enum MetaDict dict, int unused, unsigned int index)
{
    void *entry;
    unsigned int i;

    if (MetaDictInit(dict) == 0)
        return 0;
    entry = 0;
    switch (dict) {
    case META_LMDD:
        entry = malloc(0x93a4);
        LmddGetWordContentByIndex(index, entry, 0x93a4);
        break;
    case META_LMEC:
        entry = malloc(0x141c);
        Lmec_GetEntryByIndex(index, entry);
        break;
    case META_NEC:
        entry = malloc(0xf0d);
        NEC_GetEntryByIndex(index, entry);
        break;
    case META_NKB:
        entry = malloc(0x705);
        Nkb_GetEntryByIndex(index, entry);
        break;
    case META_EE:
        entry = malloc(0x980);
        EE_GetEntryByIndex(index, entry);
        break;
    case META_XH:
        entry = malloc(0x3270);
        memset(entry, 0, 0x3270);
        XH_GetExplFromIndex(index, 0, entry);
        break;
    case META_IDIOM:
        entry = malloc(0x620);
        memset(entry, 0, 0x620);
        IdiomGetWordContentByIndex(index, entry);
        break;
    case META_ZD:
        entry = malloc(0x3270);
        memset(entry, 0, 0x3270);
        ZD_GetExplFromIndex(index, 0, entry);
        break;
    case META_GC:
        entry = malloc(0x4e8);
        GCGetWordContentByIndex(index, entry);
        break;
    case META_LMCE:
        entry = malloc(0x1457);
        memset(entry, 0, 0x1457);
        Lmce_GetEntryByIndex(index, entry);
        break;
    case META_ABBREV:
        entry = malloc(0x900);
        ABBREV_GetEntryByIndex(index, entry);
        break;
    case META_NT:
        entry = malloc(0x2d0);
        NTGetWordContentByIndex(index, entry);
        break;
    case META_NTCE:
        entry = malloc(0x86);
        NTCEGetWordContentByIndex(index, entry);
        break;
    case META_NMD:
        entry = malloc(0x99a);
        memset(entry, 0, 0x99a);
        NMD_GetDataByIndex(index, 0, entry);
        break;
    case META_CT:
        i = CT_GetLmecIndexByIndex(index);
        entry = malloc(0x141c);
        Lmec_GetEntryByIndex(i, entry);
        break;
    case 12:
    case 19:
    case 36:
    case 41:
    case 43:
        break;
    default:
        if (dict >= META_GRADE && dict < META_GRADE_END) {
            entry = malloc(0x141c);
            GRADE_GetEntryByIndex(dict - META_GRADE, index, entry);
        }
    }
    return entry;
}

/* Frees what Meta_GetEntryByIndex returned. */
void Meta_FreeEntry(enum MetaDict dict, void *entry)
{
    switch (dict) {
    case 12:
    case 19:
    case 36:
    case 41:
    case 43:
        return;
    default:
        if (dict >= 20 && dict < 36) {
            free(entry);
            return;
        }
        if (dict >= 46 && dict < 56)
            return;
    case 2:
    case 3:
    case 4:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 38:
    case 39:
    case 40:
    case 42:
    case 44:
        free(entry);
    }
}

/* Returns not 0, 0 on failure. */
static int MetaGetHeadword(enum MetaDict dict, int unused, unsigned int index, unsigned int size, char *buf)
{
    char data[0x99a];
    int i;

    if (buf == 0)
        return 0;
    memset(buf, 0, size);
    switch (dict) {
    case META_LMDD:
        return LmddGetWordByIndex(index, buf, size) != 0;
    case META_LMEC:
        return Lmec_GetHeadwordByIndex(index, size, buf) != 0;
    case META_NEC:
        return NEC_GetHeadwordByIndex(index, size, buf);
    case META_NKB:
        return Nkb_GetHeadwordByIndex(index, size, buf);
    case META_EE:
        if (EE_GetHeadwordByIndex(index, size, buf) != 0)
            return 0;
        return strlen(buf);
    case META_XH:
        return XH_GetWordHeadFromIndex(index, size, buf);
    case META_IDIOM:
        return IdiomGetWordByIndex_meta(index, buf, size) == 1;
    case META_ZD:
        return ZD_GetWordHeadFromIndex(index, size, buf);
    case META_GC:
        return GCGetWordByIndex(index, buf, size) == 1;
    case META_LMCE:
        return Lmce_GetHeadwordByIndex(index, size, buf);
    case META_ABBREV:
        if (ABBREV_GetHeadwordByIndex(index, size, buf) != 0)
            return 0;
        return strlen(buf);
    case META_NT:
        return NTGetWordByIndex(index, buf, size) == 1;
    case META_NTCE:
        return NTCEGetWordByIndex(index, buf, size) == 1;
    case META_NMD:
        if (NMD_GetDataByIndex(index, 1, data) == -1)
            return 0;
        memcpy(buf, data, size);
        return 1;
    case META_CT:
        i = CT_GetLmecIndexByIndex(index);
        if (i == -1)
            return 0;
        return Lmec_GetHeadwordByIndex(i, size, buf);
    case 12:
    case 19:
    case 36:
    case 41:
    case 43:
        return 0;
    default:
        if (dict >= META_GRADE && dict < META_GRADE_END)
            return GRADE_GetHeadwordByIndex(dict - META_GRADE, index, size, buf);
        return 0;
    }
}

/* Returns the length of the title, 0 on failure. Vendor quirk: size is only
   compared with 0, and dict is not checked. */
int Meta_GetDictTitle(enum MetaDict dict, unsigned int size, char *buf)
{
    if (size == 0 || buf == 0)
        return 0;
    strcpy(buf, s_meta.title[dict]);
    return strlen(buf);
}

unsigned int Meta_GetVersIndexBySorIndex(enum MetaDict dict, unsigned int sort)
{
    switch (dict) {
    case META_XH:
        return XH_GetVersIndexFromSortIndex(sort);
    case META_LMCE:
        return Lmce_GetVersIndexFromSortIndex(sort);
    case META_LMEC:
        return Lmec_GetVersionIndexBySortIndex(sort);
    default:
        return sort;
    }
}
