// A message that moves up from the lower edge, stays for 6 seconds and moves down. Not used:
// only RTXMainWnd::showMessage() shows one, and nothing calls that.
#ifndef RTXSYSTEMHINT_H
#define RTXSYSTEMHINT_H

#include <qlabel.h>
#include <qstring.h>
#include <qtimer.h>

class RTXSystemHint : public QLabel
{
    Q_OBJECT
public:
    RTXSystemHint(QString text, QWidget *parent = 0);

    static void message(QString text, QWidget *parent = 0);

public slots:
    void startHide();
    void startShow();

protected:
    void closeEvent(QCloseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);

private slots:
    void procMove();

private:
    QString m_text;             // not used
    QTimer *m_timer;
    int m_y;                    // not used
    int m_direction;            // 1: up, 0: stands, -1: down
    int m_speed;
    int m_bottom;
    int m_x;
    int m_no;                   // place in ls_msgHandle
    int m_height;               // how far it goes up
};

#endif
