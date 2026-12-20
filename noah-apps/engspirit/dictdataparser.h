/*
 * dictdataparser.h: the part of libdictDataParser that engspirit uses. The
 * library ships without a header: the signature follows the vendor
 * binary's import, the parameter name is ours.
 */
#ifndef DICTDATAPARSER_H
#define DICTDATAPARSER_H

#include <qstring.h>

class ParserBase
{
public:
    /* The dictionary's phonetic coding as displayable text. */
    static QString ParsePhonetic(const char *s);
};

#endif
