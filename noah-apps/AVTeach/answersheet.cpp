#include <qhbox.h>
#include <qlayout.h>
#include <qpushbutton.h>
#include <qvbox.h>
#include "answerpanel.h"
#include "answersheet.h"
#include "avtglobal.h"
#include "imagemsgwindow.h"
#include "myqtextview.h"
#include "nk2messagebox.h"
#include "nk2pub.h"
#include "nk2skinbutton.h"

enum { StateEmpty = 0, StateQuestion = 1, StateMulti = 2, StateResult = 3, StateTestPoint = 4 };

#define TYPE_NO_ANSWER 39

AnswerSheet::AnswerSheet(tagDir *dir, QWidget *parent, const char *name)
    : QWidget(parent, name), m_first(true)
{
    if (dir)
        m_list = AVT_GetRubricListByAddr(dir->addr);
    else
        m_list = 0;
    if (m_list && m_list->count > 0) {
        m_answers = new tagAnswer[m_list->count];       // Vendor bug: never deleted
        for (int i = 0; i < m_list->count; i++) {
            m_answers[i].answer = QString::null;
            m_answers[i].seen = false;
        }
    } else {
        m_answers = 0;
    }
    m_no = 0;
    m_unused = 0;

    QVBoxLayout *layout = new QVBoxLayout(this);
    QVBox *box = new QVBox(this);
    layout->addWidget(box);
    m_view = new MyQTextView(box);
    m_view->setTextFormat(Qt::RichText);
    m_view->setFrameStyle(QFrame::NoFrame);
    m_view->setFrameShape(QFrame::NoFrame);
    QFont f("noah", 16);
    m_view->setFont(f);

    m_bottomBar = new QWidget(box);
    m_bottomBar->setBackgroundPixmap(avtLoadPixmap("bottombar_bg"));
    QHBoxLayout *hbox = new QHBoxLayout(m_bottomBar);
    m_bottomBar->setFixedHeight(30);
    m_priorBtn = new NK2SkinButton(m_bottomBar, avtLoadPixmap("arrowleft"), avtLoadPixmap("arrowleft_clk"),
                                   avtLoadPixmap("arrowleft_gry"), tr("<<"));
    m_priorBtn->setFixedSize(25, 26);
    connect(m_priorBtn, SIGNAL(clicked()), this, SLOT(procPriorClicked()));
    hbox->addWidget(m_priorBtn);
    m_panelBox = new QHBox(m_bottomBar);
    m_panelBox->setBackgroundOrigin(QWidget::ParentOrigin);
    m_panelBox->setBackgroundPixmap(*m_panelBox->parentWidget()->backgroundPixmap());
    hbox->addWidget(m_panelBox);
    hbox->addStretch();
    QHBox *buttons = new QHBox(m_bottomBar);
    buttons->setFixedWidth(130);
    buttons->setBackgroundOrigin(QWidget::ParentOrigin);
    buttons->setBackgroundPixmap(*buttons->parentWidget()->backgroundPixmap());
    hbox->addWidget(buttons);
    m_panel = 0;
    m_answerBtn = new QPushButton(tr("确定"), buttons);
    m_answerBtn->setFixedSize(48, 26);
    connect(m_answerBtn, SIGNAL(clicked()), this, SLOT(procAnswerClicked()));
    m_questionBtn = new QPushButton(tr("题目"), buttons);
    m_questionBtn->setFixedSize(48, 26);
    connect(m_questionBtn, SIGNAL(clicked()), this, SLOT(procQuestionClicked()));
    m_resultBtn = new QPushButton(tr("解答"), buttons);
    m_resultBtn->setFixedSize(48, 26);
    connect(m_resultBtn, SIGNAL(clicked()), this, SLOT(procResultClicked()));
    m_testPointBtn = new QPushButton(tr("考点分析"), buttons);
    m_testPointBtn->setFixedSize(68, 26);
    connect(m_testPointBtn, SIGNAL(clicked()), this, SLOT(procTestPointClicked()));
    if (m_bottomBar->backgroundPixmap()) {
        m_answerBtn->setBackgroundPixmap(*m_bottomBar->backgroundPixmap());
        m_answerBtn->setBackgroundOrigin(QWidget::ParentOrigin);
        m_questionBtn->setBackgroundPixmap(*m_bottomBar->backgroundPixmap());
        m_questionBtn->setBackgroundOrigin(QWidget::ParentOrigin);
        m_resultBtn->setBackgroundPixmap(*m_bottomBar->backgroundPixmap());
        m_resultBtn->setBackgroundOrigin(QWidget::ParentOrigin);
        m_testPointBtn->setBackgroundPixmap(*m_bottomBar->backgroundPixmap());
        m_testPointBtn->setBackgroundOrigin(QWidget::ParentOrigin);
    }
    hbox->addStretch();
    m_nextBtn = new NK2SkinButton(m_bottomBar, avtLoadPixmap("arrowright"), avtLoadPixmap("arrowright_clk"),
                                  avtLoadPixmap("arrowright_gry"), tr(">>"));
    m_nextBtn->setFixedSize(25, 26);
    connect(m_nextBtn, SIGNAL(clicked()), this, SLOT(procNextClicked()));
    hbox->addWidget(m_nextBtn);
    setState(StateEmpty);
}

AnswerSheet::~AnswerSheet()
{
    if (m_list) {
        AVT_FreeRubricList(&m_list);
        m_list = 0;
    }
#ifndef __mips__
    delete[] m_answers;
#endif
}

void AnswerSheet::showEvent(QShowEvent *e)
{
    QWidget::showEvent(e);
    if (m_first) {
        if (m_list)
            loadRubric(0);
        else
            NK2MessageBox::warning(this, "", tr("无相关试题"), QString::null, QString::null, QString::null);
        m_first = false;
    }
}

void AnswerSheet::loadRubric(int no)
{
    if (!m_list)
        return;
    if (no < 0)
        m_no = 0;
    else if (no >= m_list->count)
        m_no = m_list->count - 1;
    else
        m_no = no;
    tagRubric *rubric = AVT_GetRubricByAddr(m_list->addr[m_no]);
    if (!rubric) {
        NK2MessageBox::warning(this, "", tr("加载试题失败"), QString::null, QString::null, QString::null);
        return;
    }
    m_question.type = rubric->type;
    m_question.unused = TextToHtml(rubric->unused);
    m_question.question = TextToHtml(rubric->question);
    m_question.answer = TextToHtml(rubric->option);
    m_question.explain = TextToHtml(rubric->answer);
    m_question.testPoint = TextToHtml(rubric->explain);
    AVT_FreeRubric(&rubric);
    if (m_panel) {
        m_panel->reparent(0, QPoint(0, 0));
        delete m_panel;
    }
    m_panel = new AnswerPanel(m_question.type, m_answers[m_no].answer, m_panelBox);
    connect(m_panel, SIGNAL(multiselected(QString)), this, SLOT(procMultiAnswerChanged(QString)));
    connect(m_panel, SIGNAL(answer(QString)), this, SLOT(procAnswerCommit(QString)));
    if (m_panel->parentWidget()->backgroundPixmap()) {
        m_panel->setBackgroundOrigin(QWidget::ParentOrigin);
        m_panel->setBackgroundPixmap(*m_panel->parentWidget()->backgroundPixmap());
    }
    m_panel->show();
    if (m_answers[m_no].seen || (m_answers[m_no].answer != QString::null && m_answers[m_no].answer != ""))
        m_panel->setEnabled(false);
    procQuestionClicked();
}

void AnswerSheet::procPriorClicked()
{
    loadRubric(--m_no);
}

void AnswerSheet::procNextClicked()
{
    loadRubric(++m_no);
}

void AnswerSheet::setState(int state)
{
    switch (state) {
    case StateMulti:
        m_questionBtn->hide();
        m_resultBtn->hide();
        m_testPointBtn->hide();
        m_answerBtn->show();
        break;
    case StateQuestion:
        m_answerBtn->hide();
        if (m_question.type == TYPE_NO_ANSWER)
            m_panelBox->hide();
        else
            m_panelBox->show();
        m_questionBtn->hide();
        m_resultBtn->show();
        if (m_question.testPoint != QString::null && m_question.testPoint != "")
            m_testPointBtn->show();
        else
            m_testPointBtn->hide();
        break;
    case StateResult:
        m_answerBtn->hide();
        if (m_question.type == TYPE_NO_ANSWER)
            m_panelBox->hide();
        else
            m_panelBox->show();
        m_questionBtn->show();
        m_resultBtn->hide();
        if (m_question.testPoint != QString::null && m_question.testPoint != "")
            m_testPointBtn->show();
        else
            m_testPointBtn->hide();
        m_answers[m_no].seen = true;
        if (m_panel)
            m_panel->setEnabled(false);
        break;
    case StateTestPoint:
        m_answerBtn->hide();
        if (m_question.type == TYPE_NO_ANSWER)
            m_panelBox->hide();
        else
            m_panelBox->show();
        m_questionBtn->show();
        m_resultBtn->show();
        m_testPointBtn->hide();
        m_answers[m_no].seen = true;
        if (m_panel)
            m_panel->setEnabled(false);
        break;
    default:
        m_view->setText("");
        m_answerBtn->hide();
        m_panelBox->hide();
        m_questionBtn->hide();
        m_resultBtn->hide();
        m_testPointBtn->hide();
        if (m_panel)
            m_panel->hide();
        m_priorBtn->setEnabled(false);
        m_nextBtn->setEnabled(false);
        return;
    }
    m_priorBtn->setEnabled(m_no > 0);
    m_nextBtn->setEnabled(m_list && m_no < m_list->count - 1);
}

void AnswerSheet::procMultiAnswerChanged(QString answer)
{
    if (answer != QString::null && answer != "")
        setState(StateMulti);
    else
        setState(StateQuestion);
}

void AnswerSheet::procAnswerClicked()
{
    procAnswerCommit(m_panel->m_answer);
}

void AnswerSheet::procAnswerCommit(QString answer)
{
    if (m_panel)
        m_panel->setEnabled(false);
    m_answers[m_no].answer = answer;
    if (answer == m_question.answer) {
        ImageMsgWindow w("answer_right", 2000);
        w.show();
        w.exec();
    } else {
        ImageMsgWindow w("answer_wrong", 2000);
        w.show();
        w.exec();
    }
    procResultClicked();
}

void AnswerSheet::procQuestionClicked()
{
    setState(StateQuestion);
    m_view->setText(m_question.question);
}

void AnswerSheet::procResultClicked()
{
    if (m_question.type != TYPE_NO_ANSWER && !m_answers[m_no].seen
        && !(m_answers[m_no].answer != QString::null && m_answers[m_no].answer != "")) {
        if (NK2MessageBox::information(this, "", tr("查看解答后，本题将不能再答题，是否继续？"), tr("是"), tr("否"), QString::null) != 0)
            return;
    }
    setState(StateResult);
    if (m_question.answer.isEmpty() && m_question.explain.isEmpty())
            m_view->setText(tr("抱歉！没有【答案】和【解析】！"));
    else if (m_question.answer.isEmpty())
            m_view->setText(tr("【解析】 %1").arg(m_question.explain));
    else if (m_question.explain.isEmpty())
            m_view->setText(tr("【答案】 %1").arg(m_question.answer));
    else
#ifdef NOAH_HOST_PORT
            m_view->setText(tr("【答案】 ") + m_question.answer + "<br/> " + tr("【解析】") + m_question.explain);
#else
            // %1 twice: arg() fills in the first. Vendor bug: an answer that has a "%1" or "%0" takes the explanation
            m_view->setText(tr("【答案】 %1<br/> 【解析】%1").arg(m_question.answer).arg(m_question.explain));
#endif
}

void AnswerSheet::procTestPointClicked()
{
    if (m_question.type != TYPE_NO_ANSWER && !m_answers[m_no].seen
        && !(m_answers[m_no].answer != QString::null && m_answers[m_no].answer != "")) {
        if (NK2MessageBox::information(this, "", tr("查看后，本题将不能再答题，是否继续？"), tr("是"), tr("否"), QString::null) != 0)
            return;
    }
    setState(StateTestPoint);
    m_view->setText(m_question.testPoint);
}
