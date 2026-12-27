#ifndef VPROCESSBUTTON_H
#define VPROCESSBUTTON_H

#include <qwidget.h>
#include <qstring.h>

class QTimer;
class VProcessButtonPrivate;

// Progress of a time limit: a person walks along the water
class VProcessButton : public QWidget
{
    Q_OBJECT
public:
    VProcessButton(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~VProcessButton();
    void startTimer(QString text, int msPerChar);
    void stopTimer();
    void continueTimer();
    void refreshProcesser();
    void doAccelProcess();
    void convertToAlpha(QString text);

signals:
    void signalTimerStop();

protected slots:
    void doProcessControl();
    void doTimerDelay();

protected:
    void paintEvent(QPaintEvent *e);

private:
    QTimer *m_timer;
    VProcessButtonPrivate *d;
};

#endif
