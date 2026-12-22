/*
 * xhsyparser.h: XHSYParser, the entry parser of DICT_MODERNCHI and
 * DICT_CHIDIC (20 bytes). The library's own header.
 */
#ifndef XHSYPARSER_H
#define XHSYPARSER_H

#include "parserbase.h"

class XHSYParser : public ParserBase
{
public:
    /* m_parts defaults to 11 (1 | 2 | 8), m_delEnglish to 1. */
    XHSYParser(const QString &imageDir, int fontSize);
    virtual ~XHSYParser();
    /* entry: the headword at +0x00, the pinyin at +0x7c, the explanation
       at +0xd6. m_parts: 1 the headword, 8 the pinyin, 2 the explanation.
       A null entry gives "". */
    virtual QString Parse(const void *entry) const;
    virtual QString ParseHeadword(const char *s) const;
    /* U+A7C6 is the cross-reference picture. */
    virtual QString CharToImageSrc(QChar c) const;
    /* Removes the {...} groups (English, nested braces counted). */
    QString delEnglish(QString &s) const;
    /* Drops leading line breaks and folds runs of them into one. */
    QString delRepeatedRowFlag(QString &s) const;
    /* m_delEnglish 0: the braces become spaces; else the English goes and
       the line breaks fold. Line breaks become <br>. */
    QString ChangeLing(QString &s) const;
    /* Drops the U+0002/U+0006/U+0008 marks; U+0007 pinyin. */
    QString TransitFlag(QString &s) const;
    /* U+0004 U+A7C6 becomes the cross-reference picture. */
    QString SetImages(QString &s) const;
    QString ExplainParse(const void *text) const;

    int m_delEnglish;               /* +16 */
};

#endif
