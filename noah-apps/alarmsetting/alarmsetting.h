// Settings of the five alarms: on/off, time, days of the week and music.
#ifndef ALARMSETTING_H
#define ALARMSETTING_H

#include <qdatetime.h>
#include <qstring.h>
#include <nmqwidget.h>

class NMCheckBox;
class NMPushButton;
class NMRadioButton;
class QButtonGroup;
class QComboBox;
class QLabel;
class QPixmap;
class QPushButton;

enum { AlarmCount = 5 };
enum MusicType { MusicDefault, MusicMp3, MusicWav };

// An alarm of /Settings/alarm/alarm.ini
struct AlarmRecord
{
    Q_UINT8 id;
    QTime time;
    Q_UINT8 type;            // MusicType
    QString path;
    Q_UINT8 days;            // bit 0..6 Monday to Sunday, bit 7: on
};

class AlarmSetting : public NMQWidget
{
    Q_OBJECT
public:
    AlarmSetting( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~AlarmSetting();

protected:
    bool eventFilter( QObject *o, QEvent *e );

protected slots:
    void slotProcSelectActivated( int index );
    void slotProcOnOffToggled( bool on );
    void slotProcHourLeftArrowPress();
    void slotProcHourLeftArrowRelease();
    void slotProcHourRightArrowPress();
    void slotProcHourRightArrowRelease();
    void slotProcMinLeftArrowPress();
    void slotProcMinLeftArrowRelease();
    void slotProcMinRightArrowPress();
    void slotProcMinRightArrowRelease();
    void slotProcDateButtonGroup( int id );
    void SlotProcMusicButtonGroup( int id );
    void SlotProcSettingClicked();
    void SlotProcConfirmClicked();
    void SlotProcCancelClicked();

private:
    void SettingAllControl();
    void initAlarmRecord();
    bool saveAlarmRecord();
    void loadNewAlarm();
    void readNextAlarm();

    QLabel *m_selectLabel;
    QComboBox *m_select;
    NMCheckBox *m_on;
    QLabel *m_timeLabel;
    QPushButton *m_hourLeft;
    QPushButton *m_hourRight;
    QLabel *m_hour;
    QPushButton *m_minLeft;
    QPushButton *m_minRight;
    QLabel *m_min;
    QLabel *m_hourUnit;
    QLabel *m_minUnit;
    QLabel *m_dateLabel;
    NMCheckBox *m_monday;
    NMCheckBox *m_tuesday;
    NMCheckBox *m_wednesday;
    NMCheckBox *m_thursday;
    NMCheckBox *m_friday;
    NMCheckBox *m_saturday;
    NMCheckBox *m_sunday;
    QButtonGroup *m_dateGroup;
    QLabel *m_musicLabel;
    QLabel *m_music;
    NMRadioButton *m_default;
    NMRadioButton *m_mp3;
    NMRadioButton *m_record;
    QButtonGroup *m_musicGroup;
    NMPushButton *m_setting;
    NMPushButton *m_ok;
    NMPushButton *m_cancel;
    QPixmap *m_leftPressed;     // RE: the five pictures are never deleted
    QPixmap *m_leftReleased;
    QPixmap *m_rightPressed;
    QPixmap *m_rightReleased;
    QPixmap *m_textBg;
    int m_index;                // the alarm shown
    AlarmRecord m_alarms[AlarmCount];
    QDateTime m_next;
    int m_nextId;               // AlarmCount: none
};

#endif
