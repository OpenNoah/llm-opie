// The page of the settings: date and time as they are, and a button each for date, time and format.
#ifndef TIMESETTINGS_H
#define TIMESETTINGS_H

#include <nmqwidget.h>

class NMPushButton;
class QDate;
class QLabel;
class QTime;
class QTimer;

class TimeSettings : public NMQWidget
{
    Q_OBJECT
public:
    TimeSettings( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~TimeSettings();

protected:
    void paintEvent( QPaintEvent *e );
    bool eventFilter( QObject *o, QEvent *e );

public slots:
    void ProcDateSetting();
    void ProcTimeSetting();
    void ProcFormatAndZoneSetting();
    void slotRefreshTime();
    void slotProcFormatChanged( int date, int time );

private:
    QLabel *m_dateLabel;
    QLabel *m_dateText;
    NMPushButton *m_setDate;
    QLabel *m_timeLabel;
    QLabel *m_timeText;
    NMPushButton *m_setTime;
    QLabel *m_formatLabel;
    NMPushButton *m_setFormat;
    QDate *m_date;
    QTime *m_time;
    QTimer *m_timer;
    int m_dateFormat;           // FormatSetting::getCurrentDateFormat()
    int m_timeFormat;
};

#endif
