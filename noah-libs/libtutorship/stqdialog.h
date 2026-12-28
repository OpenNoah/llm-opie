// A window that is shown like a modal dialog (libtutorship.so).
#ifndef STQDIALOG_H
#define STQDIALOG_H

#include <nmqwidget.h>

class STQDialog : public NMQWidget
{
    Q_OBJECT
public:
    STQDialog(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool b = false);

    void exec();

protected:
    void closeEvent(QCloseEvent *e);

private:
    bool inLoop;                // 198
};

#endif
