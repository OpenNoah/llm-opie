// CDetailWindow: the explanation of a question (libqview.so).
#include "cdetailwindow.h"

#include <qhbox.h>

CDetailWindow::CDetailWindow(CRubric *r, int number, QWidget *parent, const char *name)
    : CRubricWindow(number, parent, name)
{
    rubric = r;
    initUI();
    if (rubric->detail == QString::null)
        loadContent(rubric->answer);
    else
        loadContent(rubric->detail);
}

CDetailWindow::~CDetailWindow()
{
}

void CDetailWindow::initUI()
{
    setCaption(tr("解析"));
}

void CDetailWindow::showEvent(QShowEvent *e)
{
    buttonBar->hide();
    QWidget::showEvent(e);
}
