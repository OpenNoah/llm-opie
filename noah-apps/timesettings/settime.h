// Sets the clock of the system and of the device, and has the alarms set again.
#ifndef SETTIME_H
#define SETTIME_H

#include <qdatetime.h>
#include <qcopchannel_qws.h>
#include <qpe/timeconversion.h>
#include <limits.h>
#include <stdlib.h>
#include <sys/time.h>
#include <time.h>

static inline void setSystemTime( const QDateTime &dt )
{
    if ( dt.isValid() ) {
        struct timeval tv;
        tv.tv_sec = TimeConversion::toUTC( dt );
        tv.tv_usec = 0;
        QDateTime last = TimeConversion::fromUTC( INT_MAX );    // RE: not used
        QDateTime now = QDateTime::currentDateTime();
        if ( tv.tv_sec != -1 )
            settimeofday( &tv, 0 );
        system( "/sbin/hwclock --systohc --utc" );
        // Back in time: the next alarms change
        if ( dt < now ) {
            system( "respondalarm" );
            system( "rcglalarm" );
        }
    }
}

#endif
