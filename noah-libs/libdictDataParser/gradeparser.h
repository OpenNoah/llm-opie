/*
 * gradeparser.h: GradeParser, the entry parser of DICT_GRADE (ids 20). The
 * library's own header.
 */
#ifndef GRADEPARSER_H
#define GRADEPARSER_H

#include "parserbase.h"

class GradeParser : public ParserBase
{
public:
    GradeParser(const QString &imageDir, int fontSize);
    virtual ~GradeParser();
    /* entry: the headword at +0x000, the phonetics at +0x100 (ASCII, or
       already GBK in square brackets), the definition at +0x1ff. m_parts:
       1 the headword, 4 the phonetics, 2 the definition. */
    virtual QString Parse(const void *entry) const;
    virtual QString ParseHeadword(const char *s) const;
    virtual QString MarkBold(QString &s) const;
    /* Replaces the control characters U+000B..U+001F (the data's private
       letters) by their private-use code points. */
    QString &doHeadwordReplace(QString &s) const;
};

#endif
