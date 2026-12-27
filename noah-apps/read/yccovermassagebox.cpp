// YccOverMassageBox (see yccovermassagebox.h).

#include "yccovermassagebox.h"
#include <iostream>
#include <qlabel.h>
#include <qlayout.h>
#include "yccpublic.h"
#include "yccbutton.h"

YccOverMassageBox::YccOverMassageBox(QString text, int buttons, QWidget *parent, QString caption, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, caption, modal, f, hasTaskBar)
{
    m_return = 0;
    QTextCodec *codec = QTextCodec::codecForName("GBK");
    setCaption(codec->toUnicode(caption));
    clearWFlags(WStyle_ContextHelp);
    m_top = new QLabel(this);
    m_bottom = new QLabel(this);
    m_top->setGeometry(0, 0, 200, height() / 4 * 3);
    m_bottom->setGeometry(0, height() / 4 * 3, 200, height() / 4);
    YCC_LOAD(m_iconPix, "doubt.png");
    YCC_LOAD(m_normal, "button1_nor.png");
    YCC_LOAD(m_pressed, "button1_clk.png");
    switch (buttons) {
    case 1:
        m_but1 = new yccButton(m_normal, m_pressed, "是", m_bottom);
        m_but2 = new yccButton(m_normal, m_pressed, "否", m_bottom);
        break;
    case 2:
        m_but1 = new yccButton(m_normal, m_pressed, "提交", m_bottom);
        m_but2 = new yccButton(m_normal, m_pressed, "继续", m_bottom);
    }
    m_but1->setGeometry(50, 0, m_normal.width(), m_normal.height());
    m_but2->setGeometry(130, 0, m_normal.width(), m_normal.height());
    m_icon = new QLabel(m_top);
    m_icon->setGeometry(15, (m_top->height() - m_iconPix.height()) / 2, m_iconPix.width(), m_iconPix.height());
    m_icon->setPixmap(m_iconPix);
    m_label = new QLabel(m_top);
    m_label->setGeometry(m_iconPix.width() + 20, 0, width() - m_iconPix.width() + 20, m_top->height());
    m_label->setText(YCC_GBK(text));
    connect(m_but1, SIGNAL(pressed ()), this, SLOT(clickBut1()));
    connect(m_but2, SIGNAL(pressed ()), this, SLOT(clickBut2()));
    m_layout = new QVBoxLayout(this);
    m_layout->addWidget(m_top);
    m_layout->addWidget(m_bottom);
    showMaximized();
}

YccOverMassageBox::~YccOverMassageBox()
{
}

void YccOverMassageBox::clickBut1()
{
    m_return = 1;
    close();
}

void YccOverMassageBox::clickBut2()
{
    close();
}

int YccOverMassageBox::getReturn()
{
    return m_return;
}
