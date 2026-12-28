// The window that is shown while the text of the questions is searched (libqview.so).
#ifndef CBTSEARCHTHREAD_H
#define CBTSEARCHTHREAD_H

#include <iostream>

#include <nmqdialog.h>

class CResultWindow;
class QLabel;

enum BTThread_State { BTThreadNone, BTThreadRunning, BTThreadDone, BTThreadStop, BTThreadUnknown };

// The state of the thread
BTThread_State getBTTSState();
void setBTTSState(BTThread_State s);

class CBTSearchThread : public NMQDialog
{
    Q_OBJECT
public:
    CBTSearchThread(QWidget *parent = 0, const char *name = 0);
    ~CBTSearchThread();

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
