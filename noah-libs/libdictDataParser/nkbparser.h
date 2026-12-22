/*
 * nkbparser.h: NkbParser, the entry parser of DICT_NEWSTANDARD. The
 * library's own header.
 */
#ifndef NKBPARSER_H
#define NKBPARSER_H

#include "parserbase.h"

class NkbParser : public ParserBase
{
public:
    NkbParser(const QString &imageDir, int fontSize);
    virtual ~NkbParser();
    /* entry: the headword at +0x000, the phonetics (ASCII between U+0003
       marks) at +0x21d, the definition at +0x31d. m_parts: 1 the headword,
       4 the phonetics, 2 the definition. */
    virtual QString Parse(const void *entry) const;
};

#endif
