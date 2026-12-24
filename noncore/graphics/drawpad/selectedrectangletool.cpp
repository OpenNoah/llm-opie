#include "selectedrectangletool.h"

#include "drawpad.h"
#include "drawpadcanvas.h"
#include "page.h"

#include <iostream>

#include <qfile.h>
#include <qpainter.h>
#include <qpixmap.h>

SelectedRectangleTool::SelectedRectangleTool(DrawPad* drawPad, DrawPadCanvas* drawPadCanvas)
    : ShapeTool(drawPad, drawPadCanvas)
{
    m_pen = QPen(Qt::black, 1, Qt::DashLine);
    m_pressed = false;
    m_moved = false;
    m_selected = false;
    m_dragging = false;
    m_rect = QRect(0, 0, 0, 0);
    m_pPixmap = 0;

    QString fileName("/tmp/tmpartist.png");
    if (QFile::exists(fileName))
        QFile::remove(fileName);
    m_pDrawPadCanvas->currentPage()->pixmap()->save(fileName, "PNG");
    m_pOldPixmap = new QPixmap(fileName);
    drawOldPixmap(m_pOldPixmap);
    m_width = m_pDrawPadCanvas->currentPage()->pixmap()->width();
    m_height = m_pDrawPadCanvas->currentPage()->pixmap()->height();
}

SelectedRectangleTool::~SelectedRectangleTool()
{
    drawOldPixmap(m_pOldPixmap);
    if (m_pPixmap) {
        delete m_pPixmap;
        m_pPixmap = 0;
    }
    if (m_pOldPixmap) {
        delete m_pOldPixmap;
        m_pOldPixmap = 0;
    }
    QString fileName("/tmp/tmpartist.png");
    if (QFile::exists(fileName))
        QFile::remove(fileName);
}

void SelectedRectangleTool::savePasteToOldPixmap()
{
    if (m_pOldPixmap) {
        delete m_pOldPixmap;
        m_pOldPixmap = 0;
    }
    QString fileName("/tmp/tmpartist.png");
    if (QFile::exists(fileName))
        QFile::remove(fileName);
    m_pDrawPadCanvas->currentPage()->pixmap()->save(fileName, "PNG");
    m_pOldPixmap = new QPixmap(fileName);
    drawOldPixmap(m_pOldPixmap);
}

// Vendor bug: the file is removed and then read, so m_pOldPixmap is an empty picture; the old one is not freed
void SelectedRectangleTool::initNewPage()
{
    m_pen = QPen(Qt::black, 1, Qt::DashLine);
    m_pressed = false;
    m_moved = false;
    m_selected = false;
    m_dragging = false;
    m_rect = QRect(0, 0, 0, 0);
    m_pPixmap = 0;

    QString fileName("/tmp/tmpartist.png");
    if (QFile::exists(fileName))
        QFile::remove(fileName);
    m_pOldPixmap = new QPixmap(fileName);
    drawOldPixmap(m_pOldPixmap);
}

void SelectedRectangleTool::drawFinalShape(QPainter& p)
{
    p.setRasterOp(Qt::XorROP);
    p.setPen(m_pen);
    p.drawRect(QRect(m_polyline[2], m_polyline[0]));
    p.setRasterOp(Qt::CopyROP);
    p.drawRect(QRect(m_polyline[2], m_polyline[0]));
    m_rect = m_polyline.boundingRect();
    m_rect = m_rect.normalize();
}

void SelectedRectangleTool::drawTemporaryShape(QPainter& p)
{
    p.setRasterOp(Qt::NotROP);
    p.setPen(m_pen);
    p.drawRect(QRect(m_polyline[2], m_polyline[1]));
    p.drawRect(QRect(m_polyline[2], m_polyline[0]));
}

void SelectedRectangleTool::mousePressEvent(QMouseEvent* e)
{
    int x = e->x();
    int y = e->y();
    if (x < 0)
        x = 0;
    else if (x > m_width)
        x = m_width;
    if (y < 0)
        y = 0;
    else if (y > m_height)
        y = m_height;

    m_pressed = true;
    if (m_selected) {
        drawOldPixmap(m_pOldPixmap);
        m_polyline[2] = m_polyline[1] = m_polyline[0] = QPoint(x, y);
    } else {
        m_polyline[2] = m_polyline[1] = m_polyline[0] = QPoint(x, y);
        m_selected = true;
    }
}

void SelectedRectangleTool::mouseMoveEvent(QMouseEvent* e)
{
    int x = e->x();
    int y = e->y();
    if (x < 0)
        x = 0;
    else if (x > m_width)
        x = m_width;
    if (y < 0)
        y = 0;
    else if (y > m_height)
        y = m_height;

    if (m_pressed) {
        m_moved = true;
        if (!m_dragging) {
            m_polyline[0] = QPoint(x, y);
            QPainter painter;
            painter.begin(m_pDrawPadCanvas->currentPage()->pixmap());
            drawTemporaryShape(painter);
            painter.end();

            QRect r = m_polyline.boundingRect();
            r = r.normalize();
            r.setLeft(r.left() - m_pDrawPad->pen().width());
            r.setTop(r.top() - m_pDrawPad->pen().width());
            r.setRight(r.right() + m_pDrawPad->pen().width());
            r.setBottom(r.bottom() + m_pDrawPad->pen().width());

            QRect viewportRect(m_pDrawPadCanvas->contentsToViewport(r.topLeft()),
                               m_pDrawPadCanvas->contentsToViewport(r.bottomRight()));

            bitBlt(m_pDrawPadCanvas->viewport(), viewportRect.x(), viewportRect.y(),
                   m_pDrawPadCanvas->currentPage()->pixmap(), r.x(), r.y(), r.width(), r.height());

            m_pDrawPadCanvas->viewport()->update(viewportRect);

            m_polyline[1] = m_polyline[0];
        } else {
            m_polyline[0] = QPoint(x, y);
            drawPixmap(m_pPixmap);
            m_polyline[1] = m_polyline[0];
        }
    }
}

void SelectedRectangleTool::drawPixmap(QPixmap* pixmap)
{
    drawOldPixmap(m_pOldPixmap);
    m_rect.setLeft((m_polyline[0].x() - m_polyline[1].x()) + m_rect.left());
    m_rect.setTop((m_polyline[0].y() - m_polyline[1].y()) + m_rect.top());
    m_rect.setWidth(m_rect.width());
    m_rect.setHeight(m_rect.height());

    QPainter painter;
    painter.begin(m_pDrawPadCanvas->currentPage()->pixmap());
    painter.drawPixmap(m_rect.x(), m_rect.y(), *pixmap);
    painter.end();

    QRect viewportRect(m_pDrawPadCanvas->contentsToViewport(m_rect.topLeft()),
                       m_pDrawPadCanvas->contentsToViewport(m_rect.bottomRight()));

    bitBlt(m_pDrawPadCanvas->viewport(), viewportRect.x(), viewportRect.y(),
           m_pDrawPadCanvas->currentPage()->pixmap(), m_rect.x(), m_rect.y(), m_rect.width(), m_rect.height());

    m_pDrawPadCanvas->viewport()->update(viewportRect);
}

void SelectedRectangleTool::clearSelectedRect()
{
    drawOldPixmap(m_pOldPixmap);
    m_pressed = false;
    m_moved = false;
    m_selected = false;
    m_dragging = false;
    m_rect = QRect(0, 0, 0, 0);
    if (m_pPixmap) {
        delete m_pPixmap;
        m_pPixmap = 0;
    }
}

void SelectedRectangleTool::drawOldPixmap(QPixmap*)
{
    QPainter painter;
    painter.begin(m_pDrawPadCanvas->currentPage()->pixmap());
    painter.drawPixmap(0, 0, *m_pOldPixmap);
    painter.end();

    QRect viewportRect(m_pDrawPadCanvas->contentsToViewport(m_rect.topLeft()),
                       m_pDrawPadCanvas->contentsToViewport(m_rect.bottomRight()));

    bitBlt(m_pDrawPadCanvas->viewport(), viewportRect.x(), viewportRect.y(),
           m_pDrawPadCanvas->currentPage()->pixmap(), m_rect.x(), m_rect.y(), m_rect.width(), m_rect.height());

    m_pDrawPadCanvas->viewport()->update(viewportRect);
}

void SelectedRectangleTool::mouseReleaseEvent(QMouseEvent*)
{
    if (m_moved) {
        if (!m_dragging) {
            QPainter painter;
            painter.begin(m_pDrawPadCanvas->currentPage()->pixmap());
            drawFinalShape(painter);
            painter.end();

            QRect r = m_polyline.boundingRect();
            r = r.normalize();
            r.setLeft(r.left() - m_pDrawPad->pen().width());
            r.setTop(r.top() - m_pDrawPad->pen().width());
            r.setRight(r.right() + m_pDrawPad->pen().width());
            r.setBottom(r.bottom() + m_pDrawPad->pen().width());

            QRect viewportRect(m_pDrawPadCanvas->contentsToViewport(r.topLeft()),
                               m_pDrawPadCanvas->contentsToViewport(r.bottomRight()));

            bitBlt(m_pDrawPadCanvas->viewport(), viewportRect.x(), viewportRect.y(),
                   m_pDrawPadCanvas->currentPage()->pixmap(), r.x(), r.y(), r.width(), r.height());

            m_pDrawPadCanvas->viewport()->update(viewportRect);
        } else {
            m_selected = false;
            m_rect = QRect(0, 0, 0, 0);
        }
        m_dragging = false;
    } else {
        if (!m_dragging) {
            m_selected = false;
            m_rect = QRect(0, 0, 0, 0);
        } else {
            m_selected = true;
        }
        m_dragging = false;
    }
    m_moved = false;
    m_pressed = false;
}
