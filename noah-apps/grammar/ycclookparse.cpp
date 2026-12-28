// YccLookParse (see ycclookparse.h).

#include "ycclookparse.h"
#include <iostream>
#include <qlayout.h>
#include <qtextview.h>
#include "yccpublic.h"
#include "yccfileread.h"

extern int topicNum;                // so many exercises were asked for

YccLookParse::YccLookParse(QWidget *parent, QString title, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, title, modal, f, hasTaskBar)
{
    m_return = 0;
    if (defaultType == YCC_MNKS)
        SetCustomButtons(1);
    else
        SetCustomButtons(2);
    setCaption(YCC_GBK(title));
    m_view = new QTextView(this);
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setTextFormat(RichText);
    m_layout = new QVBoxLayout(this);
    m_layout->addWidget(m_view);
    changeFontSize();
    showMaximized();
}

YccLookParse::~YccLookParse()
{
}

QImage YccLookParse::GetButtonImage(WindowDecorationInterface::Button b, int state) const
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
        if (yfi.xt.theNum < yfi.xt.total - 1)
            name += down ? "NEXT_CLK.png" : "NEXT_NOR.png";
        else
            name += "NEXT_GRY.png";
        break;
    default:
        break;
    }
    return QImage(YCC_PIC(name));
}

void YccLookParse::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        fontSize = setFontSize(fontSize);
        changeFontSize();
        break;
    case WindowDecorationInterface::ExtraB:
#ifndef __mips__
        if (yfi.xt.theNum + 1 >= yfi.xt.total)  // vendor: counts on
            break;
#endif
        yfi.xt.theNum++;
        if (yfi.xt.theNum < (unsigned int)topicNum) {
            m_return = 1;
            close();
        }
        break;
    default:
        break;
    }
}

void YccLookParse::changeFontSize()
{
    QString question, parse, number;
    QFont font(m_view->font());
    font.setPointSize(fontSize);
    m_view->setFont(font);
    question = (char *)yfi.question;
    parse = (char *)yfi.parse;
    if (defaultType == YCC_MNKS)
        number = QString::number(yfi.ks.theNum + 1);
    else
        number = QString::number(yfi.xt.theNum + 1);
    m_view->setText(YCC_GBK(number + question + "</br>" + parse));
    YCC_REPAINT_TITLE();
}

int YccLookParse::gerReturn()
{
    return m_return;
}
