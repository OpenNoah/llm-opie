/*
 * lmceparser.h: LmceParser, the entry parser of the Longman
 * Chinese-English dictionary (cedict, DICT_LMCE; 16 bytes). The library's
 * own header; the apps declare it in dictdataparser.h.
 */
#ifndef LMCEPARSER_H
#define LMCEPARSER_H

#include "parserbase.h"

class LmceParser : public ParserBase
{
public:
    LmceParser(const QString &imageDir, int fontSize);
    virtual ~LmceParser();
    /* entry: the headword at +0x000, the phonetic at +0x08f, the pinyin
       at +0x273, the definition at +0x457. m_parts: 1 the headword, 8 the
       phonetic and pinyin, 2 the definition. */
    virtual QString Parse(const void *entry) const;
    virtual QString ParseHeadword(const char *s) const;
    /* U+A7C3 example, U+FEE2 cross-reference pictures. */
    virtual QString CharToImageSrc(QChar c) const;

    /* ParserBase::ParseGbkToUnicode(s). */
    QString ChangeCode(QString &s) const;
    /* Not virtual: hides ParserBase::StripHeadword (unused). */
    QString StripHeadword(QString s) const;
    QString MarkSeealsoImages(QString s) const;
    QString MarkExampleImages(QString s) const;
    /* Not virtual: hides ParserBase::ParseDefinition. */
    QString ParseDefinition(const void *s) const;
    QString ParseExample(QString s) const;
    QString ParseCompound(const char *s) const;
};

#endif
