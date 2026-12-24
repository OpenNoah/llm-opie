// Dialog for the start and the end time.
#ifndef TIMEINPUT_H
#define TIMEINPUT_H

#include <nmqdialog.h>
#include "mydate.h"

class QHBoxLayout;
class QLabel;
class QPushButton;
class QVBoxLayout;
class TimeEditor;

class TimeInput : public NMQDialog
{
    Q_OBJECT
public:
    TimeInput( MyTime &start, MyTime &end, QWidget *parent = 0, char *name = 0 );
    ~TimeInput();
    MyTime startTime();
    MyTime endTime();

protected:
    void keyPressEvent( QKeyEvent *e );

private:
    void createChildWidget();
    void layoutChildWidget();

    QLabel *m_startLabel;
    TimeEditor *m_start;
    QLabel *m_endLabel;
    TimeEditor *m_end;
    QPushButton *m_ok;
    QPushButton *m_cancel;
    QHBoxLayout *m_startBox;
    QHBoxLayout *m_endBox;
    QHBoxLayout *m_buttonBox;
    QVBoxLayout *m_layout;
    int m_unused1;      // ?
    int m_unused2;      // ?
    int m_unused3;      // ?
};

#endif
