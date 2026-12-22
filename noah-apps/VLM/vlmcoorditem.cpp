/* vlmcoorditem.cpp -- VLMCoordItem, the canvas background and axes
 * (vendor unit @0x609fac..0x60c0b0; static initialiser @0x60ac48, between
 * the constructors and drawAxes). See vlmcoorditem.h for the layout. */

#include "vlmcoorditem.h"
#include "vlmpainter.h"      /* setGndColor */
#include <qwidget.h>
#include <qpen.h>
#include <qimage.h>
#include <qfont.h>
#include <qfontmetrics.h>
#include <qstring.h>
#include <stdlib.h>          /* getenv */

extern int  CENTRX;               /* vlmkernel.cpp */
extern int  CENTRY;
extern double ENLARGE;
extern double PHY_S;
extern char draw_line;
extern char draw_sub_line;
extern char draw_xi_sub_line;
extern int  draw_line_color;
extern int  draw_width;
extern char EARTH_G;

/* The unit's statics (0x6deac0..): the NK2 picture directory every NK2
 * unit gets (unused here) and five colours; only white, black and the
 * light grey are used. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/"; /* 0x6deac0 */
static QColor s_white(255, 255, 255);     /* 0x6deac4 */
static QColor s_gray80(80, 80, 80);       /* 0x6deacc */
static QColor s_gray160(160, 160, 160);   /* 0x6dead4 */
static QColor s_gray200(200, 200, 200);   /* 0x6deadc */
static QColor s_black(0, 0, 0);           /* 0x6deae4 */

double VLMCoordItem::coordScale()
{
    return m_scale;
}

/* The big grid is the background mixed 3:1 with the axis colour, the thin
 * grid the background mixed 3:1 with the big grid. */
void VLMCoordItem::calGridColor()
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
void VLMCoordItem::drawGrid(const QPen& pen, long step)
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

void VLMCoordItem::drawThinGrid()
{
    drawGrid(QPen(m_thinGridColor, m_penWidth, SolidLine), 8);
}

void VLMCoordItem::drawBigGrid()
{
    drawGrid(QPen(m_bigGridColor, m_penWidth, SolidLine), 40);
}

QPixmap VLMCoordItem::backgroundPixmap() const
{
    return m_bgPixmap;
}

QPixmap VLMCoordItem::pixmap() const
{
    return m_pixmap;
}

QColor VLMCoordItem::backgroundColor() const
{
    return m_bgColor;
}

VLMCoordItem::~VLMCoordItem()
{
}

VLMCoordItem::VLMCoordItem(QWidget* parent)
    : QObject(0, 0), m_widget(parent),
      m_ox(0), m_oy(0), m_w(0), m_h(0), m_penWidth(1),
      m_drawAxes(1), m_drawBigGrid(1), m_drawThinGrid(0),
      m_bgColor(s_black), m_axisColor(s_white), m_scale(10.0)
{
    setGndColor(m_bgColor.rgb() | 0xff000000);
}

/* The axes through the origin, "0" at the origin and a label every 40 px
 * (one m_scale step): positive up and to the right, negative down and to
 * the left. */
void VLMCoordItem::drawAxes()
{
    m_painter.setPen(QPen(m_axisColor, m_penWidth, SolidLine));
    m_painter.drawLine(0, m_oy, m_w, m_oy);
    m_painter.drawLine(m_ox, 0, m_ox, m_h);
    QFontMetrics fm(m_painter.font());
    int h = fm.height();
    int w = fm.width(QString("0"));
    m_painter.drawText(m_ox - w, h + m_oy, QString("0"));

    int i;
    double v;
    for (i = m_oy - 40, v = m_scale; i >= 0; i -= 40, v += m_scale)
        m_painter.drawText(m_ox, i + h / 3, QString::number(v, 'g', 6));
    for (i = m_oy + 40, v = -m_scale; i <= m_h; i += 40, v -= m_scale)
        m_painter.drawText(m_ox, i + h / 3, QString::number(v, 'g', 6));
    for (i = m_ox + 40, v = m_scale; i <= m_w; i += 40, v += m_scale)
        m_painter.drawText(i - w, h + m_oy, QString::number(v, 'g', 6));
    for (i = m_ox - 40, v = -m_scale; i >= 0; i -= 40, v -= m_scale)
        m_painter.drawText(i - w, h + m_oy, QString::number(v, 'g', 6));
}

/* The background: colour, picture (style 1 at the top left, 2 centred,
 * else scaled to the canvas), the grids, the axes, and with 地球重力
 * (EARTH_G) on, a "G" arrow at the top left. */
void VLMCoordItem::drawPixmap()
{
    m_ox = CENTRX;
    m_oy = CENTRY;
    m_pixmap.fill(m_bgColor);
    m_painter.begin(&m_pixmap);
    QFont f(m_painter.font());
    f.setPointSize(12);
    m_painter.setFont(f);
    if (!m_bgPixmap.isNull()) {
        if (m_bgStyle == 1) {
            m_painter.drawPixmap(0, 0, m_bgPixmap);
        } else if (m_bgStyle == 2) {
            m_painter.drawPixmap((m_w - m_bgPixmap.width()) / 2,
                                 (m_h - m_bgPixmap.height()) / 2, m_bgPixmap);
        } else {
            QImage img;
            QPixmap pm;
            img = m_bgPixmap;
            pm = img.smoothScale(m_w, m_h);
            m_painter.drawPixmap(0, 0, pm);
        }
    }
    if (m_drawThinGrid)
        drawThinGrid();
    if (m_drawBigGrid)
        drawBigGrid();
    if (m_drawAxes)
        drawAxes();
    if (EARTH_G == 1) {
        m_painter.setPen(s_gray200);
        m_painter.drawLine(49, 5, 49, 40);
        m_painter.drawLine(47, 35, 49, 40);
        m_painter.drawLine(51, 35, 49, 40);
        QColor c(250, 250, 100);
        m_painter.setPen(c);
        m_painter.drawText(40, 25, QString("G"));
    }
    m_painter.end();
}

/* Picks up the drawing options from the model globals, sizes the pixmap
 * to the canvas, renders it and repaints the canvas. */
void VLMCoordItem::draw()
{
    m_drawAxes = draw_line;
    m_drawBigGrid = draw_sub_line;
    m_ox = CENTRX;
    m_oy = CENTRY;
    m_drawThinGrid = draw_xi_sub_line;
    m_axisColor = QColor(draw_line_color, 0xffffffff);
    m_penWidth = draw_width;
    if (m_penWidth <= 0)
        m_penWidth = 1;
    else if (m_penWidth >= 3)
        m_penWidth = 2;
    calGridColor();
    if (m_widget) {
        QSize sz = m_widget->size();
        m_w = sz.width();
        m_h = sz.height();
    }
    m_pixmap.resize(m_w, m_h);
    drawPixmap();
    if (m_widget)
        m_widget->repaint(0, 0, m_widget->width(), m_widget->height(), true);
}

void VLMCoordItem::update()
{
    draw();
}

/* ENLARGE = pixels per unit (40 px per m_scale); PHY_S, the simulation
 * step, follows it. */
void VLMCoordItem::setCoordScale(double s)
{
    if (s > 0) {
        double e = s / 40.0;
        ENLARGE = e;
        m_scale = s;
        if (e <= 1000.0)
            PHY_S = e / 200.0;
        else if (e > 1000.0)
            PHY_S = e / 100000.0;
        update();
    }
}

void VLMCoordItem::setBackgroundPixmap(const QPixmap& pm, BACKGROUND_PIXMAP_STYLE style)
{
    m_bgPixmap = pm;
    m_bgStyle = style;
    update();
}

void VLMCoordItem::setBackgroundColor(const QColor& c)
{
    m_bgColor = c;
    setGndColor(m_bgColor.rgb() | 0xff000000);
    calGridColor();
    update();
}
