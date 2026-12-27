#ifndef CLICKDLG_H
#define CLICKDLG_H
#include "nmqdialog.h"

class ClickDlg : public NMQDialog
{
    Q_OBJECT
public:
    ClickDlg(QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0);
    ~ClickDlg();

protected:
    void paintEvent(QPaintEvent *e);
#ifdef NOAH_HOST_PORT
    void mouseReleaseEvent(QMouseEvent *e);
#else
    void mousePressEvent(QMouseEvent *e);
#endif

private:
    int m_point;
};

#endif
