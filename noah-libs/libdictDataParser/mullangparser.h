/*
 * mullangparser.h: MulLangParser, the entry parser of the multilingual
 * dictionary (DICT_MULTINATIONAL); ParseFactory::Produce does not create
 * it. The library's own header.
 */
#ifndef MULLANGPARSER_H
#define MULLANGPARSER_H

#include "parserbase.h"

class MulLangParser : public ParserBase
{
public:
    MulLangParser(const QString &imageDir, int fontSize);
    virtual ~MulLangParser();
    /* entry: a language letter ('J'..'S', a 4-byte word) at +0x000, the
       headword at +0x004, the phonetics at +0x068, the definition at
       +0x1e8; for 'L'/'M' (GBK with embedded UTF-16) the byte counts at
       +0x068 (headword), +0x06c (definition) and +0x070 (phonetics, then
       at +0x074). m_parts: 1 the headword, 4 the phonetics, 2 the
       definition. */
    virtual QString Parse(const void *entry) const;
    virtual QString ParseHeadword(const char *s) const;
    /* The text between two U+0004 marks in italics. */
    virtual QString MarkItalic(QString &s) const;
    /* GBK text (len bytes, 0: up to the NUL) where the pairs between two
       mark bytes are the language's letters (s_mulSpecial). b: a mark is
       two bytes, mark and NUL. */
    static QString ParseMulSpecial(char *s, int len, char mark, bool b);
    /* len bytes of UTF-16 with GBK runs between two uniMark words, the
       GBK runs with ParseMulSpecial runs between two special words. */
    static QString ParseGBKEmbededUnicode(unsigned char *s, int len, unsigned short uniMark,
                                          unsigned short special);
};

#endif
