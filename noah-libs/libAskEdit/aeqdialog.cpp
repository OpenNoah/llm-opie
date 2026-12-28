// AEQDialog: a window that is shown like a modal dialog (libAskEdit.so).
#include "aeqdialog.h"

#include <qapplication.h>

AEQDialog::AEQDialog(QWidget *parent, const char *name, WFlags f, bool b)
    : NMQWidget(parent, name, f | WType_TopLevel | WStyle_Dialog, b)
{
    inLoop = false;
#ifdef NOAH_HOST_RESIZE
    qvPage(this);
#endif
    qt_vendor_reserved = true;
}

void AEQDialog::exec()
{
    inLoop = true;
    qApp->enter_loop();
}

void AEQDialog::closeEvent(QCloseEvent *e)
{
    if (inLoop)
        qApp->exit_loop();
    QWidget::closeEvent(e);
}
