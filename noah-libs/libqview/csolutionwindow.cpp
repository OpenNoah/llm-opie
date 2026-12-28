// CSolutionWindow: the answer of a question (libqview.so).
#include "csolutionwindow.h"

#include <qhbox.h>

#include "vmqskinbutton.h"

CSolutionWindow::CSolutionWindow(CRubric *r, int number, QWidget *parent, const char *name)
    : CRubricWindow(number, parent, name)
{
    rubric = r;
    initUI();
    loadContent(rubric->answer);
}

CSolutionWindow::~CSolutionWindow()
{
}

void CSolutionWindow::initUI()
{
    setCaption(tr("试题答案"));
    showButtons();
    btnSolution->hide();
    showButtonBar();
}

void CSolutionWindow::showEvent(QShowEvent *e)
{
    buttonBar->hide();
    QWidget::showEvent(e);
}
