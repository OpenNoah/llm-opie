// A day in detail: date, lunar date and festivals.
#ifndef SPECIFICDISPLAY_H
#define SPECIFICDISPLAY_H

#include <nmqdialog.h>
#include "chinesecalendar.h"
#include "festival.h"

class QLabel;
class QVBoxLayout;

class SpecificDisplay : public NMQDialog
{
    Q_OBJECT
public:
    SpecificDisplay( QDate date, QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = TRUE );
    ~SpecificDisplay();

private:
    QString seekGregorian();
    QString seekChinese();
    QString seekFestival();

    QLabel *m_label;
    QDate *m_date;
    ChineseCalendar *m_calendar;
    QVBoxLayout *m_layout;
};

#endif
