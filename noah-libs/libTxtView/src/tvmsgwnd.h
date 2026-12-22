#ifndef TVMSGWND_H
#define TVMSGWND_H

// TVMsgWnd: a centred popup with one line of white text on the POPUP_BG picture. It
// closes itself (accept) after the interval, or on a key press or mouse press on the
// text.

#include <nmqdialog.h>

class QHBoxLayout;
class QLabel;

class TVMsgWnd : public NMQDialog
{
    Q_OBJECT
public:
    TVMsgWnd(QString text, int msec, QWidget *parent);
    ~TVMsgWnd();

    void setInterval(int msec);
    // Shows text for msec milliseconds (modal).
    static void showWindow(QString text, int msec, QWidget *parent);

protected:
    virtual void timerEvent(QTimerEvent *e);
    virtual void showEvent(QShowEvent *e);
    virtual bool eventFilter(QObject *o, QEvent *e);

private:
    int          m_interval;
    int          m_timerId;
    QHBoxLayout *m_layout;
    QLabel      *m_label;
};

#endif
