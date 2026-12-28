// A message that goes away after some time or a click (libqview.so).
#ifndef CMSGWINDOW_H
#define CMSGWINDOW_H

#include <qdialog.h>

class CMsgWindow : public QDialog
{
    Q_OBJECT
public:
    CMsgWindow(QString text, int ms, QWidget *parent = 0);

    void setInterval(int ms);

protected:
    bool eventFilter(QObject *o, QEvent *e);
    void timerEvent(QTimerEvent *e);
    void showEvent(QShowEvent *e);

private:
    int interval;               // 168
    int timer;                  // 172
};

#endif
