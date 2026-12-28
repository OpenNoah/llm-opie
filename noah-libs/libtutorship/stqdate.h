// A date, a time, and both together, that can be written with a pattern (libtutorship.so).
#ifndef STQDATE_H
#define STQDATE_H

#include <qdatetime.h>
#include <qstring.h>

class STQDate : public QDate
{
public:
    STQDate();
    STQDate(int y, int m, int d);
    STQDate(QDate date);
    virtual ~STQDate();

    QString toString(const char *pattern);
    static QDate StringToDate(const QString &s);
};

class STQTime : public QTime
{
public:
    STQTime();
    STQTime(int h, int m, int s);
    STQTime(QTime time);
    virtual ~STQTime();

    QString toString(const char *pattern);
};

class STQDateTime : public QDateTime
{
public:
    STQDateTime();
    STQDateTime(const QDate &date);
    STQDateTime(const QDate &date, const QTime &time);
    STQDateTime(const STQDateTime &dt);
    STQDateTime(const QDateTime &dt);
    ~STQDateTime();

    static STQDateTime currentDateTime();
    QString format(const QString &pattern);
};

#endif
