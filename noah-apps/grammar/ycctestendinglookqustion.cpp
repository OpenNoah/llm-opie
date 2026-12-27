// YccTestEndingLookQustion (see ycctestendinglookqustion.h).

#include "ycctestendinglookqustion.h"
#include <iostream>
#include <string.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qtextview.h>
#include "yccpublic.h"
#include "yccfileread.h"
#include "yccbutton.h"
#include "ycclookparse.h"
#include "ycctestafreshanswer.h"

YccTestEndingLookQustion::YccTestEndingLookQustion(QWidget *parent, QString title, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, title, modal, f, hasTaskBar)
{
    SetCustomButtons(1);
    m_return = 0;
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
    setCaption(YCC_GBK("第" + QString::number(yfi.ks.theNum + 1) + "题(共" + QString::number(yfi.ks.num) + "题)"));
    readAndShowOneQuestion();
    changeFontSize();
    showMaximized();
}

YccTestEndingLookQustion::~YccTestEndingLookQustion()
{
}

QImage YccTestEndingLookQustion::GetButtonImage(WindowDecorationInterface::Button b, int state) const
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
    default:
        break;
    }
    return QImage(YCC_PIC(name));
}

void YccTestEndingLookQustion::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        fontSize = setFontSize(fontSize);
        changeFontSize();
        break;
    default:
        break;
    }
}

void YccTestEndingLookQustion::readAndShowOneQuestion()
{
    if (!yccFR.readOneQuestionData(yfi.ks.offset[yfi.ks.theNum]))
        return;
    memset(yfi.ks.title[yfi.ks.theNum], 0, sizeof(yfi.ks.title[yfi.ks.theNum]));
    memcpy(yfi.ks.title[yfi.ks.theNum], (const char *)yfi.question, 18);
}

void YccTestEndingLookQustion::changeFontSize()
{
    QFont font(m_view->font());
    font.setPointSize(fontSize);
    m_view->setFont(font);
    m_view->setText(YCC_GBK(QString::number(yfi.ks.theNum + 1) + (char *)yfi.question));
    YCC_REPAINT_TITLE();
}

void YccTestEndingLookQustion::click_redo()
{
    YccTestAfreshAnswer dlg(this, QString::null, FALSE, 1, FALSE);
    dlg.setName("examRedo");
    dlg.exec(FALSE);
    if (dlg.getReturn() == 1) {
        m_return = 1;
        close();
    }
    changeFontSize();
}

void YccTestEndingLookQustion::click_look()
{
    YccLookParse dlg(this, "试题解析", FALSE, 1, FALSE);
    dlg.setName("testLookParse");
    dlg.exec(FALSE);
    changeFontSize();
}

int YccTestEndingLookQustion::getReturn()
{
    return m_return;
}
