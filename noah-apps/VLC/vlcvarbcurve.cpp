/* vlcvarbcurve.cpp: VLCVarbCurve, the variable-curve plot. See vlcvarbcurve.h. */

#include "vlcvarbcurve.h"
#include "vlcdata.h"
#include "vlcdefs.h"
#include "vlallbl.h"
#include <qtimer.h>
#include <qfontmetrics.h>
#include <qpen.h>
#include <stdlib.h>        /* getenv */
#include <math.h>          /* fabs */

/* The unit's static initialiser: the NK2 picture directory every unit
 * gets, unused here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void VLCVarbCurve::setBgIsNull(BOOL b)
{
    m_bgIsNull = b;
}

BOOL VLCVarbCurve::bgIsNull() const
{
    return m_bgIsNull;
}

double VLCVarbCurve::xScale()
{
    return m_xScale;
}

double VLCVarbCurve::yScale()
{
    return m_yScale;
}

INT32 VLCVarbCurve::originX()
{
    return m_originX;
}

INT32 VLCVarbCurve::originY()
{
    return m_originY;
}

void VLCVarbCurve::mouseReleaseEvent(QMouseEvent* e)
{
    QWidget::mouseReleaseEvent(e);
    if (e)
        m_dragMode = 0;
}

void VLCVarbCurve::calGridColor()
{
    m_gridColor.setRgb((m_bgColor.red() * 3 + m_lineColor.red()) / 4,
                       (m_bgColor.green() * 3 + m_lineColor.green()) / 4,
                       (m_bgColor.blue() * 3 + m_lineColor.blue()) / 4);
}

void VLCVarbCurve::drawGrid()
{
    m_painter.setPen(m_gridColor);
    int i;
    for (i = m_originY - 20; i >= 0; i -= 20)
        m_painter.drawLine(0, i, m_width, i);
    for (i = m_originY + 20; i <= m_height; i += 20)
        m_painter.drawLine(0, i, m_width, i);
    for (i = m_originX - 20; i >= 0; i -= 20)
        m_painter.drawLine(i, 0, i, m_height);
    for (i = m_originX + 20; i <= m_width; i += 20)
        m_painter.drawLine(i, 0, i, m_height);
}

QColor VLCVarbCurve::lineColor() const
{
    return m_lineColor;
}

QColor VLCVarbCurve::backgroundColor() const
{
    return m_bgColor;
}

void VLCVarbCurve::paintEvent(QPaintEvent* e)
{
    if (e)
        bitBlt(this, 0, 0, &m_pixmap);
}

VLCVarbCurve::~VLCVarbCurve()
{
}

void VLCVarbCurve::mousePressEvent(QMouseEvent* e)
{
    QWidget::mousePressEvent(e);
    if (!e)
        return;
    int x = e->x();
    int y = e->y();
    m_dragMode = 1;
    m_lastX = x;
    m_lastY = y;
    /* 4 pixels here; VLE and VLM have 6. */
    if (fabs(x - m_originX) <= 4.0 && fabs(y - m_originY) <= 4.0)
        m_dragMode = 2;
}

void VLCVarbCurve::initUI()
{
    setCaption(tr("\xb1\xe4\xc1\xbf\xc7\xfa\xcf\xdf"));   /* 变量曲线 */
    setBackgroundMode(NoBackground);
    calGridColor();
    setFocusPolicy(NoFocus);
    QTimer::singleShot(50, this, SLOT(widgetResized()));
}

/* The five curves' start values: for each of fun_graph[0]'s
 * five x/y variable names other than 数值0, the variable's value now (0
 * when unknown or 数值0); a curve with both names 数值0 is left alone. */
void VLCVarbCurve::preparInit()
{
    for (int k = 0; k < 5; k++) {
        if (fun_graph[0].x_name[k] == tr("\xca\xfd\xd6\xb5""0") && fun_graph[0].y_name[k] == tr("\xca\xfd\xd6\xb5""0"))   /* 数值0 / 数值0 */
            continue;
        if (fun_graph[0].x_name[k] == tr("\xca\xfd\xd6\xb5""0")) {   /* 数值0 */
            fun_graph[0].prev_x[k] = 0;
        } else {
            int i = myallbl.nametoindex(fun_graph[0].x_name[k]);
            if (i == -1)
                fun_graph[0].prev_x[k] = 0;
            else
                fun_graph[0].prev_x[k] = myallbl.b[i].value.toDouble();
        }
        if (fun_graph[0].y_name[k] == tr("\xca\xfd\xd6\xb5""0")) {   /* 数值0 */
            fun_graph[0].prev_y[k] = 0;
        } else {
            int i = myallbl.nametoindex(fun_graph[0].y_name[k]);
            if (i == -1)
                fun_graph[0].prev_y[k] = 0;
            else
                fun_graph[0].prev_y[k] = myallbl.b[i].value.toDouble();
        }
    }
}

void VLCVarbCurve::drawAxes()
{
    m_painter.setPen(m_lineColor);
    m_painter.drawLine(0, m_originY, m_width, m_originY);
    m_painter.drawLine(m_originX, 0, m_originX, m_height);
    QFontMetrics fm(m_painter.font());
    int h = fm.height();
    int w = fm.width(QString("0"));
    m_painter.drawText(m_originX - w, h + m_originY, QString("0"));
    int i;
    double v;
    for (i = m_originY - 20, v = m_yScale; i >= 0; i -= 20, v += m_yScale)
        m_painter.drawText(m_originX, i + h / 3, QString::number(v));
    for (i = m_originY + 20, v = -m_yScale; i <= m_height; i += 20, v -= m_yScale)
        m_painter.drawText(m_originX, i + h / 3, QString::number(v));
    for (i = m_originX + 20, v = m_xScale; i <= m_width; i += 20, v += m_xScale)
        m_painter.drawText(i - w, h + m_originY, QString::number(v));
    for (i = m_originX - 20, v = -m_xScale; i >= 0; i -= 20, v -= m_xScale)
        m_painter.drawText(i - w, h + m_originY, QString::number(v));
}

void VLCVarbCurve::drawCurve()
{
    m_painter.begin(&m_pixmap);
    QPen oldPen = m_painter.pen();
    QPen pen = m_painter.pen();
    pen.setWidth(1);
    for (int k = 0; k < 5; k++) {
        if (fun_graph[0].x_name[k] == tr("\xca\xfd\xd6\xb5""0") && fun_graph[0].y_name[k] == tr("\xca\xfd\xd6\xb5""0"))   /* 数值0 / 数值0 */
            continue;
        if (fun_graph[0].x_name[k] == tr("\xca\xfd\xd6\xb5""0"))   /* 数值0 */
            fun_graph[0].cur_x[k] = 0;
        else
            fun_graph[0].cur_x[k] = myallbl.b[myallbl.nametoindex(fun_graph[0].x_name[k])].value.toDouble();
        if (fun_graph[0].y_name[k] == tr("\xca\xfd\xd6\xb5""0"))   /* 数值0 */
            fun_graph[0].cur_y[k] = 0;
        else
            fun_graph[0].cur_y[k] = myallbl.b[myallbl.nametoindex(fun_graph[0].y_name[k])].value.toDouble();
        pen.setColor(QColor(fun_graph[0].color[k]));
        m_painter.setPen(pen);
        m_painter.moveTo((int)(fun_graph[0].prev_x[k] / fun_graph[0].d16 * 20.0 + fun_graph[0].origin_x + 0.5),
                         (int)(fun_graph[0].prev_y[k] / fun_graph[0].d24 * -20.0 + fun_graph[0].origin_y + 0.5));
        m_painter.lineTo((int)(fun_graph[0].cur_x[k] / fun_graph[0].d16 * 20.0 + fun_graph[0].origin_x + 0.5),
                         (int)(fun_graph[0].cur_y[k] / fun_graph[0].d24 * -20.0 + fun_graph[0].origin_y + 0.5));
        fun_graph[0].prev_x[k] = fun_graph[0].cur_x[k];
        fun_graph[0].prev_y[k] = fun_graph[0].cur_y[k];
    }
    m_painter.setPen(oldPen);
    m_painter.end();
}

void VLCVarbCurve::composeImage()
{
    if (doing_key == 1) {
        drawCurve();
    } else {
        if (m_width != width() || m_height != height()) {
            m_width = width();
            m_height = height();
            m_pixmap.resize(m_width, m_height);
        }
        m_pixmap.fill(m_bgColor);
        m_painter.begin(&m_pixmap);
        QFont f(m_painter.font());
        f.setPointSize(12);
        m_painter.setFont(f);
        drawGrid();
        drawAxes();
        m_painter.end();
    }
    repaint(0, 0, width(), height(), false);
}

void VLCVarbCurve::updateWindow()
{
    composeImage();
}

void VLCVarbCurve::setOriginY(INT32 y)
{
    m_originY = y;
    updateWindow();
}

void VLCVarbCurve::setOriginX(INT32 x)
{
    m_originX = x;
    updateWindow();
}

void VLCVarbCurve::mouseMoveEvent(QMouseEvent* e)
{
    QWidget::mouseMoveEvent(e);
    if (!e || !m_dragMode || doing_key == 1)
        return;
    if (m_dragMode == 1) {
    } else if (m_dragMode == 2) {
        int x = e->x();
        int y = e->y();
        m_originX += x - m_lastX;
        m_originY += y - m_lastY;
        fun_graph[0].origin_x = m_originX;
        fun_graph[0].origin_y = height() - m_originY;
        m_lastX = x;
        m_lastY = y;
        updateWindow();
    }
}

void VLCVarbCurve::setYScale(double s)
{
    m_yScale = s;
    updateWindow();
}

void VLCVarbCurve::setXScale(double s)
{
    m_xScale = s;
    updateWindow();
}

void VLCVarbCurve::setLineColor(QColor c)
{
    m_lineColor = c;
    calGridColor();
    updateWindow();
}

void VLCVarbCurve::setBackgroundColor(QColor c)
{
    m_bgColor = c;
    calGridColor();
    updateWindow();
}

void VLCVarbCurve::loadSetting()
{
    setXScale(fun_graph[0].d16);
    setYScale(fun_graph[0].d24);
    setBackgroundColor(QColor(fun_graph[0].bk_color));
    setLineColor(QColor(fun_graph[0].w52));
    setBgIsNull(fun_graph[0].w56);
}

VLCVarbCurve::VLCVarbCurve(QWidget* parent, const char* name)
    : QWidget(parent, name),
      m_originX(0), m_originY(0), m_width(0), m_height(0),
      m_bgColor(Qt::white), m_lineColor(Qt::black),
      m_xScale(1.0), m_yScale(1.0), m_bgIsNull(0), m_dragMode(0)
{
    initUI();
    loadSetting();
}

void VLCVarbCurve::widgetResized()
{
    m_width = width();
    m_height = height();
    if (!fun_graph[0].type) {
        fun_graph[0].origin_x = width() / 2;
        fun_graph[0].origin_y = height() / 2;
    }
    m_originX = (int)fun_graph[0].origin_x;
    m_originY = height() - (int)fun_graph[0].origin_y;
    m_pixmap.resize(m_width, m_height);
    updateWindow();
}
