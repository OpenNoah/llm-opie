// EKQMsgWindow: a text for some seconds.

#ifndef EKQMSGWINDOW_H
#define EKQMSGWINDOW_H

#include <qdialog.h>

class EKQMsgWindow : public QDialog
{
    Q_OBJECT
public:
    EKQMsgWindow(QString text, int time, QWidget *parent = 0);

protected:
    void timerEvent(QTimerEvent *e);
    void showEvent(QShowEvent *e);
    bool eventFilter(QObject *o, QEvent *e);

private:
    int m_time;
    int m_timer;
};

#endif
