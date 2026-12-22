/*
 * longmanentryparser.h: LongmanEntryParser, the entry parser of the
 * Longman dictionaries (DICT_LONGMAN, DICT_ECDIC, DICT_GRAPHIC,
 * DICT_LONGMAN2; 24 bytes). The library's own header; the destructor is
 * inline (W in the library).
 */
#ifndef LONGMANENTRYPARSER_H
#define LONGMANENTRYPARSER_H

#include "parserbase.h"

class LongmanEntryParser : public ParserBase
{
public:
    /* m_parts defaults to 23 (1 | 2 | 4 | 16), m_flag to 1, m_ling to 0. */
    LongmanEntryParser(const QString &imageDir, int fontSize);
    virtual ~LongmanEntryParser() {}
    /* entry: the headword at +0x020, the phonetics at +0x21e, the part of
       speech at +0x31d, the definition at +0x41c. m_parts: 1 the
       headword, 4 the phonetics, 16 the part of speech, 2 the
       definition. A null entry gives QString::null. */
    virtual QString Parse(const void *entry) const;
    virtual QString ParseHeadword(const char *s) const;
    virtual QString ParseDefinition(const char *s) const;
    /* U+A7C3 example, U+FEE2 cross-reference, U+FEE1 compare, U+FEE0
       antonym pictures. */
    virtual QString CharToImageSrc(QChar c) const;
    virtual QString MarkImages(QString &s) const;
    virtual QString &MarkPhonetic(QString &s) const;
    virtual QString MarkItalic(QString &s) const;
    virtual QString MarkBreak(QString &s) const;
    /* The text between two U+0004 marks in bold. */
    virtual QString MarkBold(QString &s) const;
    /* m_ling 0: drops the U+0006/U+0007 marks; 1 (U+0006) or 2 (U+0007):
       drops the text between two such marks (and a tab after it). */
    virtual QString ChangeLing(QString &s) const;

    /* Replaces U+000B..U+001F by the private-use letters (unused). */
    QString &doHeadwordReplace(QString &s) const;
    QString ParseStudyNotes(const char *s) const;
    QString ParseAttribute(const char *s) const;
    QString ParsePOS(const char *s) const;

    int m_flag;                     /* +16, 1; not read by the library */
    int m_ling;                     /* +20 */
};

#endif
