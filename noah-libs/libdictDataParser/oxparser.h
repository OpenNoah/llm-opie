/*
 * oxparser.h: OXParser, the library's entry parser of the Oxford
 * dictionary (DICT_OXFORD; 16 bytes). The library's own header; oxforddict
 * has an OXParser of its own (noah-apps/oxforddict/parser.h).
 */
#ifndef OXPARSER_H
#define OXPARSER_H

#include "parserbase.h"

/* The entry record. Names ours. */
struct OXEntry {
    char headword[128];             /* +0x000 */
    char phonetic[256];             /* +0x080 */
    char definition[1];             /* +0x180 to the end of the record */
};

class OXParser : public ParserBase
{
public:
    OXParser(const QString &imageDir, int fontSize);
    virtual ~OXParser();
    /* m_parts: 1 the headword, 4 the phonetics, 2 the definition. */
    virtual QString Parse(const void *entry) const;
    virtual QString ParseHeadword(const char *s) const;
};

#endif
