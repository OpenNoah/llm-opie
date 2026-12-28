// The window that is shown while the packs are searched for a knowledge point or a paper (libqview.so).
#ifndef CSEARCHTHREAD_H
#define CSEARCHTHREAD_H

#include <iostream>

#include <nmqdialog.h>

class CResultWindow;
class QLabel;

enum Thread_State { ThreadNone, ThreadRunning, ThreadDone, ThreadStop, ThreadUnknown };

// The state of the thread
Thread_State getTSState();
void setTSState(Thread_State s);

class CSearchThread : public NMQDialog
{
    Q_OBJECT
public:
    CSearchThread(QWidget *parent = 0, const char *name = 0);
    ~CSearchThread();

    void start();
    void stop();

protected:
    void closeEvent(QCloseEvent *e);
    void keyPressEvent(QKeyEvent *e);
    void timerEvent(QTimerEvent *e);

private:
    QLabel *label;              // 212
    int closeTimer;             // 216
    int pollTimer;              // 220
    CResultWindow *window;      // 224
};

#endif
