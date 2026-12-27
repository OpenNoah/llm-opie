// A message that closes itself after a second.

#ifndef CMSGFORWINDOW_H
#define CMSGFORWINDOW_H

#include <qdialog.h>
#include <qlabel.h>

class CMsgForWindow : public QDialog
{
    Q_OBJECT
public:
    CMsgForWindow(int kind, QWidget *parent = 0, const char *name = 0);  // 0: no keyword, else nothing found
protected:
    void showEvent(QShowEvent *e);
    void timerEvent(QTimerEvent *e);
private:
    int     m_timer;
    QLabel *m_pLabel;
};

#endif // CMSGFORWINDOW_H
