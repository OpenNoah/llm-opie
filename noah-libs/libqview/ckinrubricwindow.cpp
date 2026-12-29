// CKinRubricWindow: the questions that are like the one shown (libqview.so).
#include "ckinrubricwindow.h"

#include "vmqskinbutton.h"

CKinRubricWindow::CKinRubricWindow(CRubric *r, QWidget *parent, const char *name)
    : CTrunkWindow(0, parent, name)
{
    // RE: vendor: kin, list and current are not set here, initUI() reads kin
#ifndef __mips__
    kin = FALSE;
    list = 0;
    current = 0;
#endif
    rubric = r;
    initUI();
}

CKinRubricWindow::CKinRubricWindow(QList<CRubricIndex> *l, int i, bool b, QWidget *parent, const char *name)
    : CTrunkWindow(0, parent, name)
{
    current = i;
    list = l;
    kin = b;
    rubric = new CRubric();
    initUI();
    load();
}

CKinRubricWindow::~CKinRubricWindow()
{
    if (rubric) {
        delete rubric;
        rubric = NULL;
    }
}

void CKinRubricWindow::initUI()
{
    btnKin->hide();
    if (kin)
        SetCustomButtons(4);
    else
        SetCustomButtons(3);
}

void CKinRubricWindow::showEvent(QShowEvent *e)
{
    showButtons();
    btnKin->hide();
    showButtonBar();
    QWidget::showEvent(e);
}

void CKinRubricWindow::load()
{
    // RE: vendor: no test for NULL
    index = list->at(current);
#ifndef __mips__
    if (!index)
        return;
#endif
    loadRubric(index->file, index->offset, index->size, rubric, true);
    loadContent(rubric->text);
    showButtons();
    btnKin->hide();
    showButtonBar();
    if (kin)
        setCaption(tr("第%1题(共%2题)").arg(current + 1).arg(list->count()));
    else
        setCaption(tr("第%1题(共%2题)").arg(current + 1).arg(list->count()));
    hasNext = current + 1 < list->count();
    hasPrior = (uint)(current + 1) > 1;
}

void CKinRubricWindow::slot_piror()
{
    if (current != 0) {
        current--;
        load();
    }
}

void CKinRubricWindow::slot_next()
{
    if (current != list->count() - 1) {
        current++;
        load();
    }
}
