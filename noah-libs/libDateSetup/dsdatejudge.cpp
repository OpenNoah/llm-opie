#include "dsdatejudge.h"

#define MIN_YEAR 1901
#define MAX_YEAR 2100

bool DSDateJudge::isValidMonth( INT32 month )
{
    return month >= 1 && month <= 12;
}

INT32 DSDateJudge::getMinYear()
{
    return MIN_YEAR;
}

INT32 DSDateJudge::getMaxYear()
{
    return MAX_YEAR;
}

bool DSDateJudge::isMaxYear( const QDate &date )
{
    return date.year() == MAX_YEAR;
}

bool DSDateJudge::isMinYear( const QDate &date )
{
    return date.year() == MIN_YEAR;
}

bool DSDateJudge::isValidYear( INT32 year )
{
    if ( !QDate::isValid( year, 1, 1 ) )
        return FALSE;
    return year >= MIN_YEAR && year <= MAX_YEAR;
}

bool DSDateJudge::isValid( const QDate &date )
{
    if ( !date.isValid() )
        return FALSE;
    INT32 year = date.year();
    return year >= MIN_YEAR && year <= MAX_YEAR;
}
