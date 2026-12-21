/*
 * dictdataparser.h: the part of libdictDataParser that cedict uses (the
 * entry parser of the 汉英大辞典 data). The library ships without a header:
 * the classes follow the library's symbols and vtables, the parameter names
 * are ours. (engspirit's dictdataparser.h declares only the static
 * ParserBase::ParsePhonetic.)
 */
#ifndef CEDICT_DICTDATAPARSER_H
#define CEDICT_DICTDATAPARSER_H

#include <qstring.h>

/* vtable order from libdictDataParser's _ZTV10ParserBase. */
class ParserBase
{
public:
    virtual ~ParserBase();
    virtual QString Parse(const void *entry) const;
    virtual QString ParseHeadword(const char *s) const;
    virtual QString StripHeadword(const QString &s) const;
    virtual QString ParseDefinition(const char *s) const;
    virtual QString CharToImageSrc(QChar c) const;
    virtual void MarkImages(QString &s) const;
    virtual void MarkPhonetic(QString &s) const;
    virtual void MarkItalic(QString &s) const;
    virtual void MarkBreak(QString &s) const;
protected:
    QString m_imageDir;             /* +4 */
public:
    int m_fontSize;                 /* +8 */
    int m_parts;                    /* +12 bit mask of the entry parts Parse renders (tested
                                       for 1, 2, 8, ...); 31 by default */
};

/* 16 bytes. */
class LmceParser : public ParserBase
{
public:
    LmceParser(const QString &imageDir, int fontSize);
    QString ParseExample(QString s) const;
    QString ParseCompound(const char *s) const;
};

#endif
