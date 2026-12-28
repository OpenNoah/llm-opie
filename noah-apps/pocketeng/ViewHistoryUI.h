#ifndef VIEWHISTORYUI_H
#define VIEWHISTORYUI_H

#include <qdatetime.h>
#include <qlist.h>
#include <qpixmap.h>
#include <qstring.h>
#include <qtimer.h>

#include "NMFullscreenDialog.h"
#include "PLObject.h"

class QLabel;
class VIcon2Button;
class ViewHistoryControl;

int isLeapYear(int year);
int daysInMonth(int year, int month);
int GetWeek(int year, int month, int day);

// The calendar with a stamp on each day of study
class ViewHistoryUI : public NMFullscreenDialog
{
    Q_OBJECT
public:
    ViewHistoryUI(ViewHistoryControl *control, unsigned char stamp);
    ~ViewHistoryUI();
    void ShowView();
    void SetDateStruct(QDate date);
    void SetPressStampArray(List<StampHistory> *stamps);
    void SetCurDateTime(QDate date);
    void SetCurEveryDay(QDate date);

public slots:
    void InitCurDate();
    void procClickedOnBtnStamp();
    void procClickedOnBtnBack();
    void procClickedOnBtnLeft();
    void procClickedOnBtnRight();

private slots:
    void StampWink();

protected:
    void paintEvent(QPaintEvent *e);
    void closeEvent(QCloseEvent *e);
    bool event(QEvent *e);
    bool eventFilter(QObject *o, QEvent *e);

private:
    void SetPressState(unsigned char on);
    void PressStamp(QDate date, QPixmap &pix);

    unsigned int m_x;                   // the field of today
    unsigned int m_y;
    unsigned int m_w;
    unsigned int m_h;
    QPixmap m_unused;
    QPixmap m_titlePix;
    QPixmap m_dayPix;
    QString m_home;
    QTimer m_winkTimer;
    QTimer m_leftTimer;
    QTimer m_rightTimer;
    QLabel *m_title;
    QLabel *m_day;
    VIcon2Button *m_back;
    VIcon2Button *m_left;
    VIcon2Button *m_right;
    unsigned short m_year;
    unsigned short m_month;
    unsigned short m_date;
    QList<QDate> m_stamps;
    ViewHistoryControl *m_control;
    unsigned char m_stamp;              // today gets its stamp now
};

#endif
