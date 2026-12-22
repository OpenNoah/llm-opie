/*
 * chsparser.h: CHSParser, the entry parser of the Chinese dictionaries
 * (DICT_CONCISECE). The library's own header.
 */
#ifndef CHSPARSER_H
#define CHSPARSER_H

#include "parserbase.h"

/* The entry record. Names ours. */
struct CHSEntry {
    char headword[100];             /* +0 */
    char pinyin[100];               /* +100 pinyin letters as ASCII, between U+0007 marks */
    char explain[1];                /* +200 to the end of the record */
};

class CHSParser : public ParserBase
{
public:
    CHSParser(const QString &imageDir, int fontSize);
    virtual ~CHSParser();
    /* m_parts: 1 the headword, 8 the pinyin, 2 the explanation. */
    virtual QString Parse(const void *entry) const;
    virtual QString ParseHeadword(const char *s) const;
    QString parseExplain(char *s) const;
};

#endif
