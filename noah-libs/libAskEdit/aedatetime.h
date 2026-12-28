// A date and time that can be written with a pattern (libAskEdit.so).
#ifndef AEDATETIME_H
#define AEDATETIME_H

#include <qdatetime.h>
#include <qstring.h>

class AEDateTime : public QDateTime
{
public:
    AEDateTime();
    AEDateTime(const QDate &date);
    AEDateTime(const QDate &date, const QTime &time);
    AEDateTime(const QDateTime &dt);
    AEDateTime(const AEDateTime &dt);
    ~AEDateTime();

    static AEDateTime currentDateTime();

    // yyyy yy MM mm DD dd HH hh NN nn SS ss
    QString format(const QString &pattern);
};

#endif
