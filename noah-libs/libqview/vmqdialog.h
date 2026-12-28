// A window that is shown like a modal dialog (libqview.so).
#ifndef VMQDIALOG_H
#define VMQDIALOG_H

#include <nmqwidget.h>

class VMQDialog : public NMQWidget
{
    Q_OBJECT
public:
    VMQDialog(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool b = false);

    void exec();

protected:
    void closeEvent(QCloseEvent *e);

private:
    bool inLoop;                // 198
};

#endif
