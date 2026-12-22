/* vloprotractor.cpp -- VLOProtractor, the 量角器 utensil (vendor TU
 * 0x4EC7F0..0x4EE080, static initialiser 0x4ED0C4). See
 * vloprotractor.h. Functions are in the vendor's address order;
 * redraw is emitted after the initialiser.
 *
 * Verification: checked against the disassembly only. */

#include "vloprotractor.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <qfont.h>
#include <qfontmetrics.h>
#include <qobject.h>
#include <stdlib.h>
#include <math.h>

int VLOProtractor::s_iNum = 0;                  /* 0x5d77b0 */
static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

QPoint VLOProtractor::getSomePoint(int i)
{
    QPoint pt;
    if (i == 2)
        pt = m_point2;
    else if (i == 3)
        pt = m_point3;
    else if (i == 1)
        pt = m_point1;
    return pt;
}

void VLOProtractor::drawControlPoints(QPainter& p)
{
    int len = CONTROL_RECT_SIDE_LEN;
    drawControlSquare(p, m_point1, m_iSelectPart == 1, len);
    drawControlSquare(p, m_point2, m_iSelectPart == 2, len);
    drawControlSquare(p, m_point3, m_iSelectPart == 3, len);
}

VLOProtractor::~VLOProtractor()
{
    s_iNum--;
}

VLOProtractor::VLOProtractor()
    : VLOUtensil(UT_PROTRACTOR)
{
    s_iNum++;
}

void VLOProtractor::endMoveSelectedPart(int dx, int dy)
{
    if (m_iSelectPart == 1)
        m_point1 += QPoint(dx, dy);
    else if (m_iSelectPart == 2)
        m_point2 += QPoint(dx, dy);
    else if (m_iSelectPart == 3)
        m_point3 += QPoint(dx, dy);
    redraw();
}

QRect VLOProtractor::tryToMoveSelectedPart(int dx, int dy)
{
    if (m_iSelectPart == 1)
        return controlRect(QPoint(dx, dy) + m_point1, CONTROL_RECT_SIDE_LEN);
    if (m_iSelectPart == 2)
        return controlRect(QPoint(dx, dy) + m_point2, CONTROL_RECT_SIDE_LEN);
    if (m_iSelectPart == 3)
        return controlRect(QPoint(dx, dy) + m_point3, CONTROL_RECT_SIDE_LEN);
    return QRect();
}

int VLOProtractor::selectPart(int x, int y)
{
    int len = CONTROL_RECT_SIDE_LEN;
    QRect r1 = controlRect(m_point1, len);
    if (x >= r1.left() && x <= r1.right() && y >= r1.top() && y <= r1.bottom()) {
        m_iSelectPart = 1;
        return 1;
    }
    QRect r2 = controlRect(m_point2, len);
    if (x >= r2.left() && x <= r2.right() && y >= r2.top() && y <= r2.bottom()) {
        m_iSelectPart = 2;
        return 1;
    }
    QRect r3 = controlRect(m_point3, len);
    if (x >= r3.left() && x <= r3.right() && y >= r3.top() && y <= r3.bottom()) {
        m_iSelectPart = 3;
        return 1;
    }
    m_iSelectPart = 0;
    return 0;
}

/* The rubber band while placing: a symmetric V with its tip at p1. */
void VLOProtractor::drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2)
{
    p.moveTo(p2);
    p.lineTo(p1.x() * 2 - p2.x(), p2.y());
    p.lineTo(p1);
}

/* Hit test: the triangle of the three points. */
bool VLOProtractor::containsPoint(int x, int y) const
{
    QPointArray pa(3);
    pa[0] = m_point1;
    pa[1] = m_point2;
    pa[2] = m_point3;
    return PtInRegion(pa, x, y);
}

/* The two legs and, right of the vertex, the angle in degrees. */
void VLOProtractor::redraw()
{
    QFont font("noah", 12, 50);
    double d = fabs(vloAngle(m_point3, m_point1) - vloAngle(m_point3, m_point2));
    if (d > 180.0)
        d = 360.0 - d;
    QString s = QString::number(getNumPrec(d, 2)) + QObject::tr("\xa1\xe3");   /* GBK "°" */
    int tw = QFontMetrics(font).width(s);
    int th = QFontMetrics(font).height();
    QPoint lt(QMIN(QMIN(m_point2.x(), m_point3.x()), m_point1.x()),
              QMIN(QMIN(m_point2.y(), m_point3.y()), m_point1.y()));
    QPoint q1 = m_point1 - lt;
    QPoint q2 = m_point2 - lt;
    QPoint q3 = m_point3 - lt;
    QPoint rb(QMAX(QMAX(m_point2.x(), m_point3.x()), m_point1.x()),
              QMAX(QMAX(m_point2.y(), m_point3.y()), m_point1.y()));
    QRect r(lt, rb);
    r.setWidth(tw + r.width() + 2);
    r.setHeight(th + r.height());
    QPixmap pix(r.size());
    QPainter p(&pix);
    p.setPen(QPen(m_lineColor, m_iLineWidth));
    p.setFont(font);
    p.drawText(q3.x() + 5, th + q3.y(), s);
    p.moveTo(q2);
    p.lineTo(q3);
    p.lineTo(q1);
    p.end();
    *m_pImage = pix;
    m_pImage->setAlphaBuffer(true);
    m_rect = r;
}
