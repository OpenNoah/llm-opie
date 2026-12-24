#ifndef MYDATE_H
#define MYDATE_H

#include <qdatetime.h>
#include <qstring.h>

enum MD_DateFormat { MD_Slash, MD_Hyphen, MD_Dot };     // 2008/01/31, 2008-01-31, 2008.01.31

// A date with conversion from and to text.
class MyDate : public QDate
{
public:
    MyDate();
    MyDate(int y, int m, int d);
    MyDate(QDate date);
    virtual ~MyDate();

    MyDate fromString(const QString &text, MD_DateFormat format);
    QString toString(MD_DateFormat format);
};

#endif
