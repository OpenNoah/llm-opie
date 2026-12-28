// A date, a time, and both together, that can be written with a pattern (libqview.so).
#ifndef VMQDATE_H
#define VMQDATE_H

#include <qdatetime.h>
#include <qstring.h>

class VMQDate : public QDate
{
public:
    VMQDate();
    VMQDate(int y, int m, int d);
    VMQDate(QDate date);
    virtual ~VMQDate();

    QString toString(const char *pattern);
    static QDate StringToDate(const QString &s);
};

class VMQTime : public QTime
{
public:
    VMQTime();
    VMQTime(int h, int m, int s);
    VMQTime(QTime time);
    virtual ~VMQTime();

    QString toString(const char *pattern);
};

class VMQDateTime : public QDateTime
{
public:
    VMQDateTime();
    VMQDateTime(const QDate &date);
    VMQDateTime(const QDate &date, const QTime &time);
    VMQDateTime(const VMQDateTime &dt);
    VMQDateTime(const QDateTime &dt);
    ~VMQDateTime();

    static VMQDateTime currentDateTime();
    QString format(const QString &pattern);
};

#endif
