// CResultWindow: the questions that a search has found; more may come while it is open (libqview.so).
#include "cresultwindow.h"

#include <qpeapplication.h>

#include "csearchresult.h"
#include "vmqskinbutton.h"

CResultWindow::~CResultWindow()
{
    if (rubric) {
        delete rubric;
        rubric = NULL;
    }
}

void CResultWindow::slot_piror()
{
    if (current != 0) {
        clearTempDir("/tmp/qview/");
        current--;
        load();
    }
}

void CResultWindow::slot_next()
{
    if (current != CSearchResult::total() - 1) {
        clearTempDir("/tmp/qview/");
        current++;
        load();
    }
}

void CResultWindow::showEvent(QShowEvent *e)
{
    QWidget::showEvent(e);
    current = 0;
    load();
}

void CResultWindow::load()
{
    item = CSearchResult::getItem(current);
    if (item.size == 0) {
        index = NULL;
    } else {
        index = &item;
        loadRubric(index->file, index->offset, index->size, rubric, true);
        showStatusMessage();
        loadContent(rubric->text);
    }
    showButtons();
    showButtonBar();
}

void CResultWindow::showStatusMessage()
{
    // RE: vendor: "%1" twice, the total is not shown at its place
    setCaption(tr("第%1题(共%1题)").arg(current + 1).arg(CSearchResult::total()));
    hasNext = current + 1 < CSearchResult::total();
    hasPrior = current > 0;
}

CResultWindow::CResultWindow(QList<CRubricIndex> *l, QWidget *parent, const char *name)
    : CTrunkWindow(1, parent, name), list(l)
{
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    QWidget::setCaption(tr("搜题结果"));
    hasNext = false;
    hasPrior = false;
    rubric = new CRubric();
    initUI();
}

void CResultWindow::initUI()
{
    SetCustomButtons(4);
    btnOption->hide();
    btnSolution->hide();
    btnAnswer->hide();
    btnDetail->hide();
    btnKin->hide();
}

void CResultWindow::timerEvent(QTimerEvent *e)
{
    QObject::timerEvent(e);
}
