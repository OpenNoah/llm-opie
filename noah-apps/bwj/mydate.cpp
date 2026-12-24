#include "mydate.h"

MyDate::MyDate()
{
}

MyDate::MyDate(int y, int m, int d)
    : QDate(y, m, d)
{
}

MyDate::MyDate(QDate date)
    : QDate(date.year(), date.month(), date.day())
{
}

MyDate::~MyDate()
{
}

MyDate MyDate::fromString(const QString &text, MD_DateFormat format)
{
    QString s = text;
    int pos;
    if (format == MD_Slash)
        pos = s.find('/', 5);
    else if (format == MD_Hyphen)
        pos = s.find('-', 5);
    else
        pos = s.find('.', 5);
    QString y = s.mid(0, 4);
    QString m = s.mid(5, pos - 5);
    QString d = s.mid(pos + 1, 2);
    return MyDate(y.toInt(), m.toInt(), d.toInt());
}

QString MyDate::toString(MD_DateFormat format)
{
    QString s;
    QString y = s.setNum(year());
    QString m = s.setNum(month());
    QString d = s.setNum(day());
    if (m.length() == 1)
        m = "0" + m;
    if (d.length() == 1)
        d = "0" + d;
    if (format == MD_Slash)
        return s = QString("%1/%2/%3").arg(y).arg(m).arg(d);
    else if (format == MD_Hyphen)
        return s = QString("%1-%2-%3").arg(y).arg(m).arg(d);
    else
        return s = QString("%1.%2.%3").arg(y).arg(m).arg(d);
}
