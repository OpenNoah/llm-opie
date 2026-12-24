#include "stamptool.h"

#include "drawpad.h"
#include "drawpadcanvas.h"
#include "page.h"
#include "qembed.h"

#include <qfile.h>
#include <qpainter.h>
#include <qpixmap.h>

StampTool::StampTool(const QString& name, DrawPad* drawPad, DrawPadCanvas* drawPadCanvas)
    : ShapeTool(drawPad, drawPadCanvas), m_name(name)
{
    m_pPixmap = new QPixmap();
    m_pFramePixmap = new QPixmap();
    m_pOldPixmap = 0;
    m_active = m_pPixmap->convertFromImage(qembed_findImage(m_name.latin1()));
    m_pFramePixmap->convertFromImage(qembed_findImage(m_name.latin1()));
    m_pDrawPadCanvas->backupPage();
    drawStamp();
    m_rect = QRect(0, 0, m_pPixmap->width(), m_pPixmap->height());
    m_moved = false;
    m_pressed = false;
    drawPad->setEditFlag();
}

StampTool::~StampTool()
{
    drawPixmap(m_pPixmap);
    if (m_pPixmap) {
        delete m_pPixmap;
        m_pPixmap = 0;
        QString fileName("/tmp/tmpartist.bmp");
        if (QFile::exists(fileName))
            QFile::remove(fileName);
    }
    delete m_pFramePixmap;
    delete m_pOldPixmap;
    QString fileName("/tmp/tmpartist.bmp");
    if (QFile::exists(fileName))
        QFile::remove(fileName);
}

void StampTool::saveStampToPixmap()
{
    delete m_pOldPixmap;
    QString fileName("/tmp/tmpartist.bmp");
    if (QFile::exists(fileName))
        QFile::remove(fileName);
    m_pDrawPadCanvas->currentPage()->pixmap()->save(fileName, "PNG");
    m_pOldPixmap = new QPixmap(fileName);
}

void StampTool::drawStamp()
{
    QString fileName("/tmp/tmpartist.bmp");
    if (QFile::exists(fileName))
        QFile::remove(fileName);
    m_pDrawPadCanvas->currentPage()->pixmap()->save(fileName, "PNG");
    m_pOldPixmap = new QPixmap(fileName);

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

void StampTool::mouseMoveEvent(QMouseEvent* e)
{
    if (m_pressed && m_active) {
        m_moved = true;
        m_polyline[0] = e->pos();
        drawPixmap(m_pFramePixmap);
        m_polyline[1] = m_polyline[0];
    }
}

void StampTool::mousePressEvent(QMouseEvent* e)
{
    if (!m_active)
        return;

    m_pressed = true;
    if (m_rect.contains(e->pos()))
        m_polyline[0] = m_polyline[1] = m_polyline[2] = e->pos();
    else
        m_active = false;
}

void StampTool::clearSelectedRect()
{
    drawPixmap(m_pPixmap);
}

void StampTool::mouseReleaseEvent(QMouseEvent*)
{
    m_pressed = false;
    if (!m_moved)
        drawPixmap(m_pPixmap);
    m_moved = false;
}

void StampTool::drawFinalStamp()
{
    drawPixmap(m_pPixmap);
}

void StampTool::drawPixmap(QPixmap* pixmap)
{
    m_pDrawPadCanvas->setCurrentPixmap(m_pOldPixmap);
    m_rect.setLeft((m_polyline[0].x() - m_polyline[1].x()) + m_rect.left());
    m_rect.setTop((m_polyline[0].y() - m_polyline[1].y()) + m_rect.top());
    m_rect.setWidth(m_pPixmap->width());
    m_rect.setHeight(m_pPixmap->height());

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

void StampTool::addTimerNumber()
{
    m_timerNumber++;
}

void StampTool::drawFinalShape(QPainter&)
{
}

void StampTool::drawTemporaryShape(QPainter&)
{
}
