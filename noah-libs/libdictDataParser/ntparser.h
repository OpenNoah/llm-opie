/*
 * ntparser.h: NTParser, the entry parser of 新科技 (newtech, DICT_NEWTECH).
 * The library's own header.
 */
#ifndef NTPARSER_H
#define NTPARSER_H

#include "parserbase.h"

/* The entry record. Names ours. */
struct NTEntry {
    char headword[0x80];            /* +0x00 */
    char phonetic[0x50];            /* +0x80 phonetic symbols as ASCII */
    char definition[1];             /* +0xd0 to the end of the record */
};

class NTParser : public ParserBase
{
public:
    NTParser(const QString &imageDir, int fontSize);
    virtual ~NTParser();
    /* m_parts: 1 the headword, 4 the phonetics, 2 the definition. */
    virtual QString Parse(const void *entry) const;
    virtual QString ParseHeadword(const char *s) const;
};

#endif
