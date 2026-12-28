// YccErrorViewMain (see yccerrorviewmain.h).

#include <iostream>
#include "yccerrorviewmain.h"
#include <qlabel.h>
#include <qlayout.h>
#include <qtextview.h>
#include "yccpublic.h"
#include "yccbutton.h"
#include "yccerrorviewanswer.h"

using namespace std;

YccErrorViewMain::YccErrorViewMain(int index, QWidget *parent, QString title, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, title, modal, f, hasTaskBar)
{
    m_showParse = FALSE;
    SetCustomButtons(3);
    m_index = 1;
    ODER.the_od = ODER.head;
    while (index != m_index) {
        m_index++;
        ODER.the_od = ODER.the_od->next;
    }
    m_view = new QTextView(this);
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setTextFormat(RichText);
    YCC_LOAD(m_back, "task_bg.png");
    m_bar = new QLabel(this);
    m_bar->setPixmap(m_back);
    YCC_LOAD(m_normal, "REDO_BTN_NOR.png");
    YCC_LOAD(m_pressed, "REDO_BTN_CLK.png");
    m_redo = new yccButton(m_normal, m_pressed, "", m_bar);
    m_redo->setGeometry(m_back.width() / 5, 0, m_normal.width(), m_normal.height());
    connect(m_redo, SIGNAL(pressed ()), this, SLOT(click_redo()));
    YCC_LOAD(m_normal, "SEE_PARSE_BTN_NOR.png");
    YCC_LOAD(m_pressed, "SEE_PARSE_BTN_CLK.png");
    m_look = new yccButton(m_normal, m_pressed, "", m_bar);
    m_look->setGeometry(m_back.width() / 5 * 3, 0, m_normal.width(), m_normal.height());
    connect(m_look, SIGNAL(pressed ()), this, SLOT(click_look()));
    m_layout = new QVBoxLayout(this);
    m_layout->addWidget(m_view);
    m_layout->addWidget(m_bar);
    setCaption(YCC_GBK("第" + QString::number(m_index) + "题(共" + QString::number(ODER.num) + "题)"));
    readAndShowOneQuestion();
    changeFontSize();
    showMaximized();
}

YccErrorViewMain::~YccErrorViewMain()
{
}

QImage YccErrorViewMain::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString name;
    bool down = state & QWSButton::MouseOver && state & QWSButton::Clicked;
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (fontSize != 24)
            name += down ? "ZOOMIN_CLK.png" : "ZOOMIN_NOR.png";
        else
            name += down ? "ZOOMOUT_CLK.png" : "ZOOMOUT_NOR.png";
        break;
    case WindowDecorationInterface::ExtraB:
#ifndef __mips__                // vendor: not checked; 0 after the last question
        if (ODER.the_od && ODER.the_od->next)
#else
        if (ODER.the_od->next)
#endif
            name += down ? "NEXT_CLK.png" : "NEXT_NOR.png";
        else
            name += "NEXT_GRY.png";
        break;
    case WindowDecorationInterface::ExtraC:
#ifndef __mips__                // vendor: not checked; 0 after the last question
        if (ODER.the_od && ODER.the_od->prev)
#else
        if (ODER.the_od->prev)
#endif
            name += down ? "PRIOR_CLK.png" : "PRIOR_NOR.png";
        else
            name += "PRIOR_GRY.png";
        break;
    default:
        break;
    }
    return QImage(YCC_PIC(name));
}

void YccErrorViewMain::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        fontSize = setFontSize(fontSize);
        changeFontSize();
        break;
    case WindowDecorationInterface::ExtraB:
        if (ODER.the_od->next) {
            ODER.the_od = ODER.the_od->next;
            m_index++;
            readAndShowOneQuestion();
            changeFontSize();
            setCaption(YCC_GBK("第" + QString::number(m_index) + "题(共" + QString::number(ODER.num) + "题)"));
        }
        break;
    case WindowDecorationInterface::ExtraC:
        if (ODER.the_od->prev) {
            ODER.the_od = ODER.the_od->prev;
            m_index--;
            readAndShowOneQuestion();
            changeFontSize();
            setCaption(YCC_GBK("第" + QString::number(m_index) + "题(共" + QString::number(ODER.num) + "题)"));
        }
        break;
    default:
        break;
    }
}

/* The right answer takes the question out of the list; the next one or the one before is shown */
void YccErrorViewMain::click_redo()
{
    m_showParse = FALSE;
    YccErrorViewAnswer dlg(ODER.the_od->ans, m_index, ODER.num, (char *)m_question, this, QString::null, FALSE, 1, FALSE);
    dlg.setName("errorViewRedo");
    dlg.exec(FALSE);
    unsigned int ans = dlg.getReturn();
    cout << "ans == " << QString::number(ans) << endl;
    cout << "ODER.the_od->ans==" << QString::number(ODER.the_od->ans) << endl;
    if (ans == ODER.the_od->ans) {
        cout << "kkkkkkkkkkkk---1" << endl;
        if (ODER.the_od->next) {
            ODER.the_od = ODER.the_od->next;
            addOneErrorAnswer(ODER.the_od->prev->id, ODER.the_od->prev->ans, ans, YCC_GBK(ODER.the_od->prev->type), YCC_GBK(ODER.the_od->prev->title));
        } else {
            if (ODER.the_od->prev) {
                ODER.the_od = ODER.the_od->prev;
                addOneErrorAnswer(ODER.the_od->next->id, ODER.the_od->next->ans, ans, YCC_GBK(ODER.the_od->next->type), YCC_GBK(ODER.the_od->next->title));
            } else {
                addOneErrorAnswer(ODER.the_od->id, ODER.the_od->ans, ans, YCC_GBK(ODER.the_od->type), YCC_GBK(ODER.the_od->title));
                ODER.the_od = NULL;
            }
            m_index--;
        }
        if (m_index != 0) {
            setCaption(YCC_GBK("第" + QString::number(m_index) + "题(共" + QString::number(ODER.num) + "题)"));
            readAndShowOneQuestion();
        } else {
            close();
        }
    } else if (ans != 0) {
        addOneErrorAnswer(ODER.the_od->id, ODER.the_od->ans, ans, YCC_GBK(ODER.the_od->type), YCC_GBK(ODER.the_od->title));
    }
    changeFontSize();
}

void YccErrorViewMain::click_look()
{
    m_showParse = !m_showParse;
    changeFontSize();
}

void YccErrorViewMain::readAndShowOneQuestion()
{
    yccFR.readOneQuestionData(ODER.the_od->id, m_question, m_parse);
}

void YccErrorViewMain::changeFontSize()
{
    QFont font(m_view->font());
    font.setPointSize(fontSize);
    m_view->setFont(font);
    if (!m_showParse) {
        m_view->setText(YCC_GBK(QString::number(m_index) + (char *)m_question));
        QPixmap normal(YCC_PIC("SEE_PARSE_BTN_NOR.png"));
        QPixmap pressed(YCC_PIC("SEE_PARSE_BTN_CLK.png"));
        m_look->setAnotherPixmap(normal, pressed);
    } else {
        m_view->setText(YCC_GBK(QString::number(m_index) + (char *)m_question + "</br>" + (char *)m_parse));
        QPixmap normal(YCC_PIC("SEE_TOPIC_BTN_NOR.png"));
        QPixmap pressed(YCC_PIC("SEE_TOPIC_BTN_CLK.png"));
        m_look->setAnotherPixmap(normal, pressed);
    }
    YCC_REPAINT_TITLE();
}
