/*
 * dictdataparser.h: the part of libdictDataParser that the dictionary apps
 * use (the entry parsers: LmceParser for 汉英大辞典 (cedict), NECEntryParser
 * for 新英汉 (newecdic), GCParser for 古汉语 (ancientchi)). The library ships without a header: the classes
 * follow the library's symbols and vtables, the parameter names are ours.
 * (engspirit's own dictdataparser.h declares only the static
 * ParserBase::ParsePhonetic.)
 */
#ifndef DICTDATAPARSER_H
#define DICTDATAPARSER_H

#include <qstring.h>
#include <dictquery.h>

/* vtable order from libdictDataParser's _ZTV10ParserBase. */
class ParserBase
{
public:
    /* oxforddict's OXParser derives from ParserBase directly. */
    ParserBase(const QString &imageDir, int fontSize);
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
    /* Returns s. No app calls it; declared (as are GCParser's Disp* functions)
       because the declaration count decides gcc's code in newecdic and ancientchi
       (see notes 21). */
    static QString &ParseInlinePinyin(QString &s, QChar mark);
#ifdef DICTDATAPARSER_COLORPINYIN
    /* Returns s (idiomdic passes mark QChar(0x07)). Only for idiomdic (idmparser.h
       defines the macro): declared for all, it changes gcc's code in ancientchi,
       lmdd_dict, newecdic and idiomdic's own copyright.cpp (the
       declaration-count effect, notes 21). */
    static QString &ParseInlineColorPinyin(QString &s, QChar mark);
#endif
    /* s converted from the dictionary's own GBK escapes; returned by value
       (oxforddict). */
    static QString ParseGbkToUnicode(QString &s);
    /* Returns s (oxforddict passes mark QChar(0x03), b FALSE). */
    static QString &ParseInlinePhonetic(QString &s, QChar mark, bool b);
protected:
    QString m_imageDir;             /* +4 */
public:
    int m_fontSize;                 /* +8 */
#ifdef __LP64__
    int m_parts;
#else
    long m_parts;                   /* +12 bit mask of the entry parts Parse renders (tested
                                       for 1, 2, 8, ...); 31 by default. long as in the
                                       library: gcc's aliasing keeps int and long apart,
                                       and oxforddict's Parse needs that */
#endif
};

/* 16 bytes. */
class LmceParser : public ParserBase
{
public:
    LmceParser(const QString &imageDir, int fontSize);
    QString ParseExample(QString s) const;
    QString ParseCompound(const char *s) const;
};

/* newecdic: the 新英汉 entry parser (ParseFactory::Produce(DICT_NEC)
   returns one); its destructor is inline (W in the library). */
class NECEntryParser : public ParserBase
{
public:
    NECEntryParser(const QString &imageDir, int fontSize);
    virtual QString Parse(const void *entry) const;
    virtual QString ParseHeadword(const char *s) const;
    virtual QString NecParseAttribute(const void *attr) const;
};

/* ancientchi: the 古汉语 entry parser (ParseFactory::Produce(DICT_ANCIENTCHI)
   returns one). 16 bytes; the vtable has its own destructor, Parse and
   ParseHeadword, the rest ParserBase's. */
class GCParser : public ParserBase
{
public:
    GCParser(const QString &imageDir, int fontSize);
    virtual ~GCParser();
    virtual QString Parse(const void *entry) const;
    virtual QString ParseHeadword(const char *s) const;
    QString DispParse(const void *entry) const;
    QString DispHeadwordParse(const void *entry) const;
    /* ParserBase::ParseInlinePinyin(s, QChar(0x0007)); returns s. */
    QString &ylBufferParse(QString &s) const;
};

class ParseFactory
{
public:
    static ParserBase *Produce(E_NM_DICTNAME dict);
};

#endif
