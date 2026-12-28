// CCueWindow: the hint of a question (libqview.so).
#include "ccuewindow.h"

#include <qhbox.h>

CCueWindow::CCueWindow(CRubric *r, int number, QWidget *parent, const char *name)
    : CRubricWindow(number, parent, name)
{
    rubric = r;
    initUI();
    loadContent(rubric->cue);
}

CCueWindow::~CCueWindow()
{
}

void CCueWindow::initUI()
{
    setCaption(tr("解题提示"));
}

void CCueWindow::showEvent(QShowEvent *e)
{
    buttonBar->hide();
    QWidget::showEvent(e);
}
