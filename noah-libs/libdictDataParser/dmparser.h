/*
 * dmparser.h: DMParser, the entry parser of DICT_CARTON. The library's own
 * header.
 */
#ifndef DMPARSER_H
#define DMPARSER_H

#include "parserbase.h"

class DMParser : public ParserBase
{
public:
    DMParser(const QString &imageDir, int fontSize);
    virtual ~DMParser();
    /* entry: the headword at +0x000, the phonetics at +0x0d0 (ASCII
       between U+0003 marks), the definition at +0x1ca. m_parts: 1 the
       headword, 4 the phonetics, 2 the definition. */
    virtual QString Parse(const void *entry) const;
    virtual QString ParseHeadword(const char *s) const;
};

#endif
