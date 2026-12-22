/*
 * necentryparser.h: NECEntryParser, the entry parser of 新英汉 (newecdic,
 * DICT_NEC). The library's own header; the destructor is inline (W in the
 * library), as in the apps' dictdataparser.h.
 */
#ifndef NECENTRYPARSER_H
#define NECENTRYPARSER_H

#include "parserbase.h"

class NECEntryParser : public ParserBase
{
public:
    NECEntryParser(const QString &imageDir, int fontSize);
    virtual ~NECEntryParser() {}
    /* entry: the headword at +0x00, the phonetics at +0x85, from +0xc1 the
       ParserBase entry (the definition). m_parts: 1 the headword, 4 the
       phonetics, 2 the definition. A null entry gives QString::null. */
    virtual QString Parse(const void *entry) const;
    virtual QString ParseHeadword(const char *s) const;
    /* An attribute text (GBK): line breaks, italics and inline phonetics. */
    virtual QString NecParseAttribute(const void *attr) const;
};

#endif
