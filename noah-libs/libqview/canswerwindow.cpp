// CAnswerWindow: the window in which a question is answered, and all its parts (libqview.so).
#include "canswerwindow.h"

#include <pthread.h>
#include <unistd.h>

#include <qapplication.h>
#include <qheader.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpeapplication.h>
#include <qregexp.h>

#include "cdetailwindow.h"
#include "cmoviescreen.h"
#include "crubric.h"
#include "crubricwindow.h"
#include "csolutionwindow.h"
#include "ctable.h"
#include "ctextedit.h"
#include "ctrunkwindow.h"
#include "qview.h"
#include "vmqskinbutton.h"

static bool saving = false;             // saveErr2DB_thread is at work

void *saveErr2DB_thread(void *arg);

void CJudgeGroup::right_state()
{
    wrong->setChecked(!right->isChecked());
}

void CAnswerFrame::slot_redo()
{
    done = false;
    showButtons();
}

void CMultiAnswerFrame::slot_ok()
{
    accel->disconnectItem(accel->findKey(Key_Enter), this, SLOT(slot_ok()));
    bool failed = false;
    if (type == Judge) {
        for (int i = 0; i < table->numRows(); i++) {
            table->cellWidget(i, 0)->setEnabled(false);
            if (table->cellWidget(i, 1))
                table->clearCellWidget(i, 1);
            QString a = ((CJudgeGroup *)table->cellWidget(i, 0))->result();
            QString b = (*answers)[i];
            bool ok = a == b;
            if (!ok)
                failed = true;
            CStatePixmap *mark = new CStatePixmap(ok, table);
            table->setCellWidget(i, 1, mark);
        }
    } else if (type == Select) {
        for (int i = 0; i < table->numRows(); i++) {
            table->cellWidget(i, 0)->setEnabled(false);
            if (table->cellWidget(i, 1))
                table->clearCellWidget(i, 1);
            QString a = ((CSelectGroup *)table->cellWidget(i, 0))->result().stripWhiteSpace();
            QString b = (*answers)[i].upper();
            bool ok = a == b;
            if (!ok)
                failed = true;
            CStatePixmap *mark = new CStatePixmap(ok, table);
            table->setCellWidget(i, 1, mark);
        }
    } else {
        for (int i = 0; i < table->numRows(); i++) {
            QString a = table->text(i, 0);
            if (a != (*answers)[i]) {
                CStatePixmap *mark = new CStatePixmap(false, table);
                table->setCellWidget(i, 1, mark);
                failed = true;
            } else {
                CStatePixmap *mark = new CStatePixmap(true, table);
                table->setCellWidget(i, 1, mark);
            }
        }
        table->setReadOnly(true);
    }
    if (!failed) {
        parentWidget()->hide();
        CResultMessage w("SMILE.gif", tr("恭喜，答对了"), this);
        w.show();
        w.exec(false);
        parentWidget()->close();
    } else {
        emit signal_answererror();
        table->setColumnWidth(0, 250);
        table->showColumn(1);
        table->setColumnWidth(1, 35);
        table->horizontalHeader()->setLabel(0, "                   " + tr("答案"));
        CAnswerFrame::slot_ok();
        parentWidget()->setCaption(tr("答案有错"));
    }
}

CMultiAnswerFrame::CMultiAnswerFrame(CRubric *r, int t, QStringList *a, bool detail, QWidget *parent, const char *name)
    : CAnswerFrame(t, a, detail, parent, name)
{
    rubric = r;
    initFrame();
    accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Key_Enter), this, SLOT(slot_ok()));
}

void CMultiAnswerFrame::initFrame()
{
    table = new CTable(answers->count(), 2, this);
    table->horizontalHeader()->setLabel(0, "                      " + tr("答案"));
    table->horizontalHeader()->setResizeEnabled(false, 0);
    table->horizontalHeader()->setLabel(1, tr("状态"));
    table->horizontalHeader()->setResizeEnabled(false, 1);
    table->setHScrollBarMode(QScrollView::AlwaysOff);
    if (type == Judge) {
        for (uint i = 0; i < answers->count(); i++) {
            table->verticalHeader()->setLabel(i, QString::number(i + 1));
            table->verticalHeader()->setResizeEnabled(false, i);
            table->setSelectionMode(QTable::Single);
            CJudgeGroup *g = new CJudgeGroup(table);
            table->setCellWidget(i, 0, g);
        }
    } else if (type == Select) {
        QString counts = rubric->only;
        for (uint i = 0; i < answers->count(); i++) {
            table->verticalHeader()->setLabel(i, QString::number(i + 1));
            table->verticalHeader()->setResizeEnabled(false, i);
            table->setSelectionMode(QTable::Single);
            int k = counts.find(',');
            int n;
            if (k >= 0) {
                n = counts.left(k).stripWhiteSpace().toInt();
                counts = counts.right(counts.length() - k - 1);
            } else {
                n = counts.stripWhiteSpace().toInt();
                counts = "";
            }
            if (n == 0)
                n = 4;
            CSelectGroup *g = new CSelectGroup(n, table);
            table->setCellWidget(i, 0, g);
        }
    }
    bar->reparent(this, QPoint(0, 0));
    table->setColumnWidth(0, 285);
    table->setColumnWidth(1, 35);
    table->hideColumn(1);
    done = false;
    showButtons();
    parentWidget()->setCaption(tr("请答题"));
}

CSingleAnswerFrame::CSingleAnswerFrame(CRubric *r, int t, QStringList *a, bool detail, QWidget *parent, const char *name)
    : CAnswerFrame(t, a, detail, parent, name)
{
    rubric = r;
    initFrame();
    QAccel *accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Key_Enter), this, SLOT(slot_ok()));
}

void CSingleAnswerFrame::initFrame()
{
    QVBox *top = new QVBox(this);
    edit = new CTextEdit(top);
    QHBox *b = bar;
    group = new QHBox(b);
    group->setBackgroundPixmap(QPixmap(nk2_qembed_findData("buttonbar.png")));
    QLabel *label = new QLabel(group);
    label->setBackgroundPixmap(QPixmap(nk2_qembed_findData("buttonbar.png")));
    if (type == Judge) {
        label->setText(tr("  请判断： "));
        judge = new CJudgeGroup(group);
        line = NULL;
        select = NULL;
    } else if (type == Select) {
        label->setText(tr("  请选择： "));
        int n = rubric->only.toInt();
        if (n == 0)
            n = 4;
        select = new CSelectGroup(n, group);
        line = NULL;
        judge = NULL;
    } else {
        label->setText(tr("  请填空： "));
        line = new QLineEdit(group);
        connect(line, SIGNAL(returnPressed()), this, SLOT(slot_ok()));
        judge = NULL;
        select = NULL;
    }
    box->reparent(bar, QPoint(0, 0));
    bar->reparent(this, QPoint(0, 0));
    done = false;
    if (line)
        line->setFocus();
    showButtons();
    if (type == Judge) {
        parentWidget()->setCaption(tr("请判断对错"));
    } else if (type == Select) {
        parentWidget()->setCaption(tr("请选择答案"));
    } else {
        parentWidget()->setCaption(tr("请输入答案"));
    }
    edit->setFocus();
}

CJudgeGroup::CJudgeGroup(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    if (parentWidget()->backgroundPixmap()) {
        QPixmap back(size());
        back.fill(parentWidget(), pos());
        setBackgroundPixmap(back);
    }
    QHBoxLayout *layout = new QHBoxLayout(this);
    right = new QRadioButton(tr("对"), this);
    right->setBackgroundPixmap(QPixmap(nk2_qembed_findData("widget_bg.png")));
    right->setPixmap(QPixmap(QV_ICONPATH + "RIGHT.png"));
    layout->addWidget(right);
    right->setChecked(true);
    right->setFixedWidth(60);
    connect(right, SIGNAL(released()), this, SLOT(right_state()));
    connect(right, SIGNAL(clicked()), this, SLOT(right_state()));
    wrong = new QRadioButton(tr("错"), this);
    wrong->setBackgroundPixmap(QPixmap(nk2_qembed_findData("widget_bg.png")));
    wrong->setPixmap(QPixmap(QV_ICONPATH + "WRONG.png"));
    layout->addWidget(wrong);
    wrong->setFixedWidth(60);
    wrong->setChecked(false);
    connect(wrong, SIGNAL(released()), this, SLOT(wrong_state()));
    connect(wrong, SIGNAL(clicked()), this, SLOT(wrong_state()));
}

void CSingleAnswerFrame::slot_ok()
{
    bool ok;
    switch (type) {
    case Judge:
        ok = judge->result() == answers->first();
        break;
    case Select:
        ok = select->result().stripWhiteSpace() == answers->first().upper();
        break;
    default:
        ok = line->text() == answers->first();
        break;
    }
    if (ok) {
        parentWidget()->hide();
        CResultMessage w("SMILE.gif", tr("恭喜，答对了"), this);
        w.show();
        w.exec(false);
        parentWidget()->close();
    } else {
        CFailedWindow w(hasDetail, this);
        connect(&w, SIGNAL(signal_solution()), this, SIGNAL(signal_seeAnswer()));
        connect(&w, SIGNAL(signal_detail()), this, SIGNAL(signal_explain()));
        connect(&w, SIGNAL(signal_showover()), this, SIGNAL(signal_answererror()));
        w.show();
        if (!w.exec(false))
            parentWidget()->close();
    }
}

void CAnswerFrame::showButtons()
{
    if (!done) {
        btOk->show();
        if (answers->count() > 1)
            btReturn->show();
        else
            btReturn->hide();
        btRedo->hide();
        btAnswer->hide();
        btExplain->hide();
    } else {
        btOk->hide();
        btReturn->hide();
        btRedo->show();
        btAnswer->show();
        if (hasDetail)
            btExplain->show();
        else
            btExplain->hide();
    }
}

CFailedWindow::CFailedWindow(bool detail, QWidget *parent)
    : NMQDialog(parent, "libqview_failedwindow", true)
{
    qDebug("class CFailedWindow: CFailedWindow() In");
    clearWFlags(WStyle_ContextHelp | WStyle_Minimize);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    setCaption(tr("答题结果"));
    resize(240, 120);
    QVBoxLayout *layout = new QVBoxLayout(this);
    QVBox *top = new QVBox(this);
    layout->addWidget(top);
    QHBox *message = new QHBox(top);
    CMovieScreen *screen = new CMovieScreen(QV_ICONPATH + "SORRY.gif", message);
    screen->setFixedWidth(100);
    QLabel *label = new QLabel(tr("对不起，答错了"), message);
    label->setAlignment(AlignVCenter | AlignLeft);
    QFont big(label->font());
    big.setPointSize(16);
    label->setFont(big);
    QHBox *buttons = new QHBox(top);

    QPixmap normal(nk2_qembed_findData("REDO_BTN_NOR.png"));
    QPixmap pressed(nk2_qembed_findData("REDO_BTN_CLK.png"));
    QPixmap disabled(nk2_qembed_findData("REDO_BTN_GRY.png"));
    VMQSkinButton *redo = new VMQSkinButton(tr("重做"), buttons, normal, pressed, disabled);
    redo->setFixedSize(46, 25);
    redo->setFocusPolicy(NoFocus);
    connect(redo, SIGNAL(clicked()), this, SLOT(accept()));

    normal = QPixmap(nk2_qembed_findData("SEE_SOLUTION_BTN_NOR.png"));
    pressed = QPixmap(nk2_qembed_findData("SEE_SOLUTION_BTN_CLK.png"));
    disabled = QPixmap(nk2_qembed_findData("SEE_SOLUTION_BTN_GRY.png"));
    VMQSkinButton *solution = new VMQSkinButton(tr("看答案"), buttons, normal, pressed, disabled);
    solution->setFixedSize(62, 25);
    solution->setFocusPolicy(NoFocus);
    connect(solution, SIGNAL(clicked()), this, SLOT(accept()));
    connect(solution, SIGNAL(clicked()), this, SIGNAL(signal_solution()));

    if (detail) {
        normal = QPixmap(nk2_qembed_findData("SEE_PARSE_BTN_NOR.png"));
        pressed = QPixmap(nk2_qembed_findData("SEE_PARSE_BTN_CLK.png"));
        disabled = QPixmap(nk2_qembed_findData("SEE_PARSE_BTN_GRY.png"));
        VMQSkinButton *explain = new VMQSkinButton(tr("看解析"), buttons, normal, pressed, disabled);
        explain->setFocusPolicy(NoFocus);
        explain->setFixedSize(62, 25);
        connect(explain, SIGNAL(clicked()), this, SLOT(accept()));
        connect(explain, SIGNAL(clicked()), this, SIGNAL(signal_detail()));
    }
    qDebug("class CFailedWindow: CFailedWindow() Out");
}

CAnswerWindow::CAnswerWindow(CRubric *r, int n, QWidget *parent, const char *name)
    : VMQDialog(parent, name)
{
    clearWFlags(WStyle_ContextHelp);
    rubric = r;
    number = n;
    clearWFlags(WStyle_Minimize);
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    answers.clear();
    resize(320, 240);
    bool detail = false;
    if ((r->detailType == 1 || r->detailType == 2) && r->detail != QString::null && r->detail != "")
        detail = true;
    parse();
    if ((int)answers.count() > 0) {
        if (answers.count() == 1) {
            CSingleAnswerFrame *frame = new CSingleAnswerFrame(rubric, type, &answers, detail, this);
            connect(frame, SIGNAL(signal_answererror()), this, SLOT(slot_saveError2DB()));
            connect(frame, SIGNAL(signal_seeAnswer()), this, SLOT(slot_answer()));
            connect(frame, SIGNAL(signal_explain()), this, SLOT(slot_explain()));
            QVBoxLayout *layout = new QVBoxLayout(this);
            layout->addWidget(frame);
            showMaximized();
        } else {
            CMultiAnswerFrame *frame = new CMultiAnswerFrame(rubric, type, &answers, detail, this);
            connect(frame, SIGNAL(signal_answererror()), this, SLOT(slot_saveError2DB()));
            connect(frame, SIGNAL(signal_seeAnswer()), this, SLOT(slot_answer()));
            connect(frame, SIGNAL(signal_explain()), this, SLOT(slot_explain()));
            QVBoxLayout *layout = new QVBoxLayout(this);
            layout->addWidget(frame);
            showMaximized();
        }
    }
    QAccel *accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Key_Escape), this, SLOT(close()));
}

CStatePixmap::CStatePixmap(bool ok, QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    QVBox *box = new QVBox(this);
    QLabel *label = new QLabel(box);
    QString file;
    if (ok)
        file = QV_ICONPATH + "RIGHT.png";
    else
        file = QV_ICONPATH + "WRONG.png";
    QPixmap mark(file);
    label->setPixmap(mark);
    label->setAlignment(AlignTop);
}

void CMultiAnswerFrame::slot_redo()
{
    table->setColumnWidth(0, 285);
    table->hideColumn(1);
    if (type == Judge || type == Select) {
        for (int i = 0; i < table->numRows(); i++)
            table->cellWidget(i, 0)->setEnabled(true);
    } else
        table->setReadOnly(false);
    table->horizontalHeader()->setLabel(0, "                      " + tr("答案"));
    CAnswerFrame::slot_redo();
    parentWidget()->setCaption(tr("请答题"));
    accel->connectItem(accel->findKey(Key_Enter), this, SLOT(slot_ok()));
}

void CSingleAnswerFrame::showEvent(QShowEvent *e)
{
    QWidget::showEvent(e);
    QString text = CRubricWindow::converRichText(rubric->text, rubric->file);
    QFont f(edit->font());
    f.setPointSize(gs_nFontSize);
    edit->setFont(f);
    edit->setTextFormat(RichText);
    edit->setText(text);
}

// "1: A; 2: B": the answers one by one
void CAnswerWindow::parse()
{
    if (rubric->answer.find(QRegExp("1 *:.*; *2 *:")) != -1) {
        int i = rubric->answer.find(':');
        QString s = rubric->answer.right(rubric->answer.length() - i - 1);
        int n = 2;
        QString mark = QString("; *%1 *:").arg(n);
        i = s.find(QRegExp(mark));
        while (i != -1) {
            QString a = s.left(i);
            answers.append(a.stripWhiteSpace());
            s = s.right(s.length() - i);
            i = s.find(':');
            s = s.right(s.length() - i - 1);
            n++;
            i = s.find(QRegExp(QString("; *%1 *:").arg(n)));
        }
        answers.append(s.stripWhiteSpace());
    } else
        answers.append(rubric->answer.stripWhiteSpace());
    type = rubric->answerType;
}

void CAnswerWindow::slot_explain()
{
    if (rubric->detailType == 1)
        CRubricWindow::openFileInZip(rubric->file, rubric->detail, tr("解析"), this);
    else {
        CDetailWindow w(rubric, number, this);
        w.showMaximized();
        w.exec();
    }
}

CSelectGroup::CSelectGroup(int n, QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    parentWidget()->backgroundPixmap();
    QPixmap back(size());
    back.fill(parentWidget(), pos());
    setBackgroundPixmap(back);
    count = n;
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setMargin(1);
    boxes.setAutoDelete(true);
    char c = 'A';
    for (int i = 0; i < count; i++, c++) {
        QCheckBox *b = new QCheckBox(QString(" %1 ").arg(c), this);
        b->setBackgroundOrigin(ParentOrigin);
        b->setBackgroundPixmap(back);
        boxes.append(b);
        layout->addWidget(b);
    }
}

QString CSelectGroup::result()
{
    QString s;
    for (int i = 0; i < count; i++) {
        if (boxes.at(i)->isChecked())
            s = s + boxes.at(i)->text();
    }
    s.replace(QRegExp(" "), QString::null);
    qDebug("result is %s", s.latin1());
    return s;
}

CResultMessage::CResultMessage(QString movie, QString text, QWidget *parent, const char *name)
    : NMQDialog(parent, name, true, WStyle_Customize)
{
    resize(192, 56);
    setGeometry((QApplication::desktop()->width() - width()) / 2, (QApplication::desktop()->height() - height()) / 2,
                width(), height());
#ifdef NOAH_HOST_RESIZE
    qvCentre(this);
#endif
    QHBoxLayout *layout = new QHBoxLayout(this);
    CMovieScreen *screen = new CMovieScreen(QV_ICONPATH + movie, this);
    QLabel *label = new QLabel(this);
    QPixmap back(nk2_qembed_findData("POPUP_BG.png"));
    if (!back.isNull()) {
        setBackgroundPixmap(back);
        screen->setBackgroundOrigin(ParentOrigin);
        screen->setBackgroundPixmap(back);
        label->setBackgroundOrigin(ParentOrigin);
        label->setBackgroundPixmap(back);
    }
    layout->addWidget(screen);
    layout->addWidget(label);
    screen->setFixedWidth(75);
    label->setText(text);
    label->setAlignment(AlignVCenter | AlignLeft);
    screen->installEventFilter(this);
    label->installEventFilter(this);
}

CAnswerFrame::CAnswerFrame(int t, QStringList *a, bool detail, QWidget *parent, const char *name)
    : QVBox(parent, name)
{
    type = t;
    hasDetail = detail;
    answers = a;
    done = false;
    bar = new QHBox(this);
    bar->setBackgroundPixmap(QPixmap(nk2_qembed_findData("buttonbar.png")));
    bar->setFixedHeight(26);
    box = new QHBox(bar);
    box->setBackgroundPixmap(QPixmap(nk2_qembed_findData("buttonbar.png")));

    QPixmap normal(nk2_qembed_findData("OK_BTN_NOR.png"));
    QPixmap pressed(nk2_qembed_findData("OK_BTN_CLK.png"));
    QPixmap disabled(nk2_qembed_findData("OK_BTN_GRY.png"));
    btOk = new VMQSkinButton(tr("确定"), box, normal, pressed, disabled);
    btOk->setFixedSize(46, 25);
    btOk->setFocusPolicy(NoFocus);
    connect(btOk, SIGNAL(clicked()), this, SLOT(slot_ok()));

    normal = QPixmap(nk2_qembed_findData("REDO_BTN_NOR.png"));
    pressed = QPixmap(nk2_qembed_findData("REDO_BTN_CLK.png"));
    disabled = QPixmap(nk2_qembed_findData("REDO_BTN_GRY.png"));
    btRedo = new VMQSkinButton(tr("重做"), box, normal, pressed, disabled);
    btRedo->setFixedSize(46, 25);
    btRedo->setFocusPolicy(NoFocus);
    connect(btRedo, SIGNAL(clicked()), this, SLOT(slot_redo()));

    normal = QPixmap(nk2_qembed_findData("SEE_SOLUTION_BTN_NOR.png"));
    pressed = QPixmap(nk2_qembed_findData("SEE_SOLUTION_BTN_CLK.png"));
    disabled = QPixmap(nk2_qembed_findData("SEE_SOLUTION_BTN_GRY.png"));
    btAnswer = new VMQSkinButton(tr("看答案"), box, normal, pressed, disabled);
    btAnswer->setFixedSize(62, 25);
    btAnswer->setFocusPolicy(NoFocus);
    connect(btAnswer, SIGNAL(clicked()), this, SIGNAL(signal_seeAnswer()));

    normal = QPixmap(nk2_qembed_findData("SEE_PARSE_BTN_NOR.png"));
    pressed = QPixmap(nk2_qembed_findData("SEE_PARSE_BTN_CLK.png"));
    disabled = QPixmap(nk2_qembed_findData("SEE_PARSE_BTN_GRY.png"));
    btExplain = new VMQSkinButton(tr("看解析"), box, normal, pressed, disabled);
    btExplain->setFixedSize(62, 25);
    btExplain->setFocusPolicy(NoFocus);
    connect(btExplain, SIGNAL(clicked()), this, SIGNAL(signal_explain()));

    normal = QPixmap(nk2_qembed_findData("RETURN_BTN_NOR.png"));
    pressed = QPixmap(nk2_qembed_findData("RETURN_BTN_CLK.png"));
    disabled = QPixmap(nk2_qembed_findData("RETURN_BTN_GRY.png"));
    btReturn = new VMQSkinButton(tr("返回"), box, normal, pressed, disabled);
    btReturn->setFixedSize(46, 25);
    btReturn->setFocusPolicy(NoFocus);
    connect(btReturn, SIGNAL(clicked()), parentWidget(), SLOT(close()));
}

// Writes a question that was answered wrongly into the list "review"
void *saveErr2DB_thread(void *arg)
{
    CRubric *r = (CRubric *)arg;
    QString zip = r->file;
    QString id = r->id;
    QString text = r->text;
    while (saving)
        usleep(200);
    saving = true;
    CTrunkWindow::save2db(zip, id, text, "review", false);
    saving = false;
    pthread_exit(NULL);
}

void CJudgeGroup::wrong_state()
{
    right->setChecked(!wrong->isChecked());
}

void CAnswerFrame::slot_ok()
{
    done = true;
    showButtons();
}

bool CResultMessage::eventFilter(QObject *o, QEvent *e)
{
    if (e->type() == QEvent::KeyPress || e->type() == QEvent::MouseButtonPress) {
        killTimers();
        accept();
        return true;
    }
    return QObject::eventFilter(o, e);
}

void CAnswerFrame::showButtonBar()
{
    if (btOk->isVisible() || btRedo->isVisible() || btAnswer->isVisible() || (btExplain && btExplain->isVisible())
        || btReturn->isVisible())
        bar->show();
    else
        bar->hide();
}

void CAnswerWindow::slot_saveError2DB()
{
#ifdef NOAH_HOST_PORT           // the texts belong to this thread; it is quick here
    CTrunkWindow::save2db(rubric, "review", false);
#else
    pthread_t t;
    pthread_create(&t, NULL, saveErr2DB_thread, rubric);
#endif
}

void CAnswerWindow::slot_answer()
{
    if (CRubricWindow::verifypwd(this)) {
        CSolutionWindow w(rubric, number, this, "solutionwindow");
        w.showMaximized();
        w.exec();
    }
}

void CResultMessage::showEvent(QShowEvent *e)
{
    startTimer(2000);
    QWidget::showEvent(e);
}

void CResultMessage::timerEvent(QTimerEvent *)
{
    killTimers();
    accept();
}

void CFailedWindow::showEvent(QShowEvent *e)
{
    QWidget::showEvent(e);
    emit signal_showover();
}

void CSingleAnswerFrame::slot_redo()
{
}
