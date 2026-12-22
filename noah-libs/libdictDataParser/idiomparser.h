/*
 * idiomparser.h: IDIOMParser, the entry parser of the idiom dictionary
 * (DICT_IDIOM). The library's own header.
 */
#ifndef IDIOMPARSER_H
#define IDIOMPARSER_H

#include "parserbase.h"

class IDIOMParser : public ParserBase
{
public:
    /* m_parts defaults to 11 (1 | 2 | 8). */
    IDIOMParser(const QString &imageDir, int fontSize);
    virtual ~IDIOMParser();
    /* entry: the headword at +0x00, the pinyin at +0x24, the explanation
       at +0xa4. m_parts: 1 the headword, 8 the pinyin, 2 the explanation.
       A null entry gives "". */
    virtual QString Parse(const void *entry) const;
    virtual QString ParseHeadword(const char *s) const;
    /* U+818A is the cross-reference picture. */
    virtual QString CharToImageSrc(QChar c) const;
    QString ChangeCode(QString &s) const;
    /* U+0004 U+0008 U+818A becomes the cross-reference picture. */
    QString SetImages(QString &s) const;
    QString ExplainParse(const void *text) const;
};

#endif
