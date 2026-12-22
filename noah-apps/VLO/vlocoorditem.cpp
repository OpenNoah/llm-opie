/* vlocoorditem.cpp -- VLOCoordItem, the bench background and axes (vendor
 * TU 0x552C00..0x5548EC). See vlocoorditem.h for the layout. Functions
 * are in the vendor's address order (the static initialiser 0x553570
 * sits between the destructors and drawAxes).
 *
 * Verification: checked against the disassembly only (first pass). */

#include "vlocoorditem.h"
#include <qwidget.h>
#include <qpen.h>
#include <qfont.h>
#include <qfontmetrics.h>
#include <qpointarray.h>
#include <qstring.h>
#include <stdlib.h>

void VLOCoordItem::setOrigin(long x, long y)
{
    m_ox = x;
    m_oy = y;
}

void VLOCoordItem::setLineWidth(long w)
{
    m_lineWidth = w;
}

/* The big grid is the background mixed 3:1 with the axis colour, the thin
 * grid the background mixed 3:1 with the big grid. */
void VLOCoordItem::calGridColor()
{
    int r = (m_bgColor.red() * 3 + m_axisColor.red()) / 4;
    int g = (m_bgColor.green() * 3 + m_axisColor.green()) / 4;
    int b = (m_bgColor.blue() * 3 + m_axisColor.blue()) / 4;
    m_bigGridColor.setRgb(r, g, b);
    m_thinGridColor.setRgb((r + m_bgColor.red() * 3) / 4,
                           (g + m_bgColor.green() * 3) / 4,
                           (b + m_bgColor.blue() * 3) / 4);
}

/* Lines every `step` pixels, outwards from the origin in each direction. */
void VLOCoordItem::drawGrid(const QPen& pen, long step)
{
    m_painter.setPen(pen);
    int i;
    for (i = m_oy; i >= 0; i -= step)
        m_painter.drawLine(0, i, m_w, i);
    for (i = m_oy + step; i <= m_h; i += step)
        m_painter.drawLine(0, i, m_w, i);
    for (i = m_ox; i >= 0; i -= step)
        m_painter.drawLine(i, 0, i, m_h);
    for (i = m_ox + step; i <= m_w; i += step)
        m_painter.drawLine(i, 0, i, m_h);
}

void VLOCoordItem::drawThinGrid()
{
    drawGrid(QPen(m_thinGridColor, m_lineWidth, SolidLine), 10);
}

void VLOCoordItem::drawBigGrid()
{
    drawGrid(QPen(m_bigGridColor, m_lineWidth, SolidLine), 50);
}

/* uncalled */
QColor VLOCoordItem::foregroundColor() const
{
    return m_fgColor;
}

/* uncalled */
QColor VLOCoordItem::backgroundColor() const
{
    return m_bgColor;
}

void VLOCoordItem::setForegroundColor(const QColor& c)
{
    m_fgColor = c;
    m_axisColor = c;
    calGridColor();
}

void VLOCoordItem::setBackgroundColor(const QColor& c)
{
    m_bgColor = c;
    calGridColor();
}

QPixmap VLOCoordItem::pixmap() const
{
    return m_pixmap;
}

VLOCoordItem::~VLOCoordItem()
{
}

/* The TU's statics (.bss 0x5D7BC0..): the NK2 picture directory every
 * NK2 unit gets and three colours, all unused. */
static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";
static QColor s_black(0, 0, 0);
static QColor s_gray80(80, 80, 80);
static QColor s_gray160(160, 160, 160);

/* The axes through the origin with arrowheads (when there is room), a
 * 4 px tick and a label every 50 px (one m_scale step): "0" at the
 * origin, positive up and to the right, negative down and to the left. */
void VLOCoordItem::drawAxes()
{
    m_painter.setPen(QPen(m_axisColor, m_lineWidth, SolidLine));
    m_painter.drawLine(0, m_oy, m_w, m_oy);
    m_painter.drawLine(m_ox, 0, m_ox, m_h);
    m_painter.setBrush(m_axisColor);
    QPointArray a(3);
    if (m_ox < m_w - 8) {
        a[0] = QPoint(m_w, m_oy);
        a[1] = QPoint(m_w - 8, m_oy - 4);
        a[2] = QPoint(m_w - 8, m_oy + 4);
        m_painter.drawPolygon(a, true);
    }
    if (m_oy > 8) {
        a[0] = QPoint(m_ox, 0);
        a[1] = QPoint(m_ox - 4, 8);
        a[2] = QPoint(m_ox + 4, 8);
        m_painter.drawPolygon(a, true);
    }
    QFontMetrics fm(m_painter.font());
    int h = fm.height();
    int w = fm.width(QString("0"));
    m_painter.drawText(m_ox - w, h + m_oy, QString("0"));

    int i, t;
    double v;
    v = m_scale;
    for (i = m_oy - 50, t = m_oy + h / 3 - 50; i >= 0; i -= 50, t -= 50) {
        m_painter.drawLine(m_ox - 4, i, m_ox, i);
        m_painter.drawText(m_ox + 4, t, QString::number(v, 'g', 6));
        v += m_scale;
    }
    v = -m_scale;
    for (i = m_oy + 50, t = m_oy + h / 3 + 50; i <= m_h; i += 50, t += 50) {
        m_painter.drawLine(m_ox - 4, i, m_ox, i);
        m_painter.drawText(m_ox + 4, t, QString::number(v, 'g', 6));
        v -= m_scale;
    }
    v = m_scale;
    for (i = m_ox + 50, t = m_ox - w + 50; i <= m_w; i += 50, t += 50) {
        m_painter.drawLine(i, m_oy, i, m_oy - 4);
        m_painter.drawText(t, h + m_oy, QString::number(v, 'g', 6));
        v += m_scale;
    }
    v = -m_scale;
    for (i = m_ox - 50, t = m_ox - w - 50; i >= 0; i -= 50, t -= 50) {
        m_painter.drawLine(i, m_oy, i, m_oy - 4);
        m_painter.drawText(t, h + m_oy, QString::number(v, 'g', 6));
        v -= m_scale;
    }
}

/* The background colour, the grids and the axes. */
void VLOCoordItem::drawPixmap()
{
    m_pixmap.fill(m_bgColor);
    m_painter.begin(&m_pixmap);
    QFont f(m_painter.font());
    f.setPointSize(12);
    m_painter.setFont(f);
    if (m_drawThinGrid)
        drawThinGrid();
    if (m_drawBigGrid)
        drawBigGrid();
    if (m_drawAxes)
        drawAxes();
    m_painter.end();
}

/* Sizes the pixmap to the canvas, renders it and repaints the canvas. */
void VLOCoordItem::draw()
{
    if (m_lineWidth < 1)
        m_lineWidth = 1;
    else if (m_lineWidth > 3)
        m_lineWidth = 3;
    calGridColor();
    if (m_widget) {
        m_w = m_widget->width();
        m_h = m_widget->height();
    }
    m_pixmap.resize(m_w, m_h);
    drawPixmap();
    if (m_widget)
        m_widget->repaint(0, 0, m_widget->width(), m_widget->height(), true);
}

void VLOCoordItem::update()
{
    draw();
}

VLOCoordItem::VLOCoordItem(QWidget* parent)
    : QObject(0, 0), m_widget(parent),
      m_ox(0), m_oy(0), m_w(0), m_h(0), m_lineWidth(1),
      m_drawAxes(1), m_drawBigGrid(0), m_drawThinGrid(0),
      m_bgColor(Qt::black), m_axisColor(Qt::white), m_scale(50.0)
{
    update();
}
