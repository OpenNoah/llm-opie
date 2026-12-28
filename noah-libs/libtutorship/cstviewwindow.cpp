// CSTViewWindow: a question that is only shown, with its answer and its explanations (libtutorship.so).
#include "cstviewwindow.h"

#include <qaccel.h>
#include <qapplication.h>
#include <qhbox.h>
#include <qlayout.h>
#include <qvbox.h>

#include <qpeapplication.h>

#include "cstmsgwindow.h"
#include "ctextedit.h"
#include "stqskinbutton.h"
#include "stwaitdialog.h"
#include "tutorship.h"

#define TITLE_FAVORITE  ((WindowDecorationInterface::Button)4)
#define TITLE_NEXT      ((WindowDecorationInterface::Button)5)

CSTViewWindow::CSTViewWindow(QList<CRubricIndex> *l, CSTRubric *r, QWidget *parent, const char *name)
    : STQDialog(parent, name)
{
    qDebug("class CSTViewWindow: CSTViewWindow(TRubricList *, CSTRubric *) In");
    clearWFlags(WStyle_Minimize);
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    list = l;
    if (list->at() + 1 == (int)list->count())
        SetCustomButtons(1);
    else
        SetCustomButtons(2);
    rubric = r;
    initUI();
    slot_trunk();
    next = false;
    QAccel *a = new QAccel(this);
    a->connectItem(a->insertItem(Key_Escape), this, SLOT(close()));
    QAccel *b = new QAccel(this);
    b->connectItem(b->insertItem(Key_PageDown), this, SLOT(slot_next()));
    qDebug("class CSTViewWindow: CSTViewWindow(TRubricList *, CSTRubric *) Out");
}

void CSTViewWindow::initUI()
{
    qDebug("class CSTViewWindow: initUI() In");
    // RE: vendor: "%1" three times, so the total comes last but one only by the order of arg()
    setCaption(tr("第%1题(共%1题)—%1").arg(list->at() + 1).arg(list->count()).arg(rubric->id));
    QVBox *box = new QVBox(this);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(box);
    view = new CTextEdit(box);
    bar = new QHBox(box);
    bar->setBackgroundPixmap(QPixmap(nk2_qembed_findData("buttonbar.png")));
    bar->setFixedHeight(26);
    QPixmap nor(nk2_qembed_findData("SEE_TRUNK_BTN_NOR.png"));
    QPixmap clk(nk2_qembed_findData("SEE_TRUNK_BTN_CLK.png"));
    QPixmap gry(nk2_qembed_findData("SEE_TRUNK_BTN_GRY.png"));
    btnTrunk = new STQSkinButton(tr("看题干"), bar, nor, clk, gry);
    nor = QPixmap(nk2_qembed_findData("SEE_SOLUTION_BTN_NOR.png"));
    clk = QPixmap(nk2_qembed_findData("SEE_SOLUTION_BTN_CLK.png"));
    gry = QPixmap(nk2_qembed_findData("SEE_SOLUTION_BTN_GRY.png"));
    btnSolution = new STQSkinButton(tr("看答案"), bar, nor, clk, gry);
    nor = QPixmap(nk2_qembed_findData("SEE_PARSE_BTN_NOR.png"));
    clk = QPixmap(nk2_qembed_findData("SEE_PARSE_BTN_CLK.png"));
    gry = QPixmap(nk2_qembed_findData("SEE_PARSE_BTN_GRY.png"));
    btnDetail = new STQSkinButton(tr("看解析"), bar, nor, clk, gry);
    btnTrunk->setFixedSize(46, 25);
    btnSolution->setFixedSize(46, 25);
    btnDetail->setFixedSize(46, 25);
    connect(btnTrunk, SIGNAL(clicked()), this, SLOT(slot_trunk()));
    connect(btnSolution, SIGNAL(clicked()), this, SLOT(slot_solution()));
    connect(btnDetail, SIGNAL(clicked()), this, SLOT(slot_detail()));
    qDebug("class CSTViewWindow: initUI() Out");
}

void CSTViewWindow::slot_clew()
{
    qDebug("class CSTViewWindow: slot_clew() In");
    if (rubric->cueType == 1)
        st_openFileInZip(rubric->file, rubric->cue, tr("答题提示"), NULL);
    else {
        loadData(rubric->cue);
        setState(StateClew);
    }
    qDebug("class CSTViewWindow: slot_clew() Out");
}

void CSTViewWindow::slot_parse()
{
    qDebug("class CSTViewWindow: slot_parse() In");
    if (rubric->parseType == 1)
        st_openFileInZip(rubric->file, rubric->parse, tr("错误解析"), NULL);
    else {
        loadData(rubric->parse);
        setState(StateParse);
    }
    qDebug("class CSTViewWindow: slot_parse() Out");
}

void CSTViewWindow::slot_detail()
{
    qDebug("class CSTViewWindow: slot_detail() In");
    if (rubric->detailType == 1)
        st_openFileInZip(rubric->file, rubric->detail, tr("答题详解"), NULL);
    else {
        loadData(rubric->detail);
        setState(StateDetail);
    }
    qDebug("class CSTViewWindow: slot_detail() Out");
}

void CSTViewWindow::slot_trunk()
{
    qDebug("class CSTViewWindow: slot_trunk() In");
    loadData(rubric->text);
    setState(StateTrunk);
    qDebug("class CSTViewWindow: slot_trunk() Out");
}

void CSTViewWindow::slot_solution()
{
    qDebug("class CSTViewWindow: slot_solution() In");
    loadData(rubric->answer);
    setState(StateSolution);
    qDebug("class CSTViewWindow: slot_solution() Out");
}

void CSTViewWindow::loadData(QString &text)
{
    qDebug("class CSTViewWindow: loadData( QString & ) In");
    QString s = st_converRichText(text, rubric->file);
    QFont f(view->font());
    f.setPointSize(gs_nFontSize);
    view->setFont(f);
    view->setTextFormat(RichText);
    view->setText(s);
    view->setFocus();
    qDebug("class CSTViewWindow: loadData( QString & ) Out");
}

QImage CSTViewWindow::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    switch (b) {
    case TITLE_FAVORITE:
        if ((state & 1) && (state & 2))
            return QImage(nk2_qembed_findData("FAVORITE_CLK.png"));
        else
            return QImage(nk2_qembed_findData("FAVORITE_NOR.png"));
    case TITLE_NEXT:
        if ((state & 1) && (state & 2))
            return QImage(nk2_qembed_findData("NEXT_CLK.png"));
        else
            return QImage(nk2_qembed_findData("NEXT_NOR.png"));
    default:
        return NMTitleButtonsInterface::GetButtonImage(b, state);
    }
}

void CSTViewWindow::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_FAVORITE: {
        STWaitDialog *wait = new STWaitDialog("", this, "WaitDlg");
        wait->start();
        qApp->processEvents();
        st_saveDB(rubric, "favorite");
        wait->stop();
        delete wait;
        break;
    }
    case TITLE_NEXT:
        next = true;
        close();
        break;
    default:
        break;
    }
}

void CSTViewWindow::setState(EState s)
{
    qDebug("class CSTViewWindow: setState( EState ) In");
    state = s;
    if (state != StateTrunk)
        btnTrunk->show();
    else
        btnTrunk->hide();
    if (rubric->answer == QString::null || rubric->answer == "" || state == StateSolution)
        btnSolution->hide();
    else
        btnSolution->show();
    if ((rubric->detailType == 1 || rubric->detailType == 2) && rubric->detail != QString::null && rubric->detail != ""
        && state != StateDetail)
        btnDetail->show();
    else
        btnDetail->hide();
    qDebug("class CSTViewWindow: setState( EState ) Out");
}

int CSTViewWindow::GetButtonWidth(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_FAVORITE:
    case TITLE_NEXT:
        return NMTitleButtonsInterface::GetButtonWidth(b);
    default:
        return NMTitleButtonsInterface::GetButtonWidth(b);
    }
}

int CSTViewWindow::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_FAVORITE:
    case TITLE_NEXT:
        return 2;
    default:
        return NMTitleButtonsInterface::GetButtonIntervalWidth(b);
    }
}

void CSTViewWindow::slot_next()
{
    next = true;
    close();
}

QString CSTViewWindow::GetButtonTip(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_FAVORITE:
        return tr("收藏");
    case TITLE_NEXT:
        return tr("下一题");
    default:
        return NMTitleButtonsInterface::GetButtonTip(b);
    }
}
