#ifndef VLMCOORDITEM_H
#define VLMCOORDITEM_H

#include <qobject.h>
#include <qpixmap.h>
#include <qpainter.h>
#include <qcolor.h>
#include "vlmcanvasview.h"   /* BACKGROUND_PIXMAP_STYLE */

class QWidget;
class QPen;

/* VLMCoordItem: the canvas background -- colour, optional picture, the
 * thin (8 px) and big (40 px) grids and the axes with their scale labels
 * -- rendered into a pixmap the canvas paints under the objects (vendor
 * unit @0x609fac..0x60c0b0, vlmcoorditem.cpp). A plain QObject (no
 * Q_OBJECT; 416 B):
 *   +36  QWidget* m_widget        the canvas (its size, and repaint)
 *   +40  QPixmap  m_pixmap        the rendered background
 *   +56  QPainter m_painter       paints m_pixmap (264 B)
 *   +320 int m_ox, m_oy           the origin (CENTRX, CENTRY)
 *   +328 int m_w, m_h             the canvas size
 *   +336 int m_penWidth           draw_width clamped to 1..2
 *   +340 int m_drawAxes           draw_line
 *   +344 int m_drawBigGrid        draw_sub_line
 *   +348 int m_drawThinGrid       draw_xi_sub_line
 *   +352 BACKGROUND_PIXMAP_STYLE m_bgStyle  1 at (0,0), 2 centred, else scaled
 *   +356 QPixmap  m_bgPixmap
 *   +372 QColor   m_bgColor       black at first
 *   +380 QColor   m_axisColor     white at first, then draw_line_color
 *   +388 QColor   m_bigGridColor  bg:axis 3:1
 *   +396 QColor   m_thinGridColor bg:big 3:1
 *   +408 double   m_scale         axis units per 40 px (10 at first) */
class VLMCoordItem : public QObject
{
public:
    VLMCoordItem(QWidget* parent);
    ~VLMCoordItem();

    double  coordScale();
    QPixmap backgroundPixmap() const;
    QPixmap pixmap() const;
    QColor  backgroundColor() const;
    void draw();
    void update();
    void setCoordScale(double);
    void setBackgroundPixmap(const QPixmap&, BACKGROUND_PIXMAP_STYLE);
    void setBackgroundColor(const QColor&);

private:
    void calGridColor();
    void drawGrid(const QPen&, long step);
    void drawThinGrid();
    void drawBigGrid();
    void drawAxes();
    void drawPixmap();

    QWidget* m_widget;           /* +36 */
    QPixmap  m_pixmap;           /* +40 */
    QPainter m_painter;          /* +56 */
    int      m_ox;               /* +320 */
    int      m_oy;               /* +324 */
    int      m_w;                /* +328 */
    int      m_h;                /* +332 */
    int      m_penWidth;         /* +336 */
    int      m_drawAxes;         /* +340 */
    int      m_drawBigGrid;      /* +344 */
    int      m_drawThinGrid;     /* +348 */
    BACKGROUND_PIXMAP_STYLE m_bgStyle; /* +352 */
    QPixmap  m_bgPixmap;         /* +356 */
    QColor   m_bgColor;          /* +372 */
    QColor   m_axisColor;        /* +380 */
    QColor   m_bigGridColor;     /* +388 */
    QColor   m_thinGridColor;    /* +396 */
    double   m_scale;            /* +408 */
};

#endif /* VLMCOORDITEM_H */
