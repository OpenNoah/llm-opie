/*
 * mulparser.h: libdictDataParser's parser of the multi-language dictionary
 * (多国语, *.lan) for apps. A header of its own, as lmddparser.h (the
 * declaration-count effect, notes 21); only searchall uses it.
 * (mullangparser.h is the library's own header, over its own ParserBase.)
 */
#ifndef MULPARSER_H
#define MULPARSER_H

#include "dictdataparser.h"

/* 16 bytes; ParseFactory::Produce does not create one. Only the overrides
   that searchall calls are declared; the class also overrides MarkItalic and
   adds static functions. */
class MulLangParser : public ParserBase
{
public:
    MulLangParser(const QString &imageDir, int fontSize);
    virtual ~MulLangParser();
    /* entry: a MulEntry (metaengine.h) */
    virtual QString Parse(const void *entry) const;
    virtual QString ParseHeadword(const char *s) const;
};

#endif
