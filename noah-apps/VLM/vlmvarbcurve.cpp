/* vlmvarbcurve.cpp -- VLMVarbCurve, the variable-curve plot (vendor unit
 * 0x4eeeb0..0x4f21f0); see vlmvarbcurve.h. */

#include "vlmvarbcurve.h"
#include "vlmkernel.h"
#include <qtimer.h>
#include <qfontmetrics.h>
#include <qpen.h>
#include <stdlib.h>        /* getenv */
#include <math.h>          /* fabs */

/* The unit's static initialiser: the NK2 picture directory every unit
 * gets, unused here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void VLMVarbCurve::setBgIsNull(BOOL b)
{
    m_bgIsNull = b;
}

BOOL VLMVarbCurve::bgIsNull() const
{
    return m_bgIsNull;
}

double VLMVarbCurve::xScale()
{
    return m_xScale;
}

double VLMVarbCurve::yScale()
{
    return m_yScale;
}

INT32 VLMVarbCurve::originX()
{
    return m_originX;
}

INT32 VLMVarbCurve::originY()
{
    return m_originY;
}

void VLMVarbCurve::mouseReleaseEvent(QMouseEvent* e)
{
    QWidget::mouseReleaseEvent(e);
    if (e)
        m_dragMode = 0;
}

void VLMVarbCurve::calGridColor()
{
    m_gridColor.setRgb((m_bgColor.red() * 3 + m_lineColor.red()) / 4,
                       (m_bgColor.green() * 3 + m_lineColor.green()) / 4,
                       (m_bgColor.blue() * 3 + m_lineColor.blue()) / 4);
}

void VLMVarbCurve::drawGrid()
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

QColor VLMVarbCurve::lineColor() const
{
    return m_lineColor;
}

QColor VLMVarbCurve::backgroundColor() const
{
    return m_bgColor;
}

void VLMVarbCurve::paintEvent(QPaintEvent* e)
{
    if (e)
        bitBlt(this, 0, 0, &m_pixmap);
}

VLMVarbCurve::~VLMVarbCurve()
{
}

void VLMVarbCurve::mousePressEvent(QMouseEvent* e)
{
    QWidget::mousePressEvent(e);
    if (!e)
        return;
    int x = e->x();
    int y = e->y();
    m_dragMode = 1;
    m_lastX = x;
    m_lastY = y;
    if (fabs(x - m_originX) <= 6.0 && fabs(y - m_originY) <= 6.0)
        m_dragMode = 2;
}

void VLMVarbCurve::initUI()
{
    setCaption(tr("\xb1\xe4\xc1\xbf\xc7\xfa\xcf\xdf"));   /* 变量曲线 */
    setBackgroundMode(NoBackground);
    calGridColor();
    setFocusPolicy(NoFocus);
    QTimer::singleShot(50, this, SLOT(widgetResized()));
}

/* (@0x4efa2c) The five curves' start values: for each of fun_graph[0]'s
 * five x/y variable names other than 数值0, the variable's value now (0
 * when unknown or 数值0); a curve with both names 数值0 is left alone. */
void VLMVarbCurve::preparInit()
{
    for (int k = 0; k < 5; k++) {
        if (fun_graph[0].s288[k] == tr("\xca\xfd\xd6\xb5""0") && fun_graph[0].s308[k] == tr("\xca\xfd\xd6\xb5""0"))   /* 数值0 / 数值0 */
            continue;
        if (fun_graph[0].s288[k] == tr("\xca\xfd\xd6\xb5""0")) {   /* 数值0 */
            fun_graph[0].d104[k] = 0;
        } else {
            int i = myallbl.nametoindex(fun_graph[0].s288[k]);
            if (i == -1)
                fun_graph[0].d104[k] = 0;
            else
                fun_graph[0].d104[k] = myallbl.b[i].value.toDouble();
        }
        if (fun_graph[0].s308[k] == tr("\xca\xfd\xd6\xb5""0")) {   /* 数值0 */
            fun_graph[0].d208[k] = 0;
        } else {
            int i = myallbl.nametoindex(fun_graph[0].s308[k]);
            if (i == -1)
                fun_graph[0].d208[k] = 0;
            else
                fun_graph[0].d208[k] = myallbl.b[i].value.toDouble();
        }
    }
}

void VLMVarbCurve::drawAxes()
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
    for (i = m_originY - 20, v = 1.0; i >= 0; i -= 20, v += 1.0)
        m_painter.drawText(m_originX, i + h / 3, QString::number(v));
    for (i = m_originY + 20, v = -1.0; i <= m_height; i += 20, v -= 1.0)
        m_painter.drawText(m_originX, i + h / 3, QString::number(v));
    for (i = m_originX + 20, v = 1.0; i <= m_width; i += 20, v += 1.0)
        m_painter.drawText(i - w, h + m_originY, QString::number(v));
    for (i = m_originX - 20, v = -1.0; i >= 0; i -= 20, v -= 1.0)
        m_painter.drawText(i - w, h + m_originY, QString::number(v));
    m_painter.setPen(Qt::red);
    m_painter.drawText(5, 15, tr("X(%1:%1)").arg(1).arg(m_xScale));
    m_painter.drawText(5, 32, tr("Y(%1:%1)").arg(1).arg(m_yScale));
}

void VLMVarbCurve::drawCurve()
{
    if (!fun_graph[0].i0)
        return;
    m_painter.begin(&m_pixmap);
    QPen oldPen = m_painter.pen();
    QPen pen = m_painter.pen();
    pen.setWidth(1);
    for (int k = 0; k < 5; k++) {
        if (fun_graph[0].s288[k] == tr("\xca\xfd\xd6\xb5""0") && fun_graph[0].s308[k] == tr("\xca\xfd\xd6\xb5""0"))   /* 数值0 / 数值0 */
            continue;
        if (fun_graph[0].s288[k] == tr("\xca\xfd\xd6\xb5""0"))   /* 数值0 */
            fun_graph[0].d144[k] = 0;
        else
            fun_graph[0].d144[k] = myallbl.b[myallbl.nametoindex(fun_graph[0].s288[k])].value.toDouble();
        if (fun_graph[0].s308[k] == tr("\xca\xfd\xd6\xb5""0"))   /* 数值0 */
            fun_graph[0].d248[k] = 0;
        else
            fun_graph[0].d248[k] = myallbl.b[myallbl.nametoindex(fun_graph[0].s308[k])].value.toDouble();
        pen.setColor(QColor(fun_graph[0].i60[k]));
        m_painter.setPen(pen);
        m_painter.moveTo((int)(fun_graph[0].d104[k] / fun_graph[0].d16 * 20.0 + fun_graph[0].d32 + 0.5),
                         (int)(fun_graph[0].d208[k] / fun_graph[0].d24 * -20.0 + fun_graph[0].d40 + 0.5));
        m_painter.lineTo((int)(fun_graph[0].d144[k] / fun_graph[0].d16 * 20.0 + fun_graph[0].d32 + 0.5),
                         (int)(fun_graph[0].d248[k] / fun_graph[0].d24 * -20.0 + fun_graph[0].d40 + 0.5));
        fun_graph[0].d104[k] = fun_graph[0].d144[k];
        fun_graph[0].d208[k] = fun_graph[0].d248[k];
    }
    m_painter.setPen(oldPen);
    m_painter.end();
}

void VLMVarbCurve::composeImage()
{
    if (start_key == 1) {
        drawCurve();
    } else {
        QSize s = size();
        m_width = s.width();
        m_height = s.height();
        m_pixmap.resize(m_width, m_height);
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

void VLMVarbCurve::updateWindow()
{
    composeImage();
}

void VLMVarbCurve::setOriginY(INT32 y)
{
    m_originY = y;
    updateWindow();
}

void VLMVarbCurve::setOriginX(INT32 x)
{
    m_originX = x;
    updateWindow();
}

void VLMVarbCurve::mouseMoveEvent(QMouseEvent* e)
{
    QWidget::mouseMoveEvent(e);
    if (!e || !m_dragMode || start_key == 1)
        return;
    if (m_dragMode == 1) {
    } else if (m_dragMode == 2) {
        int x = e->x();
        int y = e->y();
        m_originX += x - m_lastX;
        m_originY += y - m_lastY;
        if (m_originX < 2)
            m_originX = 2;
        else if (m_originX >= width())
            m_originX = width() - 2;
        if (m_originY < 2)
            m_originY = 2;
        else if (m_originY >= height())
            m_originY = height() - 2;
        fun_graph[0].d32 = m_originX;
        fun_graph[0].d40 = m_originY;
        m_lastX = x;
        m_lastY = y;
        updateWindow();
    }
}

void VLMVarbCurve::setYScale(double s)
{
    m_yScale = s;
    updateWindow();
}

void VLMVarbCurve::setXScale(double s)
{
    m_xScale = s;
    updateWindow();
}

void VLMVarbCurve::setLineColor(QColor c)
{
    m_lineColor = c;
    calGridColor();
    updateWindow();
}

void VLMVarbCurve::setBackgroundColor(QColor c)
{
    m_bgColor = c;
    calGridColor();
    updateWindow();
}

void VLMVarbCurve::loadSetting()
{
    setXScale(fun_graph[0].d16);
    setYScale(fun_graph[0].d24);
    setBackgroundColor(QColor(fun_graph[0].i48));
    setLineColor(QColor(fun_graph[0].i52));
    setBgIsNull(fun_graph[0].i56);
    setOriginX((int)fun_graph[0].d32);
    setOriginY((int)fun_graph[0].d40);
}

VLMVarbCurve::VLMVarbCurve(QWidget* parent, const char* name)
    : QWidget(parent, name),
      m_originX(0), m_originY(0), m_width(0), m_height(0),
      m_bgColor(Qt::white), m_lineColor(Qt::black),
      m_xScale(1.0), m_yScale(1.0), m_bgIsNull(0), m_dragMode(0)
{
    initUI();
    loadSetting();
}

void VLMVarbCurve::widgetResized()
{
    m_width = size().width();
    m_height = size().height();
    if (!fun_graph[0].i0) {
        fun_graph[0].d32 = m_width / 2;
        fun_graph[0].d40 = m_height / 2;
    }
    m_originX = (int)fun_graph[0].d32;
    m_originY = (int)fun_graph[0].d40;
    updateWindow();
}
