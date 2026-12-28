// EKQDialog (see ekqdialog.h).

#include "ekqdialog.h"
#include <qapplication.h>

EKQDialog::EKQDialog(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f | WType_TopLevel | WStyle_Dialog, hasTaskBar)
{
    m_loop = FALSE;
#ifdef NOAH_HOST_RESIZE
    qvPage(this);
#endif
    qt_vendor_reserved = TRUE;      // see qwidget.h: another tip on the close button
}

void EKQDialog::exec()
{
    m_loop = TRUE;
    qApp->enter_loop();
}

void EKQDialog::closeEvent(QCloseEvent *e)
{
    if (m_loop)
        qApp->exit_loop();
    QWidget::closeEvent(e);
}
