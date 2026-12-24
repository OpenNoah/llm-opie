// Date and time with conversion from and to text.
#ifndef MYDATE_H
#define MYDATE_H

#include <qdatetime.h>
#include <qstring.h>

class MyDate : public QDate
{
public:
    MyDate();
    MyDate( int y, int m, int d );
    MyDate( QDate date );
    virtual ~MyDate();
    // format: y..y, m..m and d..d are replaced, "yyyy-mm-dd"
    QString toString( const char *format );
    // "2008-01-31", also with '.' or '/'
    static QDate StringToDate( const QString &s );
};

class MyTime : public QTime
{
public:
    MyTime();
    MyTime( int h, int m, int s );
    MyTime( QTime time );
    ~MyTime();
    // format: h..h, m..m and s..s are replaced, "hh:mm:ss"
    QString toString( const char *format );
    // "HH:MM:SS"
    static QTime StringToTime( const QString &s );
    static void StringToTime( MyTime &time, const QString &s );
};

#endif
