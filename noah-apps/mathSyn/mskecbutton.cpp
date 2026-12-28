#include "mskecbutton.h"
#include <qpe/qpeapplication.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qfont.h>
#include <qpen.h>
#include <iostream>

QList<MSKecButton> MSKecButton::m_myAllList;

MSKecButton::MSKecButton(QString text, QWidget *parent, const char *name)
    : QButton(parent, name)
{
    m_strText = text;
    m_iType = 0;
    initUI();
}

MSKecButton::MSKecButton(int type, QString text, QWidget *parent, const char *name)
    : QButton(parent, name)
{
    m_strText = text;
    m_iType = type;
    initUI();
}

void MSKecButton::initUI()
{
    m_iNumber = -1;
    m_bFlag = false;
    m_bFocus = false;
    setFixedSize(272, 38);
    m_pBackground = getLocalImg("kecbtnbakgroud");
    setBackgroundPixmap(*m_pBackground);
    m_pSelected = getLocalImg("kecbtnbak");
    m_pDisabled = 0;
    m_pGloryMedal = getLocalImg("gloryMedal");
    m_pSpecialMedal = getLocalImg("specialMedal");
    m_pArrow = getLocalImg("arrow");
    m_pArrowGray = getLocalImg("arrow_gry");
    m_iStatus = 0;
    setText(m_strText);
    m_iShowFlag = 0;
    m_iReserved = 0;
    m_myAllList.append(this);
}

void MSKecButton::setText(QString text)
{
    int count;
    int max;
    if (m_iType) {
        count = 12;
        max = 176;
    } else {
        count = 11;
        max = 156;
    }
    if ("" == text || text.length() <= (uint)count) {
        m_strText = text;
    } else {
        QString str = "";
        int len = text.length();
        int size = 0;
        int i = 0;
        while (i < len) {
            ushort c = text.at(i).unicode();
            if (c == 0) {
                str += text.at(i);
                break;
            }
            if (c < 0x80) {
                str += text.at(i);
                size += 8;
            } else {
                str += text.at(i);
                size += 16;
            }
            i++;
            if (size >= max && i < len && i + 1 != len) {
                str += "...";
                break;
            }
        }
        m_strText = str;
    }
}

MSKecButton::~MSKecButton()
{
    if (m_pBackground) {
        delete m_pBackground;
        m_pBackground = 0;
    }
    if (m_pSelected) {
        delete m_pSelected;
        m_pSelected = 0;
    }
    if (m_pDisabled) {
        delete m_pDisabled;
        m_pDisabled = 0;
    }
    if (m_pGloryMedal) {
        delete m_pGloryMedal;
        m_pGloryMedal = 0;
    }
    if (m_pSpecialMedal) {
        delete m_pSpecialMedal;
        m_pSpecialMedal = 0;
    }
    if (m_pArrow) {
        delete m_pArrow;
        m_pArrow = 0;
    }
    if (m_pArrowGray) {
        delete m_pArrowGray;
        m_pArrowGray = 0;
    }
    m_myAllList.remove(this);
}

QPixmap *MSKecButton::getLocalImg(QString name)
{
    return new QPixmap((QPEApplication::qpeDir() += "pics/np1000.bak/mathsyn/") + name + ".png");
}

void MSKecButton::drawButton(QPainter *p)
{
    if (!p)
        return;
    if (m_pBackground)
        p->drawPixmap(0, 0, *m_pBackground);
    if (m_iStatus == 1) {
        if (m_pSelected)
            p->drawPixmap(5, 2, *m_pSelected);
    } else if (m_iStatus == 2) {
        if (m_pDisabled)
            p->drawPixmap(5, 2, *m_pDisabled);
    }
    int w;
    if (m_iType)
        w = 200;
    else
        w = 180;
    if ("" != m_strText) {
        if (m_iStatus == 2)
            p->setPen(QPen(gray, 2));
        else
            p->setPen(QPen(black, 2));
        p->setFont(QFont("times", 16, QFont::Bold));
        p->drawText(15, 2, w, 32, AlignVCenter, m_strText);
    }
    if (m_iType == 0) {
        if ("" != m_strText && m_iShowFlag == 1 && m_pGloryMedal)
            p->drawPixmap(205, 8, *m_pGloryMedal);
        else if ("" != m_strText && m_iShowFlag == 2 && m_pSpecialMedal)
            p->drawPixmap(205, 8, *m_pSpecialMedal);
    } else {
        if ("" != m_strText && m_iNumber >= 0)
            p->drawText(212, 2, 16, 32, AlignVCenter, QString::number(m_iNumber));
    }
    if ("" != m_strText) {
        if (m_iStatus == 1 && m_pArrow)
            p->drawPixmap(235, 8, *m_pArrow);
        else if (m_pArrowGray)
            p->drawPixmap(235, 8, *m_pArrowGray);
    }
}

void MSKecButton::mousePressEvent(QMouseEvent *)
{
    if ("" != m_strText && m_iStatus != 2) {
        for (int i = 0; i < (int)m_myAllList.count(); i++) {
            MSKecButton *btn = m_myAllList.at(i);
            if (btn->m_iStatus == 1)
                btn->setButtonSatus(0);
        }
        m_iStatus = 1;
        update();
    }
}

void MSKecButton::mouseReleaseEvent(QMouseEvent *)
{
    if ("" != m_strText && m_iStatus != 2) {
        m_iStatus = 0;
        if (m_bFocus)
            setFocus();
        update();
        emit clicked();
    }
}

void MSKecButton::setDown(bool)
{
    m_iStatus = 1;
    update();
}

void MSKecButton::setShowFlag(int flag)
{
    if (m_iShowFlag != flag) {
        m_iShowFlag = flag;
        update();
    }
}

void MSKecButton::setEnabled(bool enable)
{
    if (!enable)
        setButtonSatus(2);
    else
        setButtonSatus(0);
}

void MSKecButton::setButtonSatus(int status)
{
    m_iStatus = status;
    update();
}

void MSKecButton::focusInEvent(QFocusEvent *)
{
    if ("" != m_strText && m_iStatus != 2) {
        m_iStatus = 1;
        update();
    }
}

void MSKecButton::focusOutEvent(QFocusEvent *)
{
    if ("" != m_strText && m_iStatus != 2) {
        m_iStatus = 0;
        update();
    }
}

bool MSKecButton::isEnabled()
{
    return m_iStatus != 2;
}
