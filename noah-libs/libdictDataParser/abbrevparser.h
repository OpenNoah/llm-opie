/*
 * abbrevparser.h: AbbrevParser, the entry parser of the abbreviation
 * dictionary (abbrevdic). The library's own header.
 */
#ifndef ABBREVPARSER_H
#define ABBREVPARSER_H

#include "parserbase.h"

class AbbrevParser : public ParserBase
{
public:
    AbbrevParser(const QString &imageDir, int fontSize);
    virtual ~AbbrevParser();
    /* entry: as EngEngParser's (the headword at +0x000, the phonetics at
       +0x080, the definition at +0x100). m_parts: 1 the headword, 4 the
       phonetics, 2 the definition. */
    virtual QString Parse(const void *entry) const;
    virtual QString MarkBold(QString &s) const;
};

#endif
