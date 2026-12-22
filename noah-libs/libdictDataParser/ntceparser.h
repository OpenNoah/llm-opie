/*
 * ntceparser.h: NTCEParser, the entry parser of 新科技's Chinese-English
 * part (newtech, DICT_NEWTECH2). The library's own header.
 */
#ifndef NTCEPARSER_H
#define NTCEPARSER_H

#include "parserbase.h"

/* The entry record. Names ours. */
struct NTCEEntry {
    char headword[0x81];            /* +0x00 */
    unsigned char attrCount;        /* +0x81 the number of equivalents */
    long attrAddr;                  /* +0x82 where they are (NTCEGetAttrIndex) */
} __attribute__((packed));

class NTCEParser : public ParserBase
{
public:
    NTCEParser(const QString &imageDir, int fontSize);
    virtual ~NTCEParser();
    /* m_parts: 1 the headword, 2 the equivalents (one per line). */
    virtual QString Parse(const void *entry) const;
    virtual QString ParseHeadword(const char *s) const;
};

#endif
