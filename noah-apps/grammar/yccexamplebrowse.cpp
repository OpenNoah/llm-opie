// YccExampleBrowse (see yccexamplebrowse.h).

#include "yccexamplebrowse.h"
#include <iostream>
#include <string.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qtextview.h>
#include "yccpublic.h"
#include "yccfileread.h"
#include "yccbutton.h"

YccExampleBrowse::YccExampleBrowse(QWidget *parent, QString title, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, title, modal, f, hasTaskBar)
{
    QFont font("times", 12);
    yfi.lt.theNum = 0;
    m_hasNext = TRUE;
    m_hasLast = FALSE;
    SetCustomButtons(3);
    setCaption(YCC_GBK(title + "   共" + QString::number(yfi.lt.num) + "题"));
    m_view = new QTextView(this);
    m_view->setFocusPolicy(NoFocus);
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setTextFormat(RichText);
    YCC_LOAD(m_back, "task_bg.png");
    m_bar = new QLabel(this);
    m_bar->setBackgroundPixmap(m_back);
    YCC_LOAD(m_lookPix, "SEE_PARSE_BTN_NOR.png");
    YCC_LOAD(m_lookClkPix, "SEE_PARSE_BTN_CLK.png");
    m_look = new yccButton(m_lookPix, m_lookClkPix, "", m_bar);
    m_look->setGeometry((m_back.width() - m_lookPix.width()) / 2, 0, m_lookPix.width(), m_lookPix.height());
    connect(m_look, SIGNAL(pressed ()), this, SLOT(click_look()));
    m_layout = new QVBoxLayout(this);
    m_layout->addWidget(m_view);
    m_layout->addWidget(m_bar);
    readAndShowOneQuestion();
    showMaximized();
}

YccExampleBrowse::~YccExampleBrowse()
{
}

QImage YccExampleBrowse::GetButtonImage(WindowDecorationInterface::Button b, int state) const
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
        if (m_hasNext)
            name += down ? "NEXT_CLK.png" : "NEXT_NOR.png";
        else
            name += "NEXT_GRY.png";
        break;
    case WindowDecorationInterface::ExtraC:
        if (m_hasLast)
            name += down ? "PRIOR_CLK.png" : "PRIOR_NOR.png";
        else
            name += "PRIOR_GRY.png";
        break;
    default:
        break;
    }
    return QImage(YCC_PIC(name));
}

void YccExampleBrowse::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        fontSize = setFontSize(fontSize);
        changeFontSize();
        break;
    case WindowDecorationInterface::ExtraB:
        if (yfi.lt.theNum < yfi.lt.num - 1) {
            yfi.lt.theNum++;
            readAndShowOneQuestion();
        }
        break;
    case WindowDecorationInterface::ExtraC:
        if (yfi.lt.theNum != 0) {
            yfi.lt.theNum--;
            readAndShowOneQuestion();
        }
        break;
    default:
        break;
    }
}

int YccExampleBrowse::GetButtonWidth(WindowDecorationInterface::Button b)
{
    return NMTitleButtonsInterface::GetButtonWidth(b);
}

int YccExampleBrowse::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 2;
}

void YccExampleBrowse::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Left:
        if (yfi.lt.theNum != 0) {
            yfi.lt.theNum--;
            readAndShowOneQuestion();
        }
        break;
    case Key_Right:
        if (yfi.lt.theNum < yfi.lt.num - 1) {
            yfi.lt.theNum++;
            readAndShowOneQuestion();
        }
        break;
    default:
        QDialog::keyPressEvent(e);
        break;
    }
}

void YccExampleBrowse::readAndShowOneQuestion()
{
    m_parse = FALSE;
    if (!yccFR.readOneQuestionData(yfi.lt.offset[yfi.lt.theNum] + mIndex.question[0]))
        return;
    memset(yfi.lt.title[yfi.lt.theNum], 0, sizeof(yfi.lt.title[yfi.lt.theNum]));
    memcpy(yfi.lt.title[yfi.lt.theNum], (const char *)yfi.question, 18);
    changeFontSize();
    changeTitle();
    m_look->show();
}

void YccExampleBrowse::click_look()
{
    m_parse = TRUE;
    changeFontSize();
    m_look->hide();
}

void YccExampleBrowse::changeTitle()
{
    if (yfi.lt.theNum == 0)
        m_hasLast = FALSE;
    else
        m_hasLast = TRUE;
    if (yfi.lt.theNum == yfi.lt.num - 1)
        m_hasNext = FALSE;
    else
        m_hasNext = TRUE;
    YCC_REPAINT_TITLE();
}

void YccExampleBrowse::changeFontSize()
{
    QString number, question, parse;
    QFont font(m_view->font());
    font.setPointSize(fontSize);
    m_view->setFont(font);
    number = QString::number(yfi.lt.theNum + 1);
    question = (char *)yfi.question;
    if (!m_parse) {
        m_view->setText(YCC_GBK(number + question));
    } else {
        parse = (char *)yfi.parse;
        m_view->setText(YCC_GBK(number + question + "</br>" + parse));
    }
    YCC_REPAINT_TITLE();
}
