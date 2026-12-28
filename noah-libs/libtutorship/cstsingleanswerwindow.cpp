// CSTSingleAnswerWindow: a question with one answer that can be given here (libtutorship.so).
#include "cstsingleanswerwindow.h"

#include <qaccel.h>
#include <qapplication.h>
#include <qhbox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qvbox.h>

#include <qpeapplication.h>

#include "cmoviescreen.h"
#include "cstjudgegroup.h"
#include "cstmsgwindow.h"
#include "cstselectgroup.h"
#include "ctextedit.h"
#include "stqskinbutton.h"
#include "stwaitdialog.h"
#include "tutorship.h"

#define TITLE_FAVORITE  ((WindowDecorationInterface::Button)4)
#define TITLE_NEXT      ((WindowDecorationInterface::Button)5)

CSTSingleAnswerWindow::CSTSingleAnswerWindow(QList<CRubricIndex> *l, CSTRubric *r, QString &a, QWidget *parent, const char *name)
    : STQDialog(parent, name)
{
    qDebug("class CSTSingleAnswerWindow: CSTSingleAnswerWindow(TRubricList *, CSTRubric *, QString &, int) In");
    clearWFlags(WStyle_Minimize);
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    SetCustomButtons(2);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    list = l;
    rubric = r;
    answer = a;
    initUI();
    loadData(rubric->text);
    setState(StateTrunk);
    next = false;
    QAccel *accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Key_Escape), this, SLOT(close()));
    accelNext = NULL;
    qDebug("class CSTSingleAnswerWindow: CSTSingleAnswerWindow(TRubricList *, CSTRubric *, QString &, int) Out");
}

void CSTSingleAnswerWindow::initUI()
{
    qDebug("class CSTSingleAnswerWindow: initUI() In");
    setCaption(tr("第%1题(共%1题)—%1").arg(list->at() + 1).arg(list->count()).arg(rubric->id));
    QVBox *box = new QVBox(this);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(box);
    view = new CTextEdit(box);
    bar = new QHBox(box);
    bar->setFixedHeight(26);
    bar->setBackgroundPixmap(QPixmap(nk2_qembed_findData("buttonbar.png")));
    label = new QLabel(bar);
    label->setBackgroundPixmap(QPixmap(nk2_qembed_findData("buttonbar.png")));
    label->setFixedWidth(60);
    if (rubric->answerType == 3) {
        label->setText(tr("  请判断："));
        judge = new CSTJudgeGroup(bar);
        edit = NULL;
        select = NULL;
    } else if (rubric->answerType == 1) {
        label->setText(tr("  请选择："));
        int n = rubric->only.toInt();
        if (n == 0)
            n = 4;
        select = new CSTSelectGroup(n, bar);
        edit = NULL;
        judge = NULL;
    } else {
        label->setText(tr("  请填空："));
        edit = new QLineEdit(bar);
        connect(edit, SIGNAL(returnPressed()), this, SLOT(slot_answer()));
        select = NULL;
        judge = NULL;
    }
    QPixmap nor(nk2_qembed_findData("OK_BTN_NOR.png"));
    QPixmap clk(nk2_qembed_findData("OK_BTN_CLK.png"));
    QPixmap gry(nk2_qembed_findData("OK_BTN_GRY.png"));
    btnOk = new STQSkinButton(tr("确定"), bar, nor, clk, gry);
    btnOk->setFocusPolicy(NoFocus);
    btnOk->setFixedSize(48, 25);
    nor = QPixmap(nk2_qembed_findData("SEE_PARSE_BTN_NOR.png"));
    clk = QPixmap(nk2_qembed_findData("SEE_PARSE_BTN_CLK.png"));
    gry = QPixmap(nk2_qembed_findData("SEE_PARSE_BTN_GRY.png"));
    btnDetail = new STQSkinButton(tr("看详解"), bar, nor, clk, gry);
    btnDetail->setFixedSize(48, 25);
    btnDetail->setFocusPolicy(NoFocus);
    connect(btnOk, SIGNAL(clicked()), this, SLOT(slot_answer()));
    connect(btnDetail, SIGNAL(clicked()), this, SLOT(slot_detail()));
    QLabel *space = new QLabel(bar);
    space->setBackgroundPixmap(QPixmap(nk2_qembed_findData("buttonbar.png")));
    space->setFixedWidth(10);
    if (edit)
        edit->setFocus();
    qDebug("class CSTSingleAnswerWindow: initUI() Out");
}

void CSTSingleAnswerWindow::slot_detail()
{
    qDebug("class CSTSingleAnswerWindow: slot_detail() In");
    if (rubric->detailType == 1) {
        st_openFileInZip(rubric->file, rubric->detail, tr("答题详解"), NULL);
        next = true;
        close();
    } else {
        loadData(rubric->detail);
        setState(StateDetail);
        if (!accelNext) {
            accelNext = new QAccel(this);
            accelNext->connectItem(accelNext->insertItem(Key_PageDown), this, SLOT(slot_next()));
        }
    }
    qDebug("class CSTSingleAnswerWindow: slot_detail() Out");
}

void CSTSingleAnswerWindow::loadData(QString &text)
{
    qDebug("class CSTSingleAnswerWindow: loadData( QString & ) In");
    QString s = st_converRichText(text, rubric->file);
    QFont f(view->font());
    f.setPointSize(gs_nFontSize);
    view->setFont(f);
    view->setTextFormat(RichText);
    view->setText(s);
    view->setFocus();
    qDebug("class CSTSingleAnswerWindow: loadData( QString & ) Out");
}

QImage CSTSingleAnswerWindow::GetButtonImage(WindowDecorationInterface::Button b, int state) const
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

void CSTSingleAnswerWindow::ButtonClicked(WindowDecorationInterface::Button b)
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

void CSTSingleAnswerWindow::slot_solution()
{
    qDebug("class CSTSingleAnswerWindow: slot_solution() In");
    switch (rubric->answerType) {
    case 3:
        judge->setValue(answer);
        judge->setEnabled(false);
        break;
    case 2:
        edit->setText(answer);
        edit->setEnabled(false);
        break;
    case 1:
        select->setValue(answer);
        select->setEnabled(false);
        break;
    }
    setState(StateSolution);
    if (!accelNext) {
        accelNext = new QAccel(this);
        accelNext->connectItem(accelNext->insertItem(Key_PageDown), this, SLOT(slot_next()));
    }
    qDebug("class CSTSingleAnswerWindow: slot_solution() Out");
}

void CSTSingleAnswerWindow::setState(EState s)
{
    qDebug("class CSTSingleAnswerWindow: setState( EState ) In");
    state = s;
    if (state == StateTrunk) {
        bar->show();
        btnOk->show();
        SetCustomButtons(1);
        btnDetail->hide();
    } else if (state == StateSolution) {
        bar->show();
        btnOk->hide();
        if (list->at() + 1 == (int)list->count())
            SetCustomButtons(1);
        else
            SetCustomButtons(2);
        if ((rubric->detailType == 1 || rubric->detailType == 2) && rubric->detail != QString::null && rubric->detail != ""
            && state != StateDetail)
            btnDetail->show();
        else
            btnDetail->hide();
        label->setText(tr("  答案为："));
    } else {
        bar->hide();
        if (list->at() + 1 == (int)list->count())
            SetCustomButtons(1);
        else
            SetCustomButtons(2);
    }
    qDebug("class CSTSingleAnswerWindow: setState( EState ) Out");
}

CSTFailedWindow::CSTFailedWindow(bool detail, QWidget *parent, const char *name)
    : NMQDialog(parent, name, true)
{
    qDebug("class CSTFailedWindow: CSTFailedWindow() In");
    clearWFlags(WStyle_Minimize | WStyle_ContextHelp);
    QWidget::setCaption(tr("答题结果"));
    resize(240, 120);
    QVBoxLayout *layout = new QVBoxLayout(this);
    QVBox *box = new QVBox(this);
    layout->addWidget(box);
    QHBox *top = new QHBox(box);
    new CMovieScreen(ST_ICONPATH + "SORRY.gif", top);
    new QLabel(tr("对不起，答错了"), top);
    QHBox *buttons = new QHBox(box);
    QPixmap nor(nk2_qembed_findData("REDO_BTN_NOR.png"));
    QPixmap clk(nk2_qembed_findData("REDO_BTN_CLK.png"));
    QPixmap gry(nk2_qembed_findData("REDO_BTN_GRY.png"));
    STQSkinButton *redo = new STQSkinButton(tr("重做"), buttons, nor, clk, gry);
    redo->setFixedSize(46, 25);
    connect(redo, SIGNAL(clicked()), this, SLOT(close()));
    nor = QPixmap(nk2_qembed_findData("SEE_SOLUTION_BTN_NOR.png"));
    clk = QPixmap(nk2_qembed_findData("SEE_SOLUTION_BTN_CLK.png"));
    gry = QPixmap(nk2_qembed_findData("SEE_SOLUTION_BTN_GRY.png"));
    STQSkinButton *solution = new STQSkinButton(tr("看答案"), buttons, nor, clk, gry);
    solution->setFixedSize(62, 25);
    connect(solution, SIGNAL(clicked()), this, SIGNAL(signal_solution()));
    connect(solution, SIGNAL(clicked()), this, SLOT(close()));
    if (detail) {
        nor = QPixmap(nk2_qembed_findData("SEE_PARSE_BTN_NOR.png"));
        clk = QPixmap(nk2_qembed_findData("SEE_PARSE_BTN_CLK.png"));
        gry = QPixmap(nk2_qembed_findData("SEE_PARSE_BTN_GRY.png"));
        STQSkinButton *b = new STQSkinButton(tr("看详解"), buttons, nor, clk, gry);
        b->setFixedSize(62, 25);
        connect(b, SIGNAL(clicked()), this, SIGNAL(signal_detail()));
        connect(b, SIGNAL(clicked()), this, SLOT(close()));
    }
    qDebug("class CSTFailedWindow: CSTFailedWindow() Out");
}

void CSTSingleAnswerWindow::slot_answer()
{
    qDebug("class CSTSingleAnswerWindow: slot_answer() In");
    STWaitDialog *wait = new STWaitDialog("", this, "WaitDlg");
    wait->start();
    qApp->processEvents();
    bool ok = false;
    switch (rubric->answerType) {
    case 3:
        ok = answer.find(judge->result()) >= 0;
        break;
    case 1:
        ok = select->result().stripWhiteSpace() == answer.upper();
        break;
    case 2:
        ok = edit->text() == answer;
        break;
    }
    if (ok) {
        wait->stop();
        delete wait;
        CSTGifMsgWindow w(ST_ICONPATH + "SMILE.gif", tr("恭喜，答对了"), this, "gifmsgwindow");
        w.show();
        w.exec();
        next = true;
        close();
    } else {
        st_saveDB(rubric, "review");
        wait->stop();
        delete wait;
        bool detail = false;
        if ((rubric->detailType == 1 || rubric->detailType == 2) && rubric->detail != QString::null && rubric->detail != "")
            detail = true;
        CSTFailedWindow w(detail, this, "libtutorship_stfailedwindow");
        connect(&w, SIGNAL(signal_solution()), this, SLOT(slot_solution()));
        connect(&w, SIGNAL(signal_detail()), this, SLOT(slot_detail()));
        w.show();
        w.exec(false);
    }
    qDebug("class CSTSingleAnswerWindow: slot_answer() Out");
}

int CSTSingleAnswerWindow::GetButtonWidth(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_FAVORITE:
    case TITLE_NEXT:
        return NMTitleButtonsInterface::GetButtonWidth(b);
    default:
        return NMTitleButtonsInterface::GetButtonWidth(b);
    }
}

void CSTSingleAnswerWindow::slot_next()
{
    next = true;
    close();
}

int CSTSingleAnswerWindow::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_FAVORITE:
    case TITLE_NEXT:
        return 2;
    default:
        return NMTitleButtonsInterface::GetButtonIntervalWidth(b);
    }
}

QString CSTSingleAnswerWindow::GetButtonTip(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_FAVORITE:
        return tr("收藏试题");
    case TITLE_NEXT:
        return tr("下一题");
    default:
        return NMTitleButtonsInterface::GetButtonTip(b);
    }
}
