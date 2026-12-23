#ifndef NK2COMMON_H
#define NK2COMMON_H

// The NK2 pictures directory, a file static in most NK2 objects (the vendor's header name is
// not known).

#include <qstring.h>
#include <stdlib.h>

static QString NK2_PICS_PATH = QString( getenv( "OPIEDIR" ) ) + "/pics/np1000/nk2pub/";

#endif // NK2COMMON_H
