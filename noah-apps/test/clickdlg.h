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
    void mousePressEvent(QMouseEvent *e);

private:
    int m_point;
};

#endif
