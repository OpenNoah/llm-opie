/*
 * changbeiparser.h: CHANGBEIParser, the entry parser of 常备 (standingdic,
 * DICT_CB_*): the entry list in g_wCBDict picks the layout. The library's
 * own header.
 */
#ifndef CHANGBEIPARSER_H
#define CHANGBEIPARSER_H

#include "parserbase.h"

/* The 常备 list ParseFactory::Produce was last asked for (an E_NM_DICTNAME). */
extern unsigned short g_wCBDict;

class CHANGBEIParser : public ParserBase
{
public:
    CHANGBEIParser(const QString &imageDir, int fontSize);
    virtual ~CHANGBEIParser();
    /* entry: the headword at +0, the text at +128. */
    virtual QString Parse(const void *entry) const;
    QString MarkBold(QString &s) const;
};

#endif
