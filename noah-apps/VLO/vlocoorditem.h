#ifndef VLOCOORDITEM_H
#define VLOCOORDITEM_H

/* VLOCoordItem: the bench background -- colour, the thin (10 px) and big
 * (50 px) grids and the axes with their scale labels -- rendered into a
 * pixmap the canvas copies under the utensils (vendor TU
 * 0x552C00..0x5548EC, static initialiser 0x553570). The same design as
 * VLM's VLMCoordItem, without the model globals: the canvas sets the
 * origin, line width and colours. A plain QObject (no Q_OBJECT; 416 B):
 *   +36  QWidget* m_widget        the canvas (its size, and repaint)
 *   +40  QPixmap  m_pixmap        the rendered background
 *   +56  QPainter m_painter       paints m_pixmap
 *   +320 long m_ox, m_oy          the origin
 *   +328 long m_w, m_h            the canvas size
 *   +336 long m_lineWidth         clamped to 1..3 by draw()
 *   +340 long m_drawAxes          1
 *   +344 long m_drawBigGrid       0
 *   +348 long m_drawThinGrid      0
 *   +352 QPixmap  m_bgPixmap      never set
 *   +368 QColor   m_bgColor       black at first
 *   +376 QColor   m_fgColor       set with m_axisColor; never read
 *   +384 QColor   m_axisColor     white at first
 *   +392 QColor   m_bigGridColor  bg:axis 3:1
 *   +400 QColor   m_thinGridColor bg:big 3:1
 *   +408 double   m_scale         axis units per 50 px (50) */

#include <qobject.h>
#include <qpixmap.h>
#include <qpainter.h>
#include <qcolor.h>

class QWidget;
class QPen;

class VLOCoordItem : public QObject
{
public:
    void setOrigin(long x, long y);
    void setLineWidth(long w);
    void calGridColor();
    void drawGrid(const QPen& pen, long step);
    void drawThinGrid();
    void drawBigGrid();
    QColor foregroundColor() const;     /* uncalled */
    QColor backgroundColor() const;     /* uncalled */
    void setForegroundColor(const QColor& c);
    void setBackgroundColor(const QColor& c);
    QPixmap pixmap() const;
    ~VLOCoordItem();
    void drawAxes();
    void drawPixmap();
    void draw();
    void update();
    VLOCoordItem(QWidget* parent);

private:
    QWidget* m_widget;           /* +36 */
    QPixmap  m_pixmap;           /* +40 */
    QPainter m_painter;          /* +56 */
    long     m_ox;               /* +320 */
    long     m_oy;               /* +324 */
    long     m_w;                /* +328 */
    long     m_h;                /* +332 */
    long     m_lineWidth;        /* +336 */
    long     m_drawAxes;         /* +340 */
    long     m_drawBigGrid;      /* +344 */
    long     m_drawThinGrid;     /* +348 */
    QPixmap  m_bgPixmap;         /* +352 */
    QColor   m_bgColor;          /* +368 */
    QColor   m_fgColor;          /* +376 */
    QColor   m_axisColor;        /* +384 */
    QColor   m_bigGridColor;     /* +392 */
    QColor   m_thinGridColor;    /* +400 */
    double   m_scale;            /* +408 */
};

#endif /* VLOCOORDITEM_H */
