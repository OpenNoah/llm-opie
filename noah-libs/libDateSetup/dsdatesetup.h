#ifndef DSDATESETUP_H
#define DSDATESETUP_H

#include "dsdefs.h"
#include <nmqdialog.h>
#include <qdatetime.h>

class DSYearView;
class DSMonthView;
class DSDayView;
class QLabel;
class QPushButton;
class QHBox;
class QVBoxLayout;
class QHBoxLayout;
class QGridLayout;
class QAccel;

// The dialog: year, month and day views that follow each other.
class DSDateSetup : public NMQDialog
{
    Q_OBJECT
public:
    DSDateSetup( QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0 );
    DSDateSetup( const QDate &date, QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool b = FALSE );
    ~DSDateSetup();
    QDate getDate() const;
public slots:
    void setDate( const QDate & );
    void changeFocus();
    void setYearFocus();
    void setMonthFocus();
    void setDayFocus();
    void procKeyPressed( INT32 );
private slots:
    void returnToday();
    void returnDate();
signals:
    void dateChanged( const QDate & );
private:
    void initVar();
    void initWidgets();
    void deleteWidgets();

    DSYearView *m_year;
    DSMonthView *m_month;
    DSDayView *m_day;
    QLabel *m_week[7];
    QPushButton *m_today;
    QPushButton *m_ok;
    QHBox *m_weekBox;
    QVBoxLayout *m_monthLayout;
    QHBoxLayout *m_buttonLayout;
    QGridLayout *m_layout;
    INT32 m_focus;              // 1 year, 2 month, 3 day
    QDate m_date;
    QAccel *m_accel;
};

#endif
