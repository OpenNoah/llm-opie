/*
 * lmddparser.h: libdictDataParser's 朗文当代 (Longman) entry parser. A header of its
 * own rather than a class in dictdataparser.h: declared there it changed gcc's code
 * for newecdic's necpropertywnd.o and newtech's display.o (the declaration-count
 * effect, notes 21; hdrcheck.sh 2026-12-22), and only lmdd_dict uses it.
 */
#ifndef LMDDPARSER_H
#define LMDDPARSER_H

#include "dictdataparser.h"

/* lmdd_dict: the 朗文当代 entry parser (ParseFactory::Produce(DICT_LMDD) returns
   one; lmdd_dict also constructs it directly). 24 bytes; the destructor is inline
   (W in the library). Only the overrides lmdd_dict calls are declared: the class
   also overrides CharToImageSrc, MarkImages, MarkPhonetic, MarkItalic and
   MarkBreak, and adds three virtuals of its own after ParserBase's
   (ParseExplainForPinyin(const char *), MarkBold(QString &) const and
   ChangeLing(QString &) const, each returning a QString). Declaring them changed
   lmdd_dict's code (the declaration-count effect, notes 21); the vtable is the
   library's either way. The data member names are ours. */
class LmddEntryParser : public ParserBase
{
public:
    LmddEntryParser(const QString &imageDir, int fontSize);
    virtual QString Parse(const void *entry) const;
    virtual QString ParseHeadword(const char *s) const;
    virtual QString ParseDefinition(const char *s) const;
    int m_flag;                     /* +0x10 1 after construction */
    int m_explain;                  /* +0x14 the explanations shown: 0 bilingual (the
                                       constructor's value), 1 Chinese, 2 English */
};

#endif
