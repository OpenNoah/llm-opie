// STSampleViewWnd: shows the examples of a knowledge point with their answers (libtutorship.so).
#include "stsampleviewwnd.h"

#include <qaccel.h>
#include <qapplication.h>
#include <qlayout.h>

#include <qpeapplication.h>

#include "ctextedit.h"
#include "stwaitdialog.h"
#include "tutorship.h"

#define TITLE_NEXT  ((WindowDecorationInterface::Button)4)
#define TITLE_PRIOR ((WindowDecorationInterface::Button)5)

void STSampleViewWnd::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_NEXT:
        procNext();
        break;
    case TITLE_PRIOR:
        procPrior();
        break;
    default:
        NMTitleButtonsInterface::ButtonClicked(b);
        break;
    }
}

void STSampleViewWnd::procNext()
{
    if (current < list->count() - 1) {
        current++;
        loadRubric();
    }
}

void STSampleViewWnd::procPrior()
{
    if (current > 0) {
        current--;
        loadRubric();
    }
}

void STSampleViewWnd::timerEvent(QTimerEvent *)
{
    killTimers();
    loadRubric();
}

void STSampleViewWnd::loadRubric()
{
    STWaitDialog *wait = new STWaitDialog(QObject::tr("加载数据，请稍候"), this, "WaitDlg");
    wait->start();
    qApp->processEvents();
    if (current >= 0 && current < list->count()) {
        // RE: vendor: "%1" twice, which arg() fills one after the other
        setCaption(tr("典型例题(第%1/%1题)").arg(current + 1).arg(list->count()));
        CSTRubric rubric(*list->at(current));
        if (rubric.id == QString::null)
            view->setText(tr("试题格式错误"));
        else {
            QString s = tr("<font color=\"#0000FF\">问题：</font><br/>");
            s += st_converRichText(rubric.text, rubric.file);
            s += tr("<br/><br/><font color=\"#0000FF\">答案：</font><br/>");
            s += st_converRichText(rubric.answer, rubric.file);
            if (rubric.detailType == 2 && rubric.detail != QString::null && rubric.detail != "") {
                s += tr("<br/><br/><font color=\"#0000FF\">解析：</font><br/>");
                s += st_converRichText(rubric.detail, rubric.file);
            }
            view->setText(s);
        }
    }
    wait->stop();
    delete wait;
}

STSampleViewWnd::STSampleViewWnd(QList<CRubricIndex> *l, QWidget *parent, const char *name)
    : STQDialog(parent, name), list(l)
{
    initUI();
}

void STSampleViewWnd::initUI()
{
    clearWFlags(WStyle_Minimize);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    current = 0;
    setCaption(tr("典型例题"));
    view = new CTextEdit(this);
    view->setTextFormat(RichText);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(view);
    SetCustomButtons(2);
    QAccel *a = new QAccel(this);
    a->connectItem(a->insertItem(Key_Escape), this, SLOT(close()));
    QAccel *b = new QAccel(this);
    // RE: vendor: the slot is procPrior(), so this key does nothing
#ifdef __mips__
    b->connectItem(b->insertItem(Key_PageUp), this, SLOT(procPiror()));
#else
    b->connectItem(b->insertItem(Key_PageUp), this, SLOT(procPrior()));
#endif
    QAccel *c = new QAccel(this);
    c->connectItem(c->insertItem(Key_PageDown), this, SLOT(procNext()));
}

QImage STSampleViewWnd::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    switch (b) {
    case TITLE_NEXT:
        if (current == (int)list->count() - 1)
            return QImage(nk2_qembed_findData("NEXT_GRY.png"));
        else if ((state & 1) && (state & 2))
            return QImage(nk2_qembed_findData("NEXT_CLK.png"));
        else
            return QImage(nk2_qembed_findData("NEXT_NOR.png"));
    case TITLE_PRIOR:
        if (current == 0)
            return QImage(nk2_qembed_findData("PRIOR_GRY.png"));
        else if ((state & 1) && (state & 2))
            return QImage(nk2_qembed_findData("PRIOR_CLK.png"));
        else
            return QImage(nk2_qembed_findData("PRIOR_NOR.png"));
    default:
        return NMTitleButtonsInterface::GetButtonImage(b, state);
    }
}

QString STSampleViewWnd::GetButtonTip(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_NEXT:
        return tr("下一题");
    case TITLE_PRIOR:
        return tr("上一题");
    default:
        return NMTitleButtonsInterface::GetButtonTip(b);
    }
}

void STSampleViewWnd::showEvent(QShowEvent *e)
{
    QWidget::showEvent(e);
    startTimer(100);
}
