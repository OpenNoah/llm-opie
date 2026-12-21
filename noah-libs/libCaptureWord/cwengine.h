/*
 * cwengine.h: the libDictEngine functions and libdictDataParser classes that
 * only libCaptureWord uses (the 成语 and 现代汉语 lookups, the English
 * morphology, two headword helpers). Signatures follow libDictEngine's and
 * libdictDataParser's code; the parameter and member names are ours.
 *
 * Kept out of dictengine.h and dictdataparser.h on purpose: those headers
 * declare what the dictionary apps use, and with gcc 4.1 extra declarations
 * there change the apps' code (notes 21, "Declaration-count effect").
 */
#ifndef CWENGINE_H
#define CWENGINE_H

#include "dictengine.h"
#include "dictdataparser.h"

extern "C" {

/* 成语 (idiom): Idiom* over data/idiom.bin. */
int IdiomInit(const char *file);                        /* 1: success */
int IdiomSearchWordIndexByEnter(const char *word, unsigned int *index);  /* 1: found */
int IdiomGetWordContentByIndex(unsigned int index, char *buf);

/* 现代汉语 (XH): XH_* over data/NewXHSJ.bin. */
int XH_EngineInit(const char *file, int mode);          /* 0: success */
int XH_EngineUninit(bool flag, int mode);
int XH_GetIndexFromWord(const char *word, int flag);    /* -1: not found */
int XH_GetExplFromIndex(int index, int unused, char *buf);  /* 0: failure */

/* English morphology (data/Morphology.bin): the base form of an inflected
   word. */
int BxckInit(const char *file);                         /* 0: failure */
int BxckFinal();
int Bxck_GetOrigiwordByHeadword(const char *word, char *orig);  /* non-zero: found */

/* Headword helpers (with StartsWith in dictengine.h). */
bool EndsWith(const char *s, const char *suffix);
/* Compares headwords by the sort option (SetSortHeadWordOption); 0: equal. */
int WordCmp(const char *a, const char *b);

}

/* 成语 (idiom) entries; 16 bytes. */
class IDIOMParser : public ParserBase
{
public:
    IDIOMParser(const QString &imageDir, int fontSize);
    virtual ~IDIOMParser();
    virtual QString Parse(const void *entry) const;
    virtual QString ParseHeadword(const char *s) const;
    virtual QString CharToImageSrc(QChar c) const;
};

/* 现代汉语 (XH) entries; 20 bytes. */
class XHSYParser : public ParserBase
{
public:
    XHSYParser(const QString &imageDir, int fontSize);
    virtual ~XHSYParser();
    virtual QString Parse(const void *entry) const;
    virtual QString ParseHeadword(const char *s) const;
    virtual QString CharToImageSrc(QChar c) const;
    int m_rowFlag;                  /* +16 1 after construction; delRepeatedRowFlag
                                       updates it */
};

#endif
