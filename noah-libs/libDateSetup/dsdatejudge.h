// The range of dates the dialog allows: 1901 to 2100.
#ifndef DSDATEJUDGE_H
#define DSDATEJUDGE_H

#include <qdatetime.h>
#include "dstypes.h"

class DSDateJudge
{
public:
    static bool isValid( const QDate &date );
    static bool isValidYear( INT32 year );
    static bool isValidMonth( INT32 month );
    static bool isMinYear( const QDate &date );
    static bool isMaxYear( const QDate &date );
    static INT32 getMaxYear();
    static INT32 getMinYear();
};

#endif
