// The range of dates the device allows: 1980 to 2099.
#ifndef DSDATEJUDGE_H
#define DSDATEJUDGE_H

#include <qdatetime.h>
#include "dstypes.h"

#define MIN_YEAR 1980
#define MAX_YEAR 2099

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
