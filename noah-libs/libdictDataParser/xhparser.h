/*
 * xhparser.h: libdictDataParser's 现代汉语 (modernchi) entry parser for the
 * apps. A header of its own, as lmddparser.h: only modernchi uses it, and
 * declared in dictdataparser.h it could change other apps (the
 * declaration-count effect, notes 21). Not xhsyparser.h: that is the
 * library's own header of the class (with all its members).
 */
#ifndef XHPARSER_H
#define XHPARSER_H

#include "dictdataparser.h"

/* ParseFactory::Produce(DICT_MODERNCHI / DICT_CHIDIC) returns one; modernchi
   constructs it directly. 20 bytes. Only the members modernchi uses (the
   vtable is complete: the class overrides just these three; its non-virtual
   helpers are in xhsyparser.h). The data member name is ours, as in
   xhsyparser.h. */
class XHSYParser : public ParserBase
{
public:
    XHSYParser(const QString &imageDir, int fontSize);
    virtual ~XHSYParser();
    virtual QString Parse(const void *entry) const;
    virtual QString ParseHeadword(const char *s) const;
    virtual QString CharToImageSrc(QChar c) const;
    int m_delEnglish;               /* +0x10 1 after construction: the English
                                       ({...}) is removed and the line breaks
                                       fold (modernchi's Chinese-only text); 0:
                                       the braces become spaces (bilingual) */
};

#endif
