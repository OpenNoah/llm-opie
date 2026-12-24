#ifndef VLMVARBCURVE_H
#define VLMVARBCURVE_H

/* VLMVarbCurve: the variable-curve plot (变量曲线), vendor unit
 * 0x4eeeb0..0x4f21f0 plus its moc unit (0x629e10). A QWidget that draws a
 * 20-px grid, axes with unit labels and the "X(1:s)"/"Y(1:s)" scale
 * captions into an off-screen pixmap; while the experiment runs
 * (start_key) it adds one segment per curve per step instead. The curves
 * come from fun_graph[0]: up to five (x variable, y variable) pairs, each
 * with a colour. VLE's VLEVarbCurve without the recording slots, with
 * double scales and with QWidget as the base.
 *
 * Object layout (512 B; QWidget ends at +156): see the members. */

#include <qwidget.h>
#include <qpixmap.h>
#include <qpainter.h>
#include <qcolor.h>
#include "nk2pub.h"

/* The vendor's moc signatures spell these out (setBgIsNull(BOOL),
 * setOriginX(INT32)), and both mangle as long. qglobal.h already has
 * `typedef int INT32`, so the vendor's long INT32 must have been a
 * macro; it is one here too, defined after the Qt includes. */
typedef long BOOL;
#define INT32 long

class VLMVarbCurve : public QWidget
{
    Q_OBJECT
public:
    VLMVarbCurve(QWidget* parent = 0, const char* name = 0);
    ~VLMVarbCurve();

    static void preparInit();

    /* The plot pixmap by value (VLMCurveWnd::procSaveClicked copies it
     * before saving). */
    QPixmap pixmap() const { return m_pixmap; }

public slots:
    void   setBackgroundColor(QColor c);
    QColor backgroundColor() const;
    void   setBgIsNull(BOOL b);
    BOOL   bgIsNull() const;
    void   setLineColor(QColor c);
    QColor lineColor() const;
    void   setXScale(double s);
    double xScale();
    void   setYScale(double s);
    double yScale();
    void   setOriginX(INT32 x);
    INT32  originX();
    void   setOriginY(INT32 y);
    INT32  originY();
    void   loadSetting();
    void   updateWindow();

private slots:
    void widgetResized();

protected:
    void mouseReleaseEvent(QMouseEvent*);
    void paintEvent(QPaintEvent*);
    void mousePressEvent(QMouseEvent*);
    void mouseMoveEvent(QMouseEvent*);

private:
    void calGridColor();
    void drawGrid();
    void initUI();
    void drawAxes();
    void drawCurve();
    void composeImage();

    QPixmap  m_pixmap;       /* +156 off-screen */
    QPainter m_painter;      /* +176 */
    int      m_originX;      /* +440 */
    int      m_originY;      /* +444 */
    int      m_width;        /* +448 */
    int      m_height;       /* +452 */
    QColor   m_bgColor;      /* +456 white */
    QColor   m_lineColor;    /* +464 black */
    QColor   m_gridColor;    /* +472 3:1 mix of the two */
    double   m_xScale;       /* +480 */
    double   m_yScale;       /* +488 */
    BOOL     m_bgIsNull;     /* +496 */
    int      m_lastX;        /* +500 the last mouse point */
    int      m_lastY;        /* +504 */
    int      m_dragMode;     /* +508 0 none, 1 pressed, 2 on the origin */
};

#endif /* VLMVARBCURVE_H */
