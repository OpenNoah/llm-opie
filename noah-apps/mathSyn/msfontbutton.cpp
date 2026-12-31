#include "msfontbutton.h"
#include <qpe/qpeapplication.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qfont.h>
#include <qfontmetrics.h>
#include <qpen.h>
#include <iostream>

MSFontButton::MSFontButton(QString text, QString image, QWidget *parent, const char *name)
    : QButton(parent, name)
{
    m_pImage = getLocalImg(image);
    setFont(QFont("times", 16, QFont::Bold));
    m_iStatus = 0;
    m_strText = text;
    adjustText();
}

MSFontButton::~MSFontButton()
{
    if (m_pImage) {
        delete m_pImage;
        m_pImage = 0;
    }
}

QPixmap *MSFontButton::getLocalImg(QString name)
{
    return new QPixmap((QPEApplication::qpeDir() += "pics/np1000.bak/mathsyn/") + name + ".png");
}

void MSFontButton::resizeEvent(QResizeEvent *)
{
    adjustText();
}

void MSFontButton::setText(QString text)
{
    m_strText = text;
    adjustText();
    update();
}

void MSFontButton::adjustText()
{
    QString dots = "...";
    QFontMetrics fm(fontMetrics());
    int dotWidth = fm.width(dots);
    m_strShow = "";
    uint i = 0;
    while (true) {
        if (i < m_strText.length()) {
            i++;
            if (fm.width(m_strText.left(i)) > width() - dotWidth - 25) {
                m_strShow = m_strText.left(i) + dots;
                break;
            }
        } else {
            m_strShow = m_strText;
            break;
        }
    }
}

void MSFontButton::drawButton(QPainter *p)
{
    if (!p)
        return;
    QSize sz = size();
    if (parentWidget()) {
        QPixmap pm(sz);
        pm.fill(parentWidget(), x(), y());
        p->drawPixmap(QPoint(0, 0), pm);
    }
    if (m_pImage)
        p->drawPixmap(0, 0, *m_pImage);
    int iw = m_pImage->width();
    int ih = m_pImage->height();
    int x = (iw - fontMetrics().width(m_strShow)) / 2;
    x = QMAX(x, 2);
    int y = (ih - font().pixelSize() - 2) / 2;
    p->setFont(font());
    if (m_iStatus == 1) {
        p->setPen(QPen(blue, 2));
        p->drawText(x, y, iw - x * 2, ih - y * 2, AlignVCenter, m_strShow);
    } else if (m_iStatus == 2) {
        p->setPen(QPen(gray, 2));
        p->drawText(x, y, iw - x * 2, ih - y * 2, AlignVCenter, m_strShow);
    } else {
        p->setPen(QPen(black, 2));
        p->drawText(x, y, iw - x * 2, ih - y * 2, AlignVCenter, m_strShow);
    }
}

void MSFontButton::mouseReleaseEvent(QMouseEvent *e)
{
    if (m_iStatus != 2) {
        m_iStatus = 0;
        update();
        if (rect().contains(e->pos()))
            emit clicked();
    }
}

void MSFontButton::setEnabled(bool enable)
{
    if (!enable)
        setButtonSatus(2);
    else
        setButtonSatus(0);
}

void MSFontButton::setButtonSatus(int status)
{
    if (m_iStatus == status)
        return;
    switch (status) {
    case 0:
    case 1:
    case 2:
        m_iStatus = status;
        break;
    default:
        m_iStatus = 0;
        break;
    }
    update();
}

void MSFontButton::mousePressEvent(QMouseEvent *)
{
    if (m_iStatus != 2) {
        m_iStatus = 1;
        update();
    }
}
