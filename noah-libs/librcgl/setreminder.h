// Dialog for the reminder: none, or a ring some time before the start.
#ifndef SETREMINDER_H
#define SETREMINDER_H

#include <nmqdialog.h>
#include "mydate.h"

class QComboBox;
class QHBoxLayout;
class QLabel;
class QPushButton;
class QVBoxLayout;
class TimeEditor;

class SetReminder : public NMQDialog
{
    Q_OBJECT
public:
    SetReminder( QWidget *parent = 0, const char *name = 0 );
    ~SetReminder();
    // seconds: 1 with a reminder, else 0
    MyTime time();
    void setTime( MyTime time );

private slots:
    void remindSelect( int index );

private:
    QLabel *m_typeLabel;
    QComboBox *m_type;
    QLabel *m_atLabel;
    TimeEditor *m_time;
    QLabel *m_remindLabel;
    QPushButton *m_ok;
    QPushButton *m_cancel;
    QHBoxLayout *m_typeBox;
    QHBoxLayout *m_atBox;
    QHBoxLayout *m_timeBox;
    QHBoxLayout *m_buttonBox;
    QVBoxLayout *m_layout;
};

#endif
