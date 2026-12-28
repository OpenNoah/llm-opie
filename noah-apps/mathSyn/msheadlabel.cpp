#include "msheadlabel.h"
#include "msglobal.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <qimage.h>
#include <qpen.h>
#include <qbrush.h>
#include <iostream>

void MSLabel::drawContents(QPainter *p)
{
    if (!p)
        return;
    QSize sz = size();
    if (parentWidget()) {
        QPixmap pm(sz);
        pm.fill(parentWidget(), x(), y());
        p->drawPixmap(QPoint(0, 0), pm);
    }
    p->setRasterOp(OrROP);
    p->drawPixmap(0, 0, m_pixmap);
    if (text().isNull()) {
        if (m_pixmap.isNull())
            p->fillRect(0, 0, width(), height(), QBrush(white));
        QLabel::drawContents(p);
    } else {
        if (m_bEnabled)
            p->setPen(QPen(black, 2));
        else
            p->setPen(QPen(gray, 2));
        p->drawText(0, 0, width(), height(), AlignVCenter, text());
    }
}

void MSHeadLabel::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    QPixmap bd = ::getLocalImg("mainHeadbd");
    QPixmap pm(bd.size());
    pm.fill(parentWidget(), x(), y());
    p.setRasterOp(OrROP);
    p.drawPixmap(0, 0, pm);
    p.drawImage(0, 0, getLocalImgage("mainHeadbd"));
    if (m_bImage)
        p.drawImage(25, 25, m_image, m_iX, m_iY, m_iW, m_iH);
    else
        p.drawPixmap(25, 35, m_pixmap);
    int w = ::getLocalImg("mainHeadbd").width();
    int h = ::getLocalImg("mainHeadbd").height();
    if (m_iSex == 0) {
        for (int i = 0; i < m_iLevel; i++)
            p.drawImage(w - 129 + i * 20, h - 30, getLocalImgage("MX"));
    } else {
        for (int i = 0; i < m_iLevel; i++)
            p.drawImage(w - 129 + i * 20, h - 30, getLocalImgage("GX"));
    }
}

void MSLabel::mouseReleaseEvent(QMouseEvent *e)
{
    QLabel::mouseReleaseEvent(e);
    if (m_color.isValid())
        setBackgroundColor(m_color);
    else if (!m_pixmap.isNull())
        setBackgroundPixmap(m_pixmap);
    emit clicked();
}

void MSLabel::setBackgroundColor(QColor color)
{
    m_color = color;
    QPainter p;
    p.begin(this);
    QPixmap pm;
    pm.fill();
    setBackgroundPixmap(pm);
    p.end();
    QLabel::setBackgroundColor(color);
}

void MSLabel::setBackgroundPixmap(QPixmap pixmap)
{
    if (m_iSetCount == 0)
        m_pixmap = pixmap;
    m_iSetCount++;
    QPainter p;
    p.begin(this);
    QSize sz = size();
    if (parentWidget()) {
        QPixmap pm(sz);
        pm.fill(parentWidget(), x(), y());
        p.drawPixmap(QPoint(0, 0), pm);
    }
    p.setRasterOp(OrROP);
    p.drawPixmap(0, 0, pixmap);
    if (text().isNull())
        QLabel::drawContents(&p);
    else
        p.drawText(0, 0, width(), height(), AlignVCenter, text());
    p.end();
}

MSLabel::MSLabel(QWidget *parent, const char *name, WFlags f)
    : QLabel(parent, name, f)
{
    m_iState = 0;
    setAlignment(AlignCenter);
    m_bPress = true;
    m_bEnabled = true;
    m_iSetCount = 0;
}

void MSLabel::setEnabled(bool enable)
{
    QLabel::setEnabled(enable);
    m_bEnabled = enable;
    update();
}

MSHeadLabel::MSHeadLabel(QWidget *parent, const char *name, WFlags f)
    : QLabel(parent, name, f)
{
    setAlignment(AlignCenter);
    m_pixmap = QPixmap();
    m_iLevel = 1;
    m_bImage = false;
    m_iX = 0;
    m_iY = 0;
    m_iW = 0;
    m_iH = 0;
    m_iSex = 0;
}

void MSLabel::mousePressEvent(QMouseEvent *e)
{
    if (m_bPress) {
        QLabel::mousePressEvent(e);
        setBackgroundPixmap(::getLocalImg("press"));
    }
}

void MSHeadLabel::setMap(QPixmap pixmap)
{
    m_pixmap = pixmap;
}

void MSHeadLabel::reLoadMap(QImage image, int x, int y, int w, int h)
{
    m_image = image;
    m_iX = x;
    m_iY = y;
    m_iW = w;
    m_iH = h;
    m_bImage = true;
}

void MSHeadLabel::mousePressEvent(QMouseEvent *e)
{
    QLabel::mousePressEvent(e);
    emit clicked();
}
