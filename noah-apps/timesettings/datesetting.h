#ifndef DATESETTING_H
#define DATESETTING_H

#include <qdatetime.h>
#include <qtable.h>
#include <nmqdialog.h>
#include "dsdefs.h"

class DSDayView;
class NMPushButton;
class QLabel;
class QPixmap;
class QPushButton;

// The date: the days of a month; the title opens the months.
class DateSetting : public NMQDialog
{
    Q_OBJECT
public:
    DateSetting( QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE );
    ~DateSetting();

protected:
    bool eventFilter( QObject *o, QEvent *e );

public slots:
    void slotDateChanged( const QDate &date );
    void slotProcLeftArrowPress();
    void slotProcLeftArrowRelease();
    void slotProcRightArrowPress();
    void slotProcRightArrowRelease();
    void slotProcConfirmClicked();
    void slotProcCancelClicked();
    void slotProcTextClicked();
    void slotProcChangeDate( const QDate &date );

private:
    void UpdateText();

    QPushButton *m_left;
    QPushButton *m_right;
    NMPushButton *m_text;
    DSDayView *m_days;
    NMPushButton *m_ok;
    NMPushButton *m_cancel;
    QPixmap *m_leftPressed;
    QPixmap *m_leftReleased;
    QPixmap *m_rightPressed;
    QPixmap *m_rightReleased;
    QPixmap *m_textBg;
    QDate *m_date;
};

// The months of a year, 3 rows of 4.
class DSMenology : public QTable
{
    Q_OBJECT
public:
    DSMenology( const QDate &date, QWidget *parent = 0, const char *name = 0 );
    ~DSMenology();

private slots:
    void procMousePressed( int, int, int, const QPoint & );
signals:
    void dateChanged( const int );
protected:
    void resizeEvent( QResizeEvent * );
    void keyPressEvent( QKeyEvent * );
    void paintFocus( QPainter *, const QRect & );
    void paintCell( QPainter *, int row, int col, const QRect &cr, bool selected );
};

// The month; the title opens the years.
class DateSettingMonth : public NMQDialog
{
    Q_OBJECT
public:
    DateSettingMonth( const QDate &date, QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE );
    ~DateSettingMonth();

signals:
    void ChangeDate( const QDate & );

protected:
    bool eventFilter( QObject *o, QEvent *e );

public slots:
    void slotDateChanged( const int month );
    void slotProcLeftArrowPress();
    void slotProcLeftArrowRelease();
    void slotProcRightArrowPress();
    void slotProcRightArrowRelease();
    void slotProcConfirmClicked();
    void slotProcCancelClicked();
    void slotProcTextClicked();
    void slotProcChangeDate( const QDate &date );

private:
    void UpdateText();

    QPushButton *m_left;
    QPushButton *m_right;
    NMPushButton *m_text;
    DSMenology *m_months;
    NMPushButton *m_ok;
    NMPushButton *m_cancel;
    QPixmap *m_leftPressed;
    QPixmap *m_leftReleased;
    QPixmap *m_rightPressed;
    QPixmap *m_rightReleased;
    QPixmap *m_textBg;
    QDate *m_date;
    int m_day;
};

// 12 years, 3 rows of 4.
class DSYear : public QTable
{
    Q_OBJECT
public:
    DSYear( const int &year, QWidget *parent = 0, const char *name = 0 );
    ~DSYear();
    void UpdateYearTable( const int &year );
    void UpdateAllCell();

private slots:
    void procMousePressed( int, int, int, const QPoint & );
signals:
    void dateChanged( const int );
protected:
    void resizeEvent( QResizeEvent * );
    void keyPressEvent( QKeyEvent * );
    void paintFocus( QPainter *, const QRect & );
    void paintCell( QPainter *, int row, int col, const QRect &cr, bool selected );
private:
    int m_year;
};

// The year.
class DateSettingYear : public NMQDialog
{
    Q_OBJECT
public:
    DateSettingYear( const QDate &date, QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE );
    ~DateSettingYear();

signals:
    void ChangeDate( const QDate & );

protected:
    bool eventFilter( QObject *o, QEvent *e );

public slots:
    void slotDateChanged( const int year );
    void slotProcLeftArrowPress();
    void slotProcLeftArrowRelease();
    void slotProcRightArrowPress();
    void slotProcRightArrowRelease();
    void slotProcConfirmClicked();
    void slotProcCancelClicked();

private:
    void UpdateText();

    QPushButton *m_left;
    QPushButton *m_right;
    QLabel *m_text;
    DSYear *m_years;
    NMPushButton *m_ok;
    NMPushButton *m_cancel;
    QPixmap *m_leftPressed;
    QPixmap *m_leftReleased;
    QPixmap *m_rightPressed;
    QPixmap *m_rightReleased;
    QPixmap *m_textBg;
    QDate *m_date;
    int m_page;                 // of 12 years, from 1980
};

#endif
