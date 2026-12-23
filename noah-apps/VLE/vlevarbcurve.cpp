/* VLEVarbCurve. Reconstructed from the vendor VLE (TU
 * 0x4B6690..0x4B99A0); see vlevarbcurve.h and np1501 notes 16 §55.
 * Checked against the disassembly only; nothing in the gate run opens
 * it. */

#include "vlevarbcurve.h"
#include "vlallbl.h"       /* myallbl */
#include "vlfungraph.h"
#include <qtimer.h>
#include <qfontmetrics.h>
#include <qpen.h>
#include <stdlib.h>        /* getenv */
#include <math.h>          /* fabs */

/* The TU's static initialiser 0x4B7030: the nk2public picture
 * directory at 0x647CB0, unused here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void VLEVarbCurve::setBgIsNull(BOOL b)
{
    m_bgIsNull = b;
}

BOOL VLEVarbCurve::bgIsNull() const
{
    return m_bgIsNull;
}

float VLEVarbCurve::xScale()
{
    return m_xScale;
}

float VLEVarbCurve::yScale()
{
    return m_yScale;
}

INT32 VLEVarbCurve::originX()
{
    return m_originX;
}

INT32 VLEVarbCurve::originY()
{
    return m_originY;
}

void VLEVarbCurve::setRunState(bool running)
{
    m_running = running;
}

void VLEVarbCurve::procStopClicked()
{
    fun_graph[0].runState = 2;
    setRunState(false);
    m_recording = 0;
}

void VLEVarbCurve::closeEvent(QCloseEvent* e)
{
    if (m_running)
        procStopClicked();
    NK2Widget::closeEvent(e);
}

void VLEVarbCurve::procClearClicked()
{
    fun_graph[0].runState = 3;
    prepar_fun_graph(0);
}

void VLEVarbCurve::mouseReleaseEvent(QMouseEvent* e)
{
    QWidget::mouseReleaseEvent(e);
    if (e)
        m_dragMode = 0;
}

void VLEVarbCurve::calGridColor()
{
    m_gridColor.setRgb((m_bgColor.red() * 3 + m_lineColor.red()) / 4,
                       (m_bgColor.green() * 3 + m_lineColor.green()) / 4,
                       (m_bgColor.blue() * 3 + m_lineColor.blue()) / 4);
}

void VLEVarbCurve::drawGrid()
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

QColor VLEVarbCurve::lineColor() const
{
    return m_lineColor;
}

QColor VLEVarbCurve::backgroundColor() const
{
    return m_bgColor;
}

void VLEVarbCurve::paintEvent(QPaintEvent* e)
{
    if (e)
        bitBlt(this, 0, 0, &m_pixmap);
}

VLEVarbCurve::~VLEVarbCurve()
{
}

void VLEVarbCurve::mousePressEvent(QMouseEvent* e)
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

void VLEVarbCurve::initUI()
{
    clearWFlags(WStyle_ContextHelp);
    m_recording = 0;
    setCaption(tr("\xb1\xe4\xc1\xbf\xc7\xfa\xcf\xdf"));   /* 变量曲线 */
    setBackgroundMode(NoBackground);
    calGridColor();
    setRunState(false);
    m_timerId = 0;
    setFocusPolicy(NoFocus);
    QTimer::singleShot(50, this, SLOT(widgetResized()));
}

/* Reload each curve's previous point from the current variable values.
 * The vendor has it (0x4B7324) but nothing calls it; unlike drawCurve
 * it uses toFloat and has no "t" case. */
void VLEVarbCurve::loadStartPoints()
{
    for (int k = 0; k < 5; k++) {
        if (fun_graph[0].xName[k] == tr("\xce\xde\xb1\xe4\xc1\xbf")
            && fun_graph[0].yName[k] == tr("\xce\xde\xb1\xe4\xc1\xbf"))   /* 无变量 */
            continue;
        if (fun_graph[0].xName[k] == tr("\xce\xde\xb1\xe4\xc1\xbf")) {
            fun_graph[0].prevX[k] = 0;
        } else {
            int i = myallbl.nametoindex(fun_graph[0].xName[k]);
            if (i == -1)
                fun_graph[0].prevX[k] = 0;
            else
                fun_graph[0].prevX[k] = myallbl.b[i].value.toFloat();
        }
        if (fun_graph[0].yName[k] == tr("\xce\xde\xb1\xe4\xc1\xbf")) {
            fun_graph[0].prevY[k] = 0;
        } else {
            int i = myallbl.nametoindex(fun_graph[0].yName[k]);
            if (i == -1)
                fun_graph[0].prevY[k] = 0;
            else
                fun_graph[0].prevY[k] = myallbl.b[i].value.toFloat();
        }
    }
}

void VLEVarbCurve::drawAxes()
{
    m_painter.setPen(m_lineColor);
    m_painter.drawLine(0, m_originY, m_width, m_originY);
    m_painter.drawLine(m_originX, 0, m_originX, m_height);
    QFontMetrics fm(m_painter.font());
    int h = fm.height();
    int w = fm.width(QString("0"));
    m_painter.drawText(m_originX - w, h + m_originY, QString("0"));
    int i;
    float v;
    for (i = m_originY - 20, v = 1.0f; i >= 0; i -= 20, v += 1.0f)
        m_painter.drawText(m_originX, i + h / 3, QString::number(v));
    for (i = m_originY + 20, v = -1.0f; i <= m_height; i += 20, v -= 1.0f)
        m_painter.drawText(m_originX, i + h / 3, QString::number(v));
    for (i = m_originX + 20, v = 1.0f; i <= m_width; i += 20, v += 1.0f)
        m_painter.drawText(i - w, h + m_originY, QString::number(v));
    for (i = m_originX - 20, v = -1.0f; i >= 0; i -= 20, v -= 1.0f)
        m_painter.drawText(i - w, h + m_originY, QString::number(v));
    m_painter.setPen(Qt::red);
    m_painter.drawText(5, 15, tr("X(%1:%1)").arg(1).arg(m_xScale));
    m_painter.drawText(5, 32, tr("Y(%1:%1)").arg(1).arg(m_yScale));
}

void VLEVarbCurve::drawCurve()
{
    if (!fun_graph[0].inUse || fun_graph[0].runState != 1)
        return;
    m_painter.begin(&m_pixmap);
    QPen oldPen = m_painter.pen();
    QPen pen = m_painter.pen();
    pen.setWidth(1);
    for (int k = 0; k < 5; k++) {
        if (fun_graph[0].xName[k] == tr("\xce\xde\xb1\xe4\xc1\xbf")
            && fun_graph[0].yName[k] == tr("\xce\xde\xb1\xe4\xc1\xbf"))   /* 无变量 */
            continue;
        if (fun_graph[0].xName[k] == tr("\xce\xde\xb1\xe4\xc1\xbf"))
            fun_graph[0].curX[k] = 0;
        else if (fun_graph[0].xName[k] == "t")
            fun_graph[0].curX[k] = fun_graph[0].t;
        else
            fun_graph[0].curX[k] = myallbl.b[myallbl.nametoindex(fun_graph[0].xName[k])].value.toDouble();
        if (fun_graph[0].yName[k] == tr("\xce\xde\xb1\xe4\xc1\xbf"))
            fun_graph[0].curY[k] = 0;
        else if (fun_graph[0].yName[k] == "t")
            fun_graph[0].curY[k] = fun_graph[0].t;
        else
            fun_graph[0].curY[k] = myallbl.b[myallbl.nametoindex(fun_graph[0].yName[k])].value.toDouble();
        if (fun_graph[0].curX[k] > 1e20 || fun_graph[0].curY[k] > 1e20) {
            /* The vendor stops here without ending the painter. */
            fun_graph[0].runState = 2;
            return;
        }
        pen.setColor(QColor(fun_graph[0].color[k]));
        m_painter.setPen(pen);
        m_painter.moveTo((int)(fun_graph[0].originX + fun_graph[0].prevX[k] / fun_graph[0].xScale * 20.0 + 0.5),
                         (int)(fun_graph[0].originY + fun_graph[0].prevY[k] / fun_graph[0].yScale * -20.0 + 0.5));
        m_painter.lineTo((int)(fun_graph[0].originX + fun_graph[0].curX[k] / fun_graph[0].xScale * 20.0 + 0.5),
                         (int)(fun_graph[0].originY + fun_graph[0].curY[k] / fun_graph[0].yScale * -20.0 + 0.5));
        fun_graph[0].prevX[k] = fun_graph[0].curX[k];
        fun_graph[0].prevY[k] = fun_graph[0].curY[k];
    }
    m_painter.setPen(oldPen);
    m_painter.end();
}

void VLEVarbCurve::composeImage()
{
    if (m_recording == 1) {
        drawCurve();
    } else {
        int w = width();
        int h = height();
        m_height = h;
        m_width = w;
        m_pixmap.resize(w, h);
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

void VLEVarbCurve::updateWindow()
{
    composeImage();
}

void VLEVarbCurve::procTiming()
{
    updateWindow();
}

void VLEVarbCurve::timerEvent(QTimerEvent* e)
{
    if (e->timerId() == m_timerId)
        procTiming();
    else
        QObject::timerEvent(e);
}

void VLEVarbCurve::procRecClicked()
{
    updateWindow();
    m_recording = 1;
    fun_graph[0].runState = 1;
    myallbl.b[0].value = "0";
    myallbl.b[0].s64 = "0";
    fun_graph[0].t = 0;
    prepar_fun_graph(0);
    setRunState(true);
}

void VLEVarbCurve::setOriginY(INT32 y)
{
    m_originY = y;
    updateWindow();
}

void VLEVarbCurve::setOriginX(INT32 x)
{
    m_originX = x;
    updateWindow();
}

void VLEVarbCurve::mouseMoveEvent(QMouseEvent* e)
{
    QWidget::mouseMoveEvent(e);
    if (!e || !m_dragMode || m_recording == 1)
        return;
    if (m_dragMode == 1) {
    } else if (m_dragMode == 2) {
        int x = e->x();
        int y = e->y();
        m_originX += x - m_lastX;
        m_originY += y - m_lastY;
        if (m_originX < 0)
            m_originX = 0;
        else if (m_originX > width())
            m_originX = width() - 1;
        if (m_originY < 0)
            m_originY = 0;
        else if (m_originY > height())
            m_originY = height() - 1;
        fun_graph[0].originX = m_originX;
        fun_graph[0].originY = m_originY;
        m_lastX = x;
        m_lastY = y;
        updateWindow();
    }
}

void VLEVarbCurve::setYScale(float s)
{
    m_yScale = s;
    updateWindow();
}

void VLEVarbCurve::setXScale(float s)
{
    m_xScale = s;
    updateWindow();
}

void VLEVarbCurve::setLineColor(QColor c)
{
    m_lineColor = c;
    calGridColor();
    updateWindow();
}

void VLEVarbCurve::setBackgroundColor(QColor c)
{
    m_bgColor = c;
    calGridColor();
    updateWindow();
}

void VLEVarbCurve::loadSetting()
{
    setXScale(fun_graph[0].xScale);
    setYScale(fun_graph[0].yScale);
    setBackgroundColor(QColor(fun_graph[0].bgRgb));
    setLineColor(QColor(fun_graph[0].lineRgb));
    setBgIsNull(fun_graph[0].bgIsNull);
    setOriginX((int)fun_graph[0].originX);
    setOriginY((int)fun_graph[0].originY);
}

VLEVarbCurve::VLEVarbCurve(QWidget* parent, const char* name)
    : NK2Widget(parent, name, 1, 0),
      m_originX(0), m_originY(0), m_width(0), m_height(0),
      m_bgColor(Qt::white), m_lineColor(Qt::black),
      m_xScale(1.0f), m_yScale(1.0f), m_bgIsNull(0), m_dragMode(0)
{
    initUI();
    loadSetting();
}

void VLEVarbCurve::widgetResized()
{
    int w = width();
    int h = height();
    m_height = h;
    m_width = w;
    if (!fun_graph[0].inUse) {
        fun_graph[0].originX = w / 2;
        fun_graph[0].originY = h / 2;
    }
    m_originX = (int)fun_graph[0].originX;
    m_originY = (int)fun_graph[0].originY;
    updateWindow();
}

#include "vlevarbcurve.moc"
