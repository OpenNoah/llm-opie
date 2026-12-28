// STQDate, STQTime, STQDateTime: written with a pattern (libtutorship.so).
#include "stqdate.h"

#include <iostream>
#include <qregexp.h>

STQTime::STQTime()
    : QTime()
{
}

// "yyyy", "mm", "dd" of any length
QString STQDate::toString(const char *pattern)
{
    QString s(pattern);
    s.replace(QRegExp("y.*y", FALSE), QString::number(year()));
    if (month() < 10)
        s.replace(QRegExp("m.*m", FALSE), "0" + QString::number(month()));
    else
        s.replace(QRegExp("m.*m", FALSE), QString::number(month()));
    if (day() < 10)
        s.replace(QRegExp("d.*d", FALSE), "0" + QString::number(day()));
    else
        s.replace(QRegExp("d.*d", FALSE), QString::number(day()));
    return s;
}

// "yyyy-mm-dd"
QDate STQDate::StringToDate(const QString &s)
{
    return QDate(s.mid(0, 4).toInt(), s.mid(5, 2).toInt(), s.mid(8, 2).toInt());
}

STQDate::STQDate(QDate date)
    : QDate(date.year(), date.month(), date.day())
{
}

STQDate::STQDate(int y, int m, int d)
    : QDate(y, m, d)
{
}

STQDate::~STQDate()
{
}

STQDate::STQDate()
    : QDate()
{
}

QString STQDateTime::format(const QString &pattern)
{
    int year = date().year();
    int month = date().month();
    int day = date().day();
    int hour = time().hour();
    int minute = time().minute();
    int second = time().second();
    QString s = pattern;
    if (s.find("yyyy") >= 0)
        s.replace(s.find("yyyy"), 4, QString().sprintf("%4d", year));
    else if (s.find("yy") >= 0)
        s.replace(s.find("yy"), 2, QString().sprintf("%4d", year));
    if (s.find("MM") >= 0)
        s.replace(s.find("MM"), 2, QString().sprintf("%02d", month));
    else if (s.find("mm") >= 0)
        s.replace(s.find("mm"), 2, QString().sprintf("%02d", month));
    if (s.find("DD") >= 0)
        s.replace(s.find("DD"), 2, QString().sprintf("%02d", day));
    else if (s.find("dd") >= 0)
        s.replace(s.find("dd"), 2, QString().sprintf("%2d", day));
    if (s.find("HH") >= 0)
        s.replace(s.find("HH"), 2, QString().sprintf("%02d", hour));
    else if (s.find("hh") >= 0)
        s.replace(s.find("hh"), 2, QString().sprintf("%02d", hour));
    if (s.find("NN") >= 0)
        s.replace(s.find("NN"), 2, QString().sprintf("%02d", minute));
    else if (s.find("nn") >= 0)
        s.replace(s.find("nn"), 2, QString().sprintf("%d", minute));
    if (s.find("SS") >= 0)
        s.replace(s.find("SS"), 2, QString().sprintf("%02d", second));
    if (s.find("ss") >= 0)
        s.replace(s.find("ss"), 2, QString().sprintf("%d", second));
    return s;
}

QString STQTime::toString(const char *pattern)
{
    QString s(pattern);
    s.replace(QRegExp("h.*h", FALSE), QString::number(hour()));
    s.replace(QRegExp("m.*m", FALSE), QString::number(minute()));
    s.replace(QRegExp("s.*s", FALSE), QString::number(second()));
    return s;
}

STQDateTime::STQDateTime(const STQDateTime &dt)
    : QDateTime(dt.date(), dt.time())
{
}

STQTime::STQTime(QTime time)
    : QTime(time.hour(), time.minute(), time.second())
{
}

STQTime::STQTime(int h, int m, int s)
    : QTime(h, m, s)
{
}

STQTime::~STQTime()
{
}

STQDateTime::STQDateTime(const QDate &date)
    : QDateTime(date)
{
}

STQDateTime STQDateTime::currentDateTime()
{
    return STQDateTime(QDateTime::currentDateTime());
}

STQDateTime::STQDateTime(const QDateTime &dt)
    : QDateTime(dt.date(), dt.time())
{
}

STQDateTime::STQDateTime(const QDate &date, const QTime &time)
    : QDateTime(date, time)
{
}

STQDateTime::~STQDateTime()
{
}

STQDateTime::STQDateTime()
    : QDateTime()
{
}
