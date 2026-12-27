#ifndef LCDDLG_H
#define LCDDLG_H
#include "nmqdialog.h"

class LcdDlg : public NMQDialog
{
    Q_OBJECT
public:
    LcdDlg(QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0);
    ~LcdDlg();

protected:
    void timerEvent(QTimerEvent *);
    void mousePressEvent(QMouseEvent *e);

private:
    int m_color;
};

#endif
