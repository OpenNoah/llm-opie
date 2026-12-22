/*
 * lmddentryparser.h: LmddEntryParser, the entry parser of 朗文当代
 * (lmdd_dict, DICT_LMDD; 24 bytes). The library's own header; lmdd_dict
 * declares it in lmddparser.h. The destructor is inline (W in the
 * library).
 */
#ifndef LMDDENTRYPARSER_H
#define LMDDENTRYPARSER_H

#include "parserbase.h"

class LmddEntryParser : public ParserBase
{
public:
    /* m_flag 1, m_explain 0; m_parts keeps ParserBase's default. */
    LmddEntryParser(const QString &imageDir, int fontSize);
    virtual ~LmddEntryParser() {}
    /* entry: the headword at +0x000, the phonetic at +0x100, the other
       definitions at +0x200, the definition at +0x400, the study notes
       at +0x4a50. m_parts: 1 the headword, 4 the phonetic, 16 the other
       definitions and the notes, 2 the definition. A null entry gives
       QString::null. */
    virtual QString Parse(const void *entry) const;
    virtual QString ParseHeadword(const char *s) const;
    virtual QString ParseDefinition(const char *s) const;
    /* U+0001 example, U+0008 collocation pictures. */
    virtual QString CharToImageSrc(QChar c) const;
    virtual QString MarkImages(QString &s) const;
    virtual QString &MarkPhonetic(QString &s) const;
    virtual QString MarkItalic(QString &s) const;
    virtual QString MarkBreak(QString &s) const;
    /* The definition as plain text, GBK bytes as Latin-1 (see the
       quirk). */
    virtual QString ParseExplainForPinyin(const char *s);
    /* The text between two U+0004 marks in bold. */
    virtual QString MarkBold(QString &s) const;
    /* m_explain 0: drops the U+0006/U+0007 marks; 1 (U+0006) or 2
       (U+0007): drops the text between two such marks (and a tab after
       it). */
    virtual QString ChangeLing(QString &s) const;

    /* Replaces U+000B..U+001F by the private-use letters. */
    QString &doHeadwordReplace(QString &s) const;
    QString ParseStudyNotes(const char *s) const;
    QString ParseOtherDefinition(const char *s) const;
    QString ParsePOS(const char *s) const;
    /* The phonetic symbols between U+0003 marks. */
    QString ParsePhoneticInHead(QString &s) const;
    static QString ParsePhonetic(const char *s);
    /* Drops the "[...]" parts. */
    QString FilterExplain(QString &s);

    int m_flag;                     /* +16, 1; not read by the library */
    int m_explain;                  /* +20 */
};

#endif
