#include "msscrollview.h"
#include "msglobal.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <iostream>

MSScrollView::~MSScrollView()
{
    if (m_pPixmap) {
        delete m_pPixmap;
        m_pPixmap = 0;
    }
}

void MSScrollView::contentsMousePressEvent(QMouseEvent *e)
{
    m_press = e->pos();
    m_points[2] = m_points[1] = m_points[0] = e->pos();
}

void MSScrollView::contentsMouseMoveEvent(QMouseEvent *e)
{
    switch (m_iTool) {
    case 1:
    case 2: {
        m_points[2] = m_points[1];
        m_points[1] = m_points[0];
        m_points[0] = e->pos();
        m_bChanged = true;
        QPainter p;
        p.begin(m_pPixmap);
        p.setPen(m_pen);
        p.drawPolyline(m_points);
        p.end();
        QRect r = m_points.boundingRect();
        r = r.normalize();
        r.rLeft() -= m_pen.width();
        r.rTop() -= m_pen.width();
        r.rRight() += m_pen.width();
        r.rBottom() += m_pen.width();
        QRect v(contentsToViewport(r.topLeft()), contentsToViewport(r.bottomRight()));
        bitBlt(viewport(), v.x(), v.y(), m_pPixmap, r.x(), r.y(), r.width(), r.height());
        viewport()->update(v);
        break;
    }
    }
}

MSScrollView::MSScrollView(QWidget *parent, const char *name)
    : QScrollView(parent, name)
{
    m_background = QColor(white);
    m_iTool = 0;
    m_bChanged = false;
    viewport()->setBackgroundColor(white);
    m_points.resize(3);
    m_points.setPoint(0, 0, 0);
    m_points.setPoint(1, 0, 0);
    m_points.setPoint(2, 0, 0);
    m_pPixmap = new QPixmap(MSGlobal::ScreenWidth, MSGlobal::ScreenHeight - 40);
    m_pPixmap->setOptimization(QPixmap::NoOptim);
    m_pPixmap->fill(white);
    m_pen.setStyle(SolidLine);
    m_pen.setWidth(1);
    m_pen.setColor(blue);
}

void MSScrollView::resizeEvent(QResizeEvent *)
{
    resizeContents(width() - 20, height() - 10);
    m_pPixmap->resize(contentsWidth(), contentsHeight());
    clear();
}

void MSScrollView::clear()
{
    m_pPixmap->fill(background());
    bitBlt(viewport(), 0, 0, m_pPixmap, contentsX(), contentsY(), viewport()->width(), viewport()->height());
}

void MSScrollView::setPen(const QPen &pen)
{
    m_pen = pen;
}

bool MSScrollView::increaseContentHeight(int add)
{
    int h = contentsHeight() + add;
    if (h > 1000)
        return false;
    if (h < 0)
        return false;
    int old = m_pPixmap->height();
    resizeContents(contentsWidth(), h);
    m_pPixmap->resize(contentsWidth(), contentsHeight());
    QPainter p;
    p.begin(m_pPixmap);
    p.setPen(NoPen);
    p.setBrush(background());
    p.drawRect(0, old, m_pPixmap->width(), add);
    p.end();
    m_bChanged = true;
    scrollToEnd();
    setDrawArg(m_iTool, m_iWidth);
    return true;
}

void MSScrollView::setDrawArg(int tool, int width)
{
    m_iTool = tool;
    m_iWidth = width;
    if (tool == 1) {
        m_pen.setColor(width > 1 ? red : blue);
        m_pen.setWidth(m_iWidth % 2 + 1);
    } else if (tool == 2) {
        m_pen.setColor(white);
        m_pen.setWidth((m_iWidth + 1) * 4);
    }
    ArgChanged(tool, width);
}

void MSScrollView::updateViewport()
{
    bitBlt(viewport(), 0, 0, m_pPixmap, contentsX(), contentsY(), viewport()->width(), viewport()->height());
}

void MSScrollView::drawContents(QPainter *p, int x, int y, int w, int h)
{
    QRect r1(x, y, w, h);
    QRect r2(0, 0, m_pPixmap->width(), m_pPixmap->height());
    QRect r = r2.intersect(r1);
    p->drawPixmap(r.x(), r.y(), *m_pPixmap, r.x(), r.y(), r.width(), r.height());
}

bool MSScrollView::loadPixmap(QString file)
{
    if (m_pPixmap->load(file)) {
        m_bChanged = false;
        resizeContents(m_pPixmap->width(), m_pPixmap->height());
        return true;
    }
    return false;
}

void MSScrollView::reloadArg()
{
    setDrawArg(m_iTool, m_iWidth);
}

void MSScrollView::scrollToEnd()
{
    scrollBy(contentsWidth(), contentsHeight());
}

int MSScrollView::saveContents(QString file, QString format)
{
    return m_pPixmap->save(file, format);
}

void MSScrollView::bitBltRect(int x, int y, int w, int h)
{
    bitBlt(viewport(), 0, 0, m_pPixmap, x, y, w, h);
}

void MSScrollView::contentsMouseReleaseEvent(QMouseEvent *)
{
}
