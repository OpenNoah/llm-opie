/*
 * parsefactory.h: ParseFactory, the entry parser for a dictionary id. The
 * library's own header; the apps use dictdataparser.h.
 */
#ifndef PARSEFACTORY_H
#define PARSEFACTORY_H

#include "parserbase.h"

#include <dictquery.h>

class ParseFactory
{
public:
    /* A new parser for dict (the caller deletes it), with the pictures in
       $QPEDIR/pics/np1000/dict/; 0 for the dictionaries without one. */
    static ParserBase *Produce(E_NM_DICTNAME dict);
};

#endif
