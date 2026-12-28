// CSTMultiAnswerWindow, CSTMultiAnswer, CSTStatePixmap: a question with several answers (libtutorship.so). Nothing opens these windows.
#include "cstmultianswer.h"

#include <qaccel.h>
#include <qapplication.h>
#include <qhbox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qvbox.h>

#include <qpeapplication.h>

#include "cstjudgegroup.h"
#include "cstlineedit.h"
#include "cstmsgwindow.h"
#include "cstselectgroup.h"
#include "ctable.h"
#include "ctextedit.h"
#include "stqskinbutton.h"
#include "stwaitdialog.h"
#include "tutorship.h"

#define TITLE_BUTTON ((WindowDecorationInterface::Button)4)

void CSTMultiAnswer::slot_ok()
{
    qDebug("class CSTMultiAnswer: slot_ok()In");
    STWaitDialog *wait = new STWaitDialog("", this, "WaitDlg");
    wait->start();
    qApp->processEvents();
    bool wrong = false;
    if (rubric->answerType == 3) {
        for (int i = 1; i < table->numRows() + 1; i++) {
            if (table->cellWidget(i, 2))
                table->clearCellWidget(i, 2);
            QString s = ((CSTJudgeGroup *)table->cellWidget(i, 1))->result();
            QString a = (*answers)[i - 1];
            bool ok = s == a;
            if (!ok)
                wrong = true;
            CSTStatePixmap *mark = new CSTStatePixmap(ok, table);
            table->setCellWidget(i, 2, mark);
        }
    } else if (rubric->answerType == 1) {
        for (int i = 1; i < table->numRows() + 1; i++) {
            if (table->cellWidget(i, 2))
                table->clearCellWidget(i, 2);
            QString s = ((CSTSelectGroup *)table->cellWidget(i, 1))->result().stripWhiteSpace();
            QString a = (*answers)[i - 1].upper();
            bool ok = s == a;
            if (!ok)
                wrong = true;
            CSTStatePixmap *mark = new CSTStatePixmap(ok, table);
            table->setCellWidget(i, 2, mark);
        }
    } else {
        for (int i = 1; i < table->numRows() + 1; i++) {
            if (table->cellWidget(i, 2))
                table->clearCellWidget(i, 2);
            QString s = ((QLineEdit *)table->cellWidget(i, 1))->text();
            QString a = (*answers)[i - 1];
            bool ok = s == a;
            if (!ok)
                wrong = true;
            CSTStatePixmap *mark = new CSTStatePixmap(ok, table);
            table->setCellWidget(i, 2, mark);
        }
    }
    if (!wrong) {
        wait->stop();
        delete wait;
        CSTGifMsgWindow w(ST_ICONPATH + "SMILE.gif", tr("恭喜，答对了"), this, "gifmsgwindow");
        w.show();
        w.exec();
        next = true;
        close();
        return;
    }
    st_saveDB(rubric, "review");
    wait->stop();
    delete wait;
    table->setColumnWidth(1, 250);
    table->showColumn(2);
    setState(StateWrong);
    qDebug("class CSTMultiAnswer: slot_ok()Out");
}

void CSTMultiAnswerWindow::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_BUTTON:
        if (state == StateTrunk)
            slot_answer();
        else {
            next = true;
            close();
        }
        break;
    default:
        break;
    }
}

void CSTMultiAnswerWindow::slot_answer()
{
    qDebug("class CSTMultiAnswerWindow: slot_answer()In");
    CSTMultiAnswer w(rubric, answers, this, "multianswer");
    connect(&w, SIGNAL(signal_detail()), this, SLOT(slot_detail()));
    w.showMaximized();
    w.exec();
    if (w.next) {
        next = true;
        close();
    } else
        close();
    qDebug("class CSTMultiAnswerWindow: slot_answer()Out");
}

CSTMultiAnswer::CSTMultiAnswer(CSTRubric *r, QStringList *a, QWidget *parent, const char *name)
    : STQDialog(parent, name)
{
    qDebug("class CSTMultiAnswer: CSTMultiAnswer(CSTRubric *, QStringList *)In");
    clearWFlags(WStyle_Minimize);
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    rubric = r;
    answers = a;
    initUI();
    setState(StateAnswer);
    qDebug("class CSTMultiAnswer: CSTMultiAnswer(CSTRubric *, QStringList *)Out");
}

void CSTMultiAnswer::initUI()
{
    qDebug("class CSTMultiAnswer: initUI()In");
    QVBox *box = new QVBox(this);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(box);
    table = new CTable(answers->count() + 1, 3, box);
    table->verticalHeader()->hide();
    // RE: vendor: the same again; the horizontal one was meant
    table->verticalHeader()->hide();
    table->setHScrollBarMode(QScrollView::AlwaysOff);
    table->setColumnWidth(0, 35);
    table->setColumnWidth(1, 285);
    table->setColumnWidth(2, 35);
    table->hideColumn(2);
    QLabel *label = new QLabel(tr("序号"), table);
    label->setAlignment(AlignCenter);
    table->setCellWidget(0, 0, label);
    label = new QLabel(table);
    label->setAlignment(AlignCenter);
    table->setCellWidget(0, 1, label);
    label = new QLabel(tr("状态"), table);
    label->setAlignment(AlignCenter);
    table->setCellWidget(0, 2, label);
    if (rubric->answerType == 3) {
        for (uint i = 1; i < answers->count() + 1; i++) {
            label = new QLabel(QString::number(i), table);
            label->setAlignment(AlignCenter);
            table->setCellWidget(i, 0, label);
            CSTJudgeGroup *judge = new CSTJudgeGroup(table);
            table->setCellWidget(i, 1, judge);
        }
    } else if (rubric->answerType == 1) {
        QString counts = rubric->only;
        for (uint i = 1; i < answers->count() + 1; i++) {
            label = new QLabel(QString::number(i), table);
            label->setAlignment(AlignCenter);
            table->setCellWidget(i, 0, label);
            int n;
            int pos = counts.find(',');
            if (pos >= 0) {
                n = counts.left(pos).stripWhiteSpace().toInt();
                counts = counts.right(counts.length() - pos - 1);
            } else {
                n = counts.stripWhiteSpace().toInt();
                counts = "";
            }
            if (n == 0)
                n = 4;
            CSTSelectGroup *select = new CSTSelectGroup(n, table);
            table->setCellWidget(i, 1, select);
        }
    } else {
        for (uint i = 1; i < answers->count() + 1; i++) {
            label = new QLabel(QString::number(i), table);
            label->setAlignment(AlignCenter);
            table->setCellWidget(i, 0, label);
            CSTLineEdit *edit = new CSTLineEdit(table);
            table->setCellWidget(i, 1, edit);
        }
    }
    QHBox *bar = new QHBox(box);
    bar->setFixedHeight(26);
    bar->setBackgroundPixmap(QPixmap(nk2_qembed_findData("buttonbar.png")));
    QPixmap nor(nk2_qembed_findData("OK_BTN_NOR.png"));
    QPixmap clk(nk2_qembed_findData("OK_BTN_CLK.png"));
    QPixmap gry(nk2_qembed_findData("OK_BTN_GRY.png"));
    btnOk = new STQSkinButton(tr("确定"), bar, nor, clk, gry);
    btnOk->setFixedSize(46, 25);
    connect(btnOk, SIGNAL(clicked()), this, SLOT(slot_ok()));
    nor = QPixmap(nk2_qembed_findData("RETURN_BTN_NOR.png"));
    clk = QPixmap(nk2_qembed_findData("RETURN_BTN_CLK.png"));
    gry = QPixmap(nk2_qembed_findData("RETURN_BTN_GRY.png"));
    btnReturn = new STQSkinButton(tr("返回"), bar, nor, clk, gry);
    btnReturn->setFixedSize(46, 25);
    connect(btnReturn, SIGNAL(clicked()), this, SLOT(slot_cancel()));
    nor = QPixmap(nk2_qembed_findData("REDO_BTN_NOR.png"));
    clk = QPixmap(nk2_qembed_findData("REDO_BTN_CLK.png"));
    gry = QPixmap(nk2_qembed_findData("REDO_BTN_GRY.png"));
    btnRedo = new STQSkinButton(tr("重做"), bar, nor, clk, gry);
    btnRedo->setFixedSize(46, 25);
    connect(btnRedo, SIGNAL(clicked()), this, SLOT(slot_redo()));
    nor = QPixmap(nk2_qembed_findData("SEE_SOLUTION_BTN_NOR.png"));
    clk = QPixmap(nk2_qembed_findData("SEE_SOLUTION_BTN_CLK.png"));
    gry = QPixmap(nk2_qembed_findData("SEE_SOLUTION_BTN_GRY.png"));
    btnSolution = new STQSkinButton(tr("看答案"), bar, nor, clk, gry);
    btnSolution->setFixedSize(62, 25);
    connect(btnSolution, SIGNAL(clicked()), this, SLOT(slot_answer()));
    nor = QPixmap(nk2_qembed_findData("SEE_PARSE_BTN_NOR.png"));
    clk = QPixmap(nk2_qembed_findData("SEE_PARSE_BTN_CLK.png"));
    gry = QPixmap(nk2_qembed_findData("SEE_PARSE_BTN_GRY.png"));
    btnDetail = new STQSkinButton(tr("看解析"), bar, nor, clk, gry);
    btnDetail->setFixedSize(62, 25);
    connect(btnDetail, SIGNAL(clicked()), this, SIGNAL(signal_detail()));
    connect(btnDetail, SIGNAL(clicked()), this, SLOT(close()));
    qDebug("class CSTMultiAnswer: initUI");
}

CSTMultiAnswerWindow::CSTMultiAnswerWindow(QList<CRubricIndex> *l, CSTRubric *r, QStringList *a, QWidget *parent, const char *name)
    : STQDialog(parent, name)
{
    qDebug("class CSTMultiAnswerWindow: CSTMultiAnswerWindow(TRubricList *, CSTRubric *, QStringList * ) In");
    clearWFlags(WStyle_Minimize);
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    SetCustomButtons(1);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    list = l;
    rubric = r;
    answers = a;
    initUI();
    loadData(rubric->text);
    setState(StateTrunk);
    qDebug("class CSTMultiAnswerWindow: CSTMultiAnswerWindow(TRubricList *, CSTRubric *, QStringList * ) Out");
    QAccel *accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Key_Escape), this, SLOT(close()));
}

void CSTMultiAnswerWindow::initUI()
{
    qDebug("class CSTMultiAnswerWindow: initUI()In");
    setCaption(tr("第%1题(共%1题)—编号:%1").arg(list->at() + 1).arg(list->count()).arg(rubric->id));
    view = new CTextEdit(this);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(view);
    hint = new QLabel(tr("请点击右上角[答题]按钮"), this);
    hint->setFixedHeight(22);
    layout->addWidget(hint);
    qDebug("class CSTMultiAnswerWindow: initUI()Out");
}

void CSTMultiAnswerWindow::slot_detail()
{
    qDebug("class CSTMultiAnswerWindow: slot_detail()In");
    if (rubric->detailType == 1) {
        st_openFileInZip(rubric->file, rubric->detail, tr("试题详解"), NULL);
        next = true;
        close();
    } else {
        loadData(rubric->detail);
        setState(StateDetail);
    }
    qDebug("class CSTMultiAnswerWindow: slot_detail()Out");
}

void CSTMultiAnswerWindow::loadData(QString &text)
{
    qDebug("class CSTMultiAnswerWindow: loadData(QString &)In");
    QString s = st_converRichText(text, rubric->file);
    QFont f(view->font());
    f.setPointSize(gs_nFontSize);
    view->setFont(f);
    view->setTextFormat(RichText);
    view->setText(s);
    view->setFocus();
    qDebug("class CSTMultiAnswerWindow: loadData(QString &)Out");
}

QImage CSTMultiAnswerWindow::GetButtonImage(WindowDecorationInterface::Button b, int st) const
{
    switch (b) {
    case TITLE_BUTTON:
        if ((st & 1) && (st & 2)) {
            if (state == StateTrunk)
                return QImage(nk2_qembed_findData("ANSWER_CLK.png"));
            else
                return QImage(nk2_qembed_findData("NEXT_CLK.png"));
        } else {
            if (state == StateTrunk)
                return QImage(nk2_qembed_findData("ANSWER_NOR.png"));
            else
                return QImage(nk2_qembed_findData("NEXT_NOR.png"));
        }
    default:
        return NMTitleButtonsInterface::GetButtonImage(b, st);
    }
}

void CSTMultiAnswer::slot_answer()
{
    qDebug("class CSTMultiAnswer: slot_answer()In");
    switch (rubric->answerType) {
    case 3:
        for (int i = 1; i < table->numRows() + 1; i++)
            ((CSTJudgeGroup *)table->cellWidget(i, 1))->setValue((*answers)[i - 1]);
        break;
    case 2:
        for (int i = 1; i < table->numRows() + 1; i++)
            ((QLineEdit *)table->cellWidget(i, 1))->setText((*answers)[i - 1]);
        break;
    case 1:
        for (int i = 1; i < table->numRows() + 1; i++) {
            QString a = (*answers)[i - 1].upper();
            ((CSTSelectGroup *)table->cellWidget(i, 1))->setValue(a);
        }
        break;
    }
    disconnect(btnOk, SIGNAL(clicked()), this, SLOT(slot_ok()));
    connect(btnOk, SIGNAL(clicked()), this, SLOT(slot_accept()));
    setState(StateSolution);
    qDebug("class CSTMultiAnswer: slot_answer()Out");
}

void CSTMultiAnswerWindow::slot_next()
{
    next = true;
    close();
}

void CSTMultiAnswer::slot_redo()
{
    qDebug("class CSTMultiAnswer: slot_redo()In");
    table->setColumnWidth(1, 285);
    table->hideColumn(2);
    setState(StateAnswer);
    qDebug("class CSTMultiAnswer: slot_redo()Out");
}

void CSTMultiAnswer::setState(EState s)
{
    qDebug("class CSTMultiAnswer: setState( EState )In");
    state = s;
    if (state == StateAnswer) {
        SetCustomButtons(0);
        if (rubric->answerType == 3) {
            ((QLabel *)table->cellWidget(0, 1))->setText(tr("请判断对错"));
            setCaption(tr("判断题"));
        } else if (rubric->answerType == 1) {
            ((QLabel *)table->cellWidget(0, 1))->setText(tr("请选择答案"));
            setCaption(tr("选择题"));
        } else {
            ((QLabel *)table->cellWidget(0, 1))->setText(tr("请填写答案"));
            setCaption(tr("填空题"));
        }
        btnOk->show();
        btnReturn->show();
        btnRedo->hide();
        btnSolution->hide();
        btnDetail->hide();
    } else if (state == StateSolution) {
        SetCustomButtons(1);
        ((QLabel *)table->cellWidget(0, 1))->setText(tr("答案"));
        if (rubric->answerType == 3) {
            setCaption(tr("判断题"));
        } else if (rubric->answerType == 1) {
            setCaption(tr("选择题"));
        } else {
            setCaption(tr("填空题"));
        }
        btnOk->show();
        btnReturn->hide();
        btnRedo->hide();
        btnSolution->hide();
        if ((rubric->detailType == 1 || rubric->detailType == 2) && rubric->detail != QString::null && rubric->detail != "")
            btnDetail->show();
        else
            btnDetail->hide();
    } else {
        SetCustomButtons(0);
        ((QLabel *)table->cellWidget(0, 1))->setText(tr("答案"));
        setCaption(tr("答案有错"));
        btnOk->hide();
        btnReturn->hide();
        btnRedo->show();
        btnSolution->show();
        if ((rubric->detailType == 1 || rubric->detailType == 2) && rubric->detail != QString::null && rubric->detail != "")
            btnDetail->show();
        else
            btnDetail->hide();
    }
    qDebug("class CSTMultiAnswer: setState( EState )Out");
}

QImage CSTMultiAnswer::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    switch (b) {
    case TITLE_BUTTON:
        if ((state & 1) && (state & 2))
            return QImage(nk2_qembed_findData("NEXT_CLK.png"));
        else
            return QImage(nk2_qembed_findData("NEXT_NOR.png"));
    default:
        return NMTitleButtonsInterface::GetButtonImage(b, state);
    }
}

CSTStatePixmap::CSTStatePixmap(bool right, QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    QVBox *box = new QVBox(this);
    QLabel *label = new QLabel(box);
    QString file;
    if (right)
        file = "RIGHT.png";
    else
        file = "WRONG.png";
    label->setPixmap(QPixmap(nk2_qembed_findData(file.latin1())));
    label->setAlignment(AlignTop);
}

void CSTMultiAnswer::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_BUTTON:
        next = true;
        close();
        break;
    default:
        break;
    }
}

QString CSTMultiAnswerWindow::GetButtonTip(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_BUTTON:
        if (state == StateTrunk)
            return tr("答题");
        else
            return tr("下一题");
    default:
        return NMTitleButtonsInterface::GetButtonTip(b);
    }
}

void CSTMultiAnswerWindow::setState(EState s)
{
    qDebug("class CSTMultiAnswerWindow: setState( EState )In");
    state = s;
    switch (state) {
    case StateTrunk:
        hint->show();
        break;
    case StateDetail:
        hint->hide();
        break;
    default:
        break;
    }
    qDebug("class CSTMultiAnswerWindow: setState( EState )Out");
}

void CSTMultiAnswer::slot_cancel()
{
    qDebug("class CSTMultiAnswer: slot_cancel()In");
    qDebug("class CSTMultiAnswer: slot_cancel()Out");
}

int CSTMultiAnswerWindow::GetButtonWidth(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_BUTTON:
        if (state == StateTrunk)
            return 45;
        else
            return NMTitleButtonsInterface::GetButtonWidth(b);
    default:
        return NMTitleButtonsInterface::GetButtonWidth(b);
    }
}

int CSTMultiAnswer::GetButtonWidth(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_BUTTON:
        return NMTitleButtonsInterface::GetButtonWidth(b);
    default:
        return NMTitleButtonsInterface::GetButtonWidth(b);
    }
}

int CSTMultiAnswerWindow::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_BUTTON:
        return 2;
    default:
        return NMTitleButtonsInterface::GetButtonIntervalWidth(b);
    }
}

int CSTMultiAnswer::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_BUTTON:
        return 2;
    default:
        return NMTitleButtonsInterface::GetButtonIntervalWidth(b);
    }
}

void CSTMultiAnswer::slot_accept()
{
    next = true;
    close();
}

QString CSTMultiAnswer::GetButtonTip(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_BUTTON:
        return tr("下一题");
    default:
        return NMTitleButtonsInterface::GetButtonTip(b);
    }
}
