// VMQDialog: a window that is shown like a modal dialog (libqview.so).
#include "vmqdialog.h"

#include <qpe/global.h>
#include <qpe/qcopenvelope_qws.h>
#include <qapplication.h>

VMQDialog::VMQDialog(QWidget *parent, const char *name, WFlags f, bool b)
    : NMQWidget(parent, name, f | WType_TopLevel | WStyle_Dialog, b)
{
    QCopEnvelope("QPE/TaskBar", "hideTaskBar()");
    Global::hideInputMethod();
    qt_vendor_reserved = true;
    inLoop = false;
#ifdef NOAH_HOST_RESIZE
    qvPage(this);
#endif
}

void VMQDialog::exec()
{
    inLoop = true;
    qApp->enter_loop();
}

void VMQDialog::closeEvent(QCloseEvent *e)
{
    if (inLoop)
        qApp->exit_loop();
    QWidget::closeEvent(e);
}
