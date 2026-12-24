// The window of the alarm; the alarm server sends the time and the row of the entry.
#ifndef RCGLALARM_H
#define RCGLALARM_H

#include <nmqdialog.h>

class QTimer;
class QVBoxLayout;
class TextEdit;

class RCGLAlarm : public NMQDialog
{
    Q_OBJECT
public:
    RCGLAlarm( QWidget *parent = 0, const char *name = 0 );
    ~RCGLAlarm();

public slots:
    void appMessage( const QCString &msg, const QByteArray &data );
    void doMessage();
    void light();

private:
    bool judgePowerOff();

    QVBoxLayout *m_layout;
    TextEdit *m_text;
    int m_unused;           // ?
    QTimer *m_timer;
    QTimer *m_light;
    int m_message;          // a message has come
};

#endif
