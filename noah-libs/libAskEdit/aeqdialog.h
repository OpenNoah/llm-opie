// A window that is shown like a modal dialog (libAskEdit.so).
#ifndef AEQDIALOG_H
#define AEQDIALOG_H

#include <nmqwidget.h>

class AEQDialog : public NMQWidget
{
    Q_OBJECT
public:
    AEQDialog(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool b = true);

    void exec();

protected:
    void closeEvent(QCloseEvent *e);

private:
    bool inLoop;                // 198
};

#endif
