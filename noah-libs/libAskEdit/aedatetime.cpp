// AEDateTime: a date and time that can be written with a pattern (libAskEdit.so).
#include "aedatetime.h"

AEDateTime::AEDateTime()
    : QDateTime()
{
}

AEDateTime::AEDateTime(const QDate &date)
    : QDateTime(date)
{
}

AEDateTime::AEDateTime(const QDate &date, const QTime &time)
    : QDateTime(date, time)
{
}

AEDateTime::AEDateTime(const QDateTime &dt)
    : QDateTime(dt.date(), dt.time())
{
}

AEDateTime::AEDateTime(const AEDateTime &dt)
    : QDateTime(dt.date(), dt.time())
{
}

AEDateTime::~AEDateTime()
{
}

AEDateTime AEDateTime::currentDateTime()
{
    return AEDateTime(QDateTime::currentDateTime());
}

QString AEDateTime::format(const QString &pattern)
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
