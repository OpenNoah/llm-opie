#ifndef FORMATSETTING_H
#define FORMATSETTING_H

#include <qstring.h>
#include <nmqdialog.h>

class NMPushButton;
class NMRadioButton;
class QButtonGroup;
class QComboBox;
class QDate;
class QLabel;
class QTime;
class QTimer;

typedef struct tag_City
{
    char name[52];
    int diff;                   // seconds from GMT
} City;

// The time zone, by city, and how date and time are written.
class FormatSetting : public NMQDialog
{
    Q_OBJECT
public:
    FormatSetting( QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE );
    ~FormatSetting();
    static int getCurrentDateFormat();          // 0 y m d, 1 d m y, 2 m d y
    static void setCurrentDateFormat( int format );
    static int getCurrentTimeFormat();          // 0 12 hours, 1 24 hours
    static void setCurrentTimeFormat( int format );
    static void getCurrentZone( QString &zone );
    static int getCurrentTimeDiff();            // of the zone stored, in seconds
    static int getSelectTimeDiff();             // of the city chosen
    static void setCurrentZone();

signals:
    void FormatChanged( int date, int time );

protected:
    bool eventFilter( QObject *o, QEvent *e );

public slots:
    void SlotProcDateButtonGroup( int id );
    void SlotProcTimeButtonGroup( int id );
    void SlotProcConfirmClicked();
    void SlotProcCancelClicked();
    void slotRefreshTime();
    void slotProcCityActivated( int index );

private:
    void SettingAllControl();
    void UpdateDateText();
    void UpdateTimeText();
    int getCurrentCity();

    QLabel *m_zoneLabel;
    QLabel *m_zoneText;
    QComboBox *m_cities;
    QLabel *m_dateLabel;
    QLabel *m_dateText;
    QLabel *m_timeLabel;
    QLabel *m_timeText;
    QButtonGroup *m_dateGroup;
    NMRadioButton *m_ymd;
    NMRadioButton *m_dmy;
    NMRadioButton *m_mdy;
    QButtonGroup *m_timeGroup;
    NMRadioButton *m_12h;
    NMRadioButton *m_24h;
    NMPushButton *m_ok;
    NMPushButton *m_cancel;
    int m_dateFormat;
    int m_timeFormat;
    QDate *m_date;
    QTime *m_time;
    QTimer *m_timer;
};

#endif
