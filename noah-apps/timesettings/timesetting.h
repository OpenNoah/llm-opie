#ifndef TIMESETTING_H
#define TIMESETTING_H

#include <qframe.h>
#include <qpoint.h>
#include <nmqdialog.h>

class NMPushButton;
class QLabel;
class QPixmap;
class QPushButton;
class QTime;
class QTimer;

// A clock with hands.
class myClock : public QFrame
{
    Q_OBJECT
public:
    myClock( QPoint &center, QWidget *parent = 0, const char *name = 0 );
    ~myClock();

public slots:
    void slotRefreshClock( int hour, int minute, int second );

private:
    int calAngleOfArm( float value, int arm );
    void calCoorOfArmTip( int length, int angle, QPoint &tip );
    void drawClockArm( const QPoint &tip, QColor &color );

    int m_hourLength;
    int m_minuteLength;
    int m_secondLength;
    QPoint m_center;
    QPoint m_hourTip;
    QPoint m_minuteTip;
    QPoint m_secondTip;
    QPixmap *m_background;
};

// The time.
class TimeSetting : public NMQDialog
{
    Q_OBJECT
public:
    TimeSetting( QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE );
    ~TimeSetting();

signals:
    void signalRefreshClock( int hour, int minute, int second );

protected:
    void paintEvent( QPaintEvent *e );
    bool eventFilter( QObject *o, QEvent *e );

public slots:
    void slotProcHourUpArrowPress();
    void slotProcHourUpArrowRelease();
    void slotProcHourDnArrowPress();
    void slotProcHourDnArrowRelease();
    void slotProcMinUpArrowPress();
    void slotProcMinUpArrowRelease();
    void slotProcMinDnArrowPress();
    void slotProcMinDnArrowRelease();
    void slotProcSecUpArrowPress();
    void slotProcSecUpArrowRelease();
    void slotProcSecDnArrowPress();
    void slotProcSecDnArrowRelease();
    void slotProcConfirmClicked();
    void slotProcCancelClicked();
    void slotRefreshTime();

private:
    void UpdateTime();
    void SetCurFocus();

    QPushButton *m_hourUp;
    QPushButton *m_hourDn;
    QPushButton *m_minUp;
    QPushButton *m_minDn;
    QPushButton *m_secUp;
    QPushButton *m_secDn;
    QLabel *m_hour;
    QLabel *m_colon1;
    QLabel *m_minute;
    QLabel *m_colon2;
    QLabel *m_second;
    myClock *m_clock;
    NMPushButton *m_ok;
    NMPushButton *m_cancel;
    QPixmap *m_upPressed;
    QPixmap *m_upReleased;
    QPixmap *m_downPressed;
    QPixmap *m_downReleased;
    QPixmap *m_textBg;
    QTime *m_time;
    QTimer *m_timer;            // runs until the time is changed
    int m_focus;                // 0 hour, 1 minute, 2 second
};

#endif
