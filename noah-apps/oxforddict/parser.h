/*
 * parser.h: OXParser, oxforddict's own entry parser (a ParserBase of
 * libdictDataParser): the headword, the phonetics and the definition of
 * an entry record as rich text.
 *
 * Reconstructed from the vendor binary (sizeof 16, ParserBase's).
 */
#ifndef PARSER_H
#define PARSER_H

#include "dictdataparser.h"

/* The entry record (OXGetWordContentByIndex). Names ours. */
struct OXEntry {
    char headword[128];             /* +0x000 */
    char phonetic[256];             /* +0x080 */
    char definition[1];             /* +0x180 to the end of the 0x538c buffer */
};

class OXParser : public ParserBase
{
public:
    OXParser(const QString &imageDir, int fontSize);
    virtual ~OXParser();
    /* m_parts: 1 the headword, 4 the phonetics, 2 the definition. */
    virtual QString Parse(const void *entry) const;
    virtual QString ParseHeadword(const char *s) const;
    QString ChangeCode(QString &s) const;
};

#endif
