/*
 * gcparser.h: GCParser, the entry parser of 古汉语 (ancientchi,
 * DICT_ANCIENTCHI). The library's own header; the apps declare it in
 * dictdataparser.h.
 */
#ifndef GCPARSER_H
#define GCPARSER_H

#include "parserbase.h"

/* The entry record. Names ours. */
struct GCEntry {
    char headword[0x38];            /* +0x00 */
    char definition[1];             /* +0x38 to the end of the record */
};

class GCParser : public ParserBase
{
public:
    GCParser(const QString &imageDir, int fontSize);
    virtual ~GCParser();
    /* m_parts: 1 the headword, 2 the definition. */
    virtual QString Parse(const void *entry) const;
    virtual QString ParseHeadword(const char *s) const;
    QString DispParse(const void *entry) const;
    QString DispHeadwordParse(const void *entry) const;
    QString &ylBufferParse(QString &s) const;
};

#endif
