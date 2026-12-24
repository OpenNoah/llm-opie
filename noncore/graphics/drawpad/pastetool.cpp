#include "pastetool.h"

#include "drawpad.h"
#include "drawpadcanvas.h"
#include "page.h"

#include <qfile.h>
#include <qpainter.h>
#include <qpixmap.h>

PasteTool::PasteTool(const QPixmap& pixmap, DrawPad* drawPad, DrawPadCanvas* drawPadCanvas)
    : ShapeTool(drawPad, drawPadCanvas)
{
    m_pPixmap = new QPixmap(pixmap);
    m_pFramePixmap = new QPixmap(pixmap);
    QString fileName("/tmp/tmpartist.png");
    if (QFile::exists(fileName))
        QFile::remove(fileName);
    m_pDrawPadCanvas->currentPage()->pixmap()->save(fileName, "PNG");
    m_pOldPixmap = new QPixmap(fileName);
    drawStamp();
    m_rect = QRect(0, 0, m_pPixmap->width(), m_pPixmap->height());
    m_draw = true;
    m_active = true;
    m_moved = false;
    m_pressed = false;
}

PasteTool::~PasteTool()
{
    qDebug("-----~PasteTool()---");
    if (!m_moved && m_draw)
        drawPixmap(m_pPixmap);
    delete m_pPixmap;
    delete m_pFramePixmap;
    delete m_pOldPixmap;
    QString fileName("/tmp/tmpartist.png");
    if (QFile::exists(fileName))
        QFile::remove(fileName);
}

void PasteTool::setPasteToolPixmap(QPixmap& pixmap)
{
    if (!m_moved && m_draw)
        drawPixmap(m_pPixmap);
    delete m_pPixmap;
    delete m_pFramePixmap;
    delete m_pOldPixmap;
    m_pPixmap = new QPixmap(pixmap);
    m_pFramePixmap = new QPixmap(pixmap);
    QString fileName("/tmp/tmpartist.png");
    if (QFile::exists(fileName))
        QFile::remove(fileName);
    m_pDrawPadCanvas->currentPage()->pixmap()->save(fileName, "PNG");
    m_pOldPixmap = new QPixmap(fileName);
    drawStamp();
    m_rect = QRect(0, 0, m_pPixmap->width(), m_pPixmap->height());
    m_active = true;
    m_moved = false;
    m_pressed = false;
}

void PasteTool::mouseMoveEvent(QMouseEvent* e)
{
    if (m_pressed && m_active) {
        m_moved = true;
        m_polyline[0] = e->pos();
        if (m_draw)
            drawPixmap(m_pFramePixmap);
        m_polyline[1] = m_polyline[0];
    }
}

void PasteTool::mouseReleaseEvent(QMouseEvent*)
{
    m_pressed = false;
    if (!m_moved && m_draw)
        drawPixmap(m_pPixmap);
    m_moved = false;
}

void PasteTool::drawPixmap(const QPixmap* pixmap)
{
    m_pDrawPadCanvas->undo();
    m_pDrawPadCanvas->backupPage();
    QPainter painter;
    painter.begin(m_pDrawPadCanvas->currentPage()->pixmap());
    painter.drawPixmap(0, 0, *m_pOldPixmap);
    painter.end();

    m_rect.setLeft((m_polyline[0].x() - m_polyline[1].x()) + m_rect.left());
    m_rect.setTop((m_polyline[0].y() - m_polyline[1].y()) + m_rect.top());
    m_rect.setWidth(m_pPixmap->width());
    m_rect.setHeight(m_pPixmap->height());
    painter.begin(m_pDrawPadCanvas->currentPage()->pixmap());
    painter.drawPixmap(m_rect.x(), m_rect.y(), *pixmap);
    painter.end();

    QRect viewportRect(m_pDrawPadCanvas->contentsToViewport(m_rect.topLeft()),
                       m_pDrawPadCanvas->contentsToViewport(m_rect.bottomRight()));

    bitBlt(m_pDrawPadCanvas->viewport(), viewportRect.x(), viewportRect.y(),
           m_pDrawPadCanvas->currentPage()->pixmap(), m_rect.x(), m_rect.y(), m_rect.width(), m_rect.height());

    m_pDrawPadCanvas->viewport()->update(viewportRect);
}

void PasteTool::mousePressEvent(QMouseEvent* e)
{
    if (!m_active)
        return;

    m_pressed = true;
    if (m_rect.contains(e->pos()))
        m_polyline[0] = m_polyline[1] = m_polyline[2] = e->pos();
    else
        m_active = false;
}

void PasteTool::initBakPixmap()
{
    m_pOldPixmap->fill(Qt::white);
    m_draw = false;
    qDebug("--------fffffffff");
}

void PasteTool::drawStamp()
{
    m_pDrawPadCanvas->backupPage();

    QPainter painter;
    painter.begin(m_pFramePixmap);
    painter.setPen(Qt::black);
    painter.setPen(Qt::DotLine);
    painter.drawRect(0, 0, m_pFramePixmap->width(), m_pFramePixmap->height());
    painter.end();
    painter.begin(m_pDrawPadCanvas->currentPage()->pixmap());
    painter.drawPixmap(0, 0, *m_pFramePixmap);
    painter.end();
    m_pDrawPadCanvas->viewport()->update();
}

void PasteTool::drawFinalShape(QPainter&)
{
}

void PasteTool::drawTemporaryShape(QPainter&)
{
}
