// STQDialog: a window that is shown like a modal dialog (libtutorship.so).
#include "stqdialog.h"

#include <qapplication.h>

STQDialog::STQDialog(QWidget *parent, const char *name, WFlags f, bool b)
    : NMQWidget(parent, name, f | WType_TopLevel | WStyle_Dialog, b)
{
    inLoop = false;
#ifdef NOAH_HOST_RESIZE
    qvPage(this);
#endif
    qt_vendor_reserved = true;
}

void STQDialog::exec()
{
    inLoop = true;
    qApp->enter_loop();
}

void STQDialog::closeEvent(QCloseEvent *e)
{
    if (inLoop)
        qApp->exit_loop();
    QWidget::closeEvent(e);
}
