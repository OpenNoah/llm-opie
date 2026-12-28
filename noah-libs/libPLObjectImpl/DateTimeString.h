/* Dates and times as text in the database. RE: inline, the first two objects that use them have them. */
#ifndef DATETIMESTRING_H
#define DATETIMESTRING_H

#include <qdatetime.h>
#include <qregexp.h>
#include <qstring.h>

/* format: runs of y, m, d, h, f (minutes), s; each run becomes the number */
inline QString QDateToQString(QDate date, const char *format)
{
    QString s(format);

    s.replace(QRegExp("y.*y", FALSE), QString::number(date.year()));
    if (date.month() < 10)
        s.replace(QRegExp("m.*m", FALSE), "0" + QString::number(date.month()));
    else
        s.replace(QRegExp("m.*m", FALSE), QString::number(date.month()));
    if (date.day() < 10)
        s.replace(QRegExp("d.*d", FALSE), "0" + QString::number(date.day()));
    else
        s.replace(QRegExp("d.*d", FALSE), QString::number(date.day()));
    return s;
}

inline QString QDateTimeToQString(QDateTime time, const char *format)
{
    QString s(format);

    s.replace(QRegExp("y.*y", FALSE), QString::number(time.date().year()));
    if (time.date().month() < 10)
        s.replace(QRegExp("m.*m", FALSE), "0" + QString::number(time.date().month()));
    else
        s.replace(QRegExp("m.*m", FALSE), QString::number(time.date().month()));
    if (time.date().day() < 10)
        s.replace(QRegExp("d.*d", FALSE), "0" + QString::number(time.date().day()));
    else
        s.replace(QRegExp("d.*d", FALSE), QString::number(time.date().day()));
    if (time.time().hour() < 10)
        s.replace(QRegExp("h.*h", FALSE), "0" + QString::number(time.time().hour()));
    else
        s.replace(QRegExp("h.*h", FALSE), QString::number(time.time().hour()));
    if (time.time().minute() < 10)
        s.replace(QRegExp("f.*f", FALSE), "0" + QString::number(time.time().minute()));
    else
        s.replace(QRegExp("f.*f", FALSE), QString::number(time.time().minute()));
    if (time.time().second() < 10)
        s.replace(QRegExp("s.*s", FALSE), "0" + QString::number(time.time().second()));
    else
        s.replace(QRegExp("s.*s", FALSE), QString::number(time.time().second()));
    return s;
}

/* "2008-05-12"; the separator after the month may be / . or - */
inline QDate QStringToQDate(const QString &s)
{
    int pos = s.find(QRegExp("[/.-]"), 5);

    return QDate(s.mid(0, 4).toInt(), s.mid(5, pos - 5).toInt(), s.mid(pos + 1, 2).toInt());
}

/* "2008-05-12 10:07:55" */
inline QDateTime QStringToQDateTime(const QString &s)
{
    int pos = s.find(QRegExp("[/.-]"), 5);

    return QDateTime(QDate(s.mid(0, 4).toInt(), s.mid(5, pos - 5).toInt(), s.mid(pos + 1, 2).toInt()),
                     QTime(s.mid(11, 2).toInt(), s.mid(14, 2).toInt(), s.mid(17, 2).toInt()));
}

#endif
