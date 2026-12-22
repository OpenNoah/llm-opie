/*
 * engengparser.h: EngEngParser, the entry parser of the English-English
 * dictionary (DICT_EEDIC). The library's own header.
 */
#ifndef ENGENGPARSER_H
#define ENGENGPARSER_H

#include "parserbase.h"

class EngEngParser : public ParserBase
{
public:
    EngEngParser(const QString &imageDir, int fontSize);
    virtual ~EngEngParser();
    /* entry: the headword at +0x000, the phonetics at +0x080 (ASCII, or
       already GBK in square brackets), the definition at +0x100. m_parts:
       1 the headword, 4 the phonetics, 2 the definition. */
    virtual QString Parse(const void *entry) const;
    virtual QString ParseHeadword(const char *s) const;
    virtual QString MarkBold(QString &s) const;
};

#endif
