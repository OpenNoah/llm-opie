// libDateSetup.so: the date dialog of the diary, the messenger and rcgl.
#ifndef DATESETUP_H
#define DATESETUP_H

#include <qstring.h>
#include <qdatetime.h>

class QWidget;

class DateSetup
{
public:
    // Asks for a date, starting with date ("2008-1-31", also with '.' or '/').
    // Returns it with the same separator; "" when cancelled.
    static QString exec( const QString &date, QWidget *parent = 0 );
    // An invalid date without two separators; sep: the separator found.
    static QDate string2Date( const QString &date, QString &sep );
};

#endif
