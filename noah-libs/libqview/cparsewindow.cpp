// CParseWindow: the usual mistakes of a question (libqview.so).
#include "cparsewindow.h"

#include <qhbox.h>

CParseWindow::CParseWindow(CRubric *r, int number, QWidget *parent, const char *name)
    : CRubricWindow(number, parent, name)
{
    rubric = r;
    initUI();
    loadContent(rubric->parse);
}

CParseWindow::~CParseWindow()
{
}

void CParseWindow::initUI()
{
    setCaption(tr("错误解析"));
}

void CParseWindow::showEvent(QShowEvent *e)
{
    buttonBar->hide();
    QWidget::showEvent(e);
}
