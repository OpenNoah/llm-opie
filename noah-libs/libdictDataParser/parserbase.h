/*
 * parserbase.h: ParserBase, the base of the entry parsers (16 bytes). The
 * library's own header; the apps use dictdataparser.h. Virtuals in the vtable's
 * order (_ZTV10ParserBase). MarkPhonetic returns its argument, the other
 * Mark* functions a marked copy (the apps' header declares them void; the
 * return type is not in the mangled name). The static helpers convert the dictionaries' inline escapes (pinyin,
 * phonetic symbols, GBK private characters).
 */
#ifndef PARSERBASE_H
#define PARSERBASE_H

#include <qstring.h>

class ParserBase
{
public:
    ParserBase(const QString &imageDir, int fontSize);
    virtual ~ParserBase();
    virtual QString Parse(const void *entry) const;
    virtual QString ParseHeadword(const char *s) const;
    virtual QString StripHeadword(const QString &s) const;
    virtual QString ParseDefinition(const char *s) const;
    virtual QString CharToImageSrc(QChar c) const;
    virtual QString MarkImages(QString &s) const;
    virtual QString &MarkPhonetic(QString &s) const;
    virtual QString MarkItalic(QString &s) const;
    virtual QString MarkBreak(QString &s) const;

    static QString ParseGbkToUnicode(QString &s);
    static QString RepaceHTMLSpecialChar(const QString &s);
    static QString ParsePinyin(const QString &s);
    static QString &ParseInlineColorPinyin(QString &s, QChar mark);
    static QString &ParseInlinePinyin(QString &s, QChar mark);
    static QString ParsePinyin(const char *s);
    static QString ParsePhonetic(const QString &s);
    static QString &ParseInlinePhonetic(QString &s, QChar mark, bool b);
    static QString ParsePhonetic(const char *s);

protected:
    /* Whether Parse renders the part (see below). */
    bool HasPart(long part) const;

    QString m_imageDir;             /* +4 */
public:
    int m_fontSize;                 /* +8 */
#ifdef __LP64__
    int m_parts;                    /* as in the public header (dictdataparser.h) */
#else
    long m_parts;                   /* +12 bit mask of the entry parts Parse renders; 31 */
#endif
};

/* All the bits of part set in m_parts. An inline function: gcc folds
   (m_parts & 1) == 1 written in place to a nonzero test, and the vendor's
   Parse functions compare with 1 (andi; li 1; beq) and lay out their blocks
   as this gives. */
inline bool ParserBase::HasPart(long part) const
{
    return (m_parts & part) == part;
}

#endif
