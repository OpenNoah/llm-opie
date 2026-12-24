#include <iostream>
#include <qregexp.h>
#include "mydate.h"

MyDate::MyDate()
{
}

MyDate::~MyDate()
{
}

MyDate::MyDate( int y, int m, int d )
    : QDate( y, m, d )
{
}

MyDate::MyDate( QDate date )
    : QDate( date.year(), date.month(), date.day() )
{
}

QDate MyDate::StringToDate( const QString &s )
{
    int i = s.find( QRegExp( "[/.-]" ), 5 );
    return QDate( s.mid( 0, 4 ).toInt(), s.mid( 5, i - 5 ).toInt(), s.mid( i + 1, 2 ).toInt() );
}

QString MyDate::toString( const char *format )
{
    QString s( format );
    s.replace( QRegExp( "y.*y", FALSE ), QString::number( year() ) );
    if ( month() < 10 )
        s.replace( QRegExp( "m.*m", FALSE ), "0" + QString::number( month() ) );
    else
        s.replace( QRegExp( "m.*m", FALSE ), QString::number( month() ) );
    if ( day() < 10 )
        s.replace( QRegExp( "d.*d", FALSE ), "0" + QString::number( day() ) );
    else
        s.replace( QRegExp( "d.*d", FALSE ), QString::number( day() ) );
    return s;
}

MyTime::MyTime()
{
}

MyTime::~MyTime()
{
}

MyTime::MyTime( int h, int m, int s )
    : QTime( h, m, s )
{
}

MyTime::MyTime( QTime time )
    : QTime( time.hour(), time.minute(), time.second() )
{
}

void MyTime::StringToTime( MyTime &time, const QString &s )
{
    int h = s.mid( 0, 2 ).toInt();
    int m = s.mid( 3, 2 ).toInt();
    int sec = s.mid( 6, 2 ).toInt();
    if ( QTime::isValid( h, m, sec ) )
        time.setHMS( h, m, sec );
}

QTime MyTime::StringToTime( const QString &s )
{
    return QTime( s.mid( 0, 2 ).toInt(), s.mid( 3, 2 ).toInt(), s.mid( 6, 2 ).toInt() );
}

QString MyTime::toString( const char *format )
{
    QString s( format );
    if ( hour() < 10 )
        s.replace( QRegExp( "h.*h", FALSE ), "0" + QString::number( hour() ) );
    else
        s.replace( QRegExp( "h.*h", FALSE ), QString::number( hour() ) );
    if ( minute() < 10 )
        s.replace( QRegExp( "m.*m", FALSE ), "0" + QString::number( minute() ) );
    else
        s.replace( QRegExp( "m.*m", FALSE ), QString::number( minute() ) );
    if ( second() < 10 )
        s.replace( QRegExp( "s.*s", FALSE ), "0" + QString::number( second() ) );
    else
        s.replace( QRegExp( "s.*s", FALSE ), QString::number( second() ) );
    return s;
}
