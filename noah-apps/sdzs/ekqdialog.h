// EKQDialog: a window with an own event loop (not used in this program).

#ifndef EKQDIALOG_H
#define EKQDIALOG_H

#include <nmqwidget.h>

class EKQDialog : public NMQWidget
{
    Q_OBJECT
public:
    EKQDialog(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);

    void exec();

protected:
    void closeEvent(QCloseEvent *e);

private:
    bool m_loop;                    // exec() runs
};

#endif
