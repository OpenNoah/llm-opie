/*
 * lmddparser.h: PROVISIONAL local declaration of libdictDataParser's
 * LmddEntryParser (the 朗文当代 entry parser; ParseFactory::Produce(DICT_LMDD)
 * returns one), until dictdataparser.h has it (requested). Members from
 * the library's symbols and lmdd_dict's uses; the data member names are
 * ours.
 */
#ifndef LMDDPARSER_H
#define LMDDPARSER_H

#include "dictdataparser.h"

class LmddEntryParser : public ParserBase
{
public:
    LmddEntryParser(const QString &imageDir, int fontSize);
    virtual QString Parse(const void *entry) const;
    virtual QString ParseHeadword(const char *s) const;
    virtual QString ParseDefinition(const char *s) const;
    int m_reserved;                 /* +0x10 */
    int m_explain;                  /* +0x14 the explanations shown: 0 bilingual,
                                       1 Chinese, 2 English (the entry window's
                                       button) */
};

#endif
