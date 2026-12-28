#include "mstextbox.h"
#include "nk2pushbutton.h"
#include "msglobal.h"
#include <qlabel.h>
#include <qfont.h>
#include <qpixmap.h>
#include <iostream>

MSTextBox::MSTextBox(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    if (!name)
        setName("MSTextBox");
    setFont(QFont("times", 16));
    m_iCurrent = -1;
    setBackgroundPixmap(getLocalImg("chapterbackgd"));
    QPixmap left = getLocalImg("leftsel");
    QPixmap leftClk = getLocalImg("leftsel_clk");
    QPixmap leftGry = getLocalImg("leftsel_gry");
    m_pLeftBtn = new NK2PushButton(left, leftClk, leftGry, this, "btnLeft");
    m_pText = new QLabel(this, "lblText");
    m_pText->setFrameShape(QFrame::PopupPanel);
    m_pText->setAlignment(AlignCenter);
    m_pText->setBackgroundPixmap(getLocalImg("labelbackgroud"));
    QPixmap right = getLocalImg("rightsel");
    QPixmap rightClk = getLocalImg("rightsel_clk");
    QPixmap rightGry = getLocalImg("rightsel_gry");
    m_pRightBtn = new NK2PushButton(right, rightClk, rightGry, this, "btnright");
    setFixedSize(320, 45);
    connect(m_pLeftBtn, SIGNAL(clicked()), this, SLOT(onLeft()));
    connect(m_pRightBtn, SIGNAL(clicked()), this, SLOT(onRight()));
}

MSTextBox::~MSTextBox()
{
    m_items.setAutoDelete(true);
    m_items.clear();
}

void MSTextBox::languageChange()
{
}

void MSTextBox::AddItem(QString text)
{
    QString str = text;
    int len = text.length();
    if (str.length() > 12)
        str = str.replace(10, len - 10, tr("..."));
    QString *item = new QString(str);
    m_items.append(item);
    if (m_items.count() == 1) {
        m_iCurrent = 0;
        emit click();
    }
    setCurrentItem(m_iCurrent);
}

void MSTextBox::setCurrentItem(int index)
{
    if (index >= 0 && (uint)index < m_items.count()) {
        m_iCurrent = index;
        m_pText->setText(*m_items.at(index));
    }
    if (m_items.count() == 1 || (int)m_items.count() == index + 1) {
        m_pRightBtn->setDown(true);
        update();
    } else
        m_pRightBtn->setDown(false);
    if (index <= 0)
        m_pLeftBtn->setDown(true);
    else
        m_pLeftBtn->setDown(false);
}

void MSTextBox::onLeft()
{
    if (m_iCurrent > 0) {
        setCurrentItem(m_iCurrent - 1);
        emit click();
    }
}

void MSTextBox::onRight()
{
    if ((uint)m_iCurrent < m_items.count() - 1) {
        setCurrentItem(m_iCurrent + 1);
        emit click();
    }
}

void MSTextBox::resizeEvent(QResizeEvent *)
{
    m_pLeftBtn->move(10, 10);
    m_pLeftBtn->setFixedSize(25, 25);
    m_pText->move(45, 10);
    m_pText->setFixedSize(width() - 90, 25);
    m_pRightBtn->move(width() - 30, 10);
    m_pRightBtn->setFixedSize(25, 25);
}
