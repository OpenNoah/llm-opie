#include "nk2pushbutton.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <qimage.h>
#include <qfont.h>
#include <qpen.h>
#include <iostream>

int m_iMargin = 0;

NK2PushButton::NK2PushButton(QPixmap &normal, QPixmap &click, QPixmap &gray, QWidget *parent,
                             const char *name)
    : QLabel(parent, name), m_pixmapNormal(normal), m_pixmapClick(click), m_pixmapGray(gray)
{
    setLineWidth(0);
    setMidLineWidth(0);
    setIndent(0);
    setMargin(0);
    setAlignment(AlignBottom | AlignLeft);
    m_bDown = false;
    m_strText = "";
    setPixmap(m_pixmapNormal);
    m_iTimerId = 0;
    m_iRepeat = 0;
}

void NK2PushButton::drawContents(QPainter *p)
{
    if (!p)
        return;
    QSize sz = size();
    const QPixmap *pix = pixmap();
    if (parentWidget()) {
        QPixmap pm(sz);
        pm.fill(parentWidget(), x(), y());
        p->drawPixmap(QPoint(0, 0), pm);
    }
    if (pix && !pix->isNull()) {
        QImage img;
        img = *pix;
        img = img.smoothScale(sz.width() - m_iMargin * 2, sz.height() - m_iMargin * 2);
        p->setRasterOp(OrROP);
        p->drawImage(m_iMargin, m_iMargin, img);
    }
    if ("" != m_strText) {
        int w = sz.width();
        int h = sz.height();
        int len = getStrSize(m_strText, w);
        int x = (w - len * 8 - 8) / 2;
        x = QMAX(x, 2);
        int y = (h - 20) / 2;
        p->setPen(QPen(black, 2));
        p->setFont(QFont("times", 16, QFont::Bold));
        p->drawText(x, y, w - x * 2, h - y * 2, AlignVCenter, m_strText);
    }
}

NK2PushButton::~NK2PushButton()
{
}

int NK2PushButton::getStrSize(QString &str, int max)
{
    QString text = "";
    int len = str.length();
    int size = 0;
    int i = 0;
    while (i < len) {
        ushort c = str.at(i).unicode();
        if (c == 0) {
            text += str.at(i);
            break;
        }
        if (c < 0x80) {
            text += str.at(i);
            size++;
        } else {
            text += str.at(i);
            size += 2;
        }
        i++;
        if (size >= max && i < len && i + 1 != len) {
            text += "...";
            size += 3;
            break;
        }
    }
    str = text;
    return size;
}

void NK2PushButton::mousePressEvent(QMouseEvent *)
{
    if (!m_bDown)
        setPixmap(m_pixmapClick);
    update();
    if (m_iRepeat) {
        if (m_iTimerId)
            killTimer(m_iTimerId);
        m_iTimerId = startTimer(m_iRepeat);
    }
}

void NK2PushButton::mouseReleaseEvent(QMouseEvent *)
{
    if (m_iTimerId)
        killTimer(m_iTimerId);
    if (!m_bDown) {
        setPixmap(m_pixmapNormal);
        m_bDown = false;
    } else {
        setPixmap(m_pixmapGray);
        m_bDown = true;
    }
    update();
    emit clicked();
}

void NK2PushButton::setDown(bool down)
{
    if (down) {
        setPixmap(m_pixmapGray);
        m_bDown = true;
    } else {
        setPixmap(m_pixmapNormal);
        m_bDown = false;
    }
    update();
}

void NK2PushButton::timerEvent(QTimerEvent *)
{
    if (m_iRepeat && !m_bDown)
        emit clicked();
}
