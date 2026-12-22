/*
 * idmparser.h: libdictDataParser's idiom (idiomdic) entry parser for the
 * apps. A header of its own, as xhparser.h: only idiomdic uses it. Not
 * idiomparser.h: that is the library's own header of the class (with all its
 * members).
 */
#ifndef IDMPARSER_H
#define IDMPARSER_H

/* ParserBase::ParseInlineColorPinyin (see dictdataparser.h; include this header
   before any other that includes dictdataparser.h). */
#define DICTDATAPARSER_COLORPINYIN
#include "dictdataparser.h"

/* idiomdic constructs it directly. 16 bytes. Only the members idiomdic uses
   (the vtable is complete: the class overrides just the destructor and these
   three; its non-virtual helpers are in idiomparser.h). m_parts: 1 the
   headword, 8 the pinyin, 2 the explanation (11 after construction). */
class IDIOMParser : public ParserBase
{
public:
    IDIOMParser(const QString &imageDir, int fontSize);
    virtual ~IDIOMParser();
    virtual QString Parse(const void *entry) const;     /* entry: an IdiomEntry (idiomengine.h) */
    virtual QString ParseHeadword(const char *s) const;
    virtual QString CharToImageSrc(QChar c) const;
};

#endif
