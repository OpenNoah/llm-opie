// Waits for the message of the alarm server, rings, and sets the next alarm.
#ifndef RESPONDMAINWIDGET_H
#define RESPONDMAINWIDGET_H

#include <qcstring.h>
#include <qdatetime.h>
#include <qstring.h>
#include <nmqwidget.h>

class QTimer;
class RespondAlarmDlg;

enum { AlarmCount = 5 };

// An alarm of /Settings/alarm/alarm.ini
struct AlarmRecord
{
    Q_UINT8 id;
    QTime time;
    Q_UINT8 type;            // MusicType
    QString path;
    Q_UINT8 days;            // bit 0..6 Monday to Sunday, bit 7: on
};

class RespondMainWidget : public NMQWidget
{
    Q_OBJECT
public:
    RespondMainWidget( QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE );
    ~RespondMainWidget();

protected slots:
    void processWrong();
    void appMessage( const QCString &msg, const QByteArray &data );

private:
    void loadNewAlarm();
    void readNextAlarm();
    void initAlarmRecord();
    bool judgePowerOff();
    bool DEVICE_IN_MODULES();

    QTimer *m_timer;
    AlarmRecord m_alarms[AlarmCount];
    RespondAlarmDlg *m_dlg;
    QDateTime m_next;
    int m_nextId;           // AlarmCount: none
    int m_state;            // 1 got a message, 2 gave up waiting
};

#endif
