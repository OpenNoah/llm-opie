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

QPoint VLOProtractor::getSomePoint(int i)
{
    QPoint pt;
    switch (i) {
    case 1:
        pt = m_point1;
        break;
    case 2:
        pt = m_point2;
        break;
    case 3:
        pt = m_point3;
        break;
    }
    return pt;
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

/* Hit test: the triangle of the three points. */
bool VLOProtractor::containsPoint(int x, int y) const
{
    QPointArray pa(3);
    pa[0] = m_point1;
    pa[1] = m_point2;
    pa[2] = m_point3;
    return PtInRegion(pa, x, y);
}

/* The rubber band while placing: a symmetric V with its tip at p1. */
void VLOProtractor::drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2)
{
    QPoint p3(p1.x() * 2 - p2.x(), p2.y());
    p.moveTo(p2);
    p.lineTo(p3);
    p.lineTo(p1);
}

int VLOProtractor::selectPart(int x, int y)
{
    int len = CONTROL_RECT_SIDE_LEN;
    if (vloInRect(controlRect(m_point1, len), x, y)) {
        m_iSelectPart = 1;
        return 1;
    }
    if (vloInRect(controlRect(m_point2, len), x, y)) {
        m_iSelectPart = 2;
        return 1;
    }
    if (vloInRect(controlRect(m_point3, len), x, y)) {
        m_iSelectPart = 3;
        return 1;
    }
    m_iSelectPart = 0;
    return 0;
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
    int left = QMIN(QMIN(m_point2.x(), m_point3.x()), m_point1.x());
    int top = QMIN(QMIN(m_point2.y(), m_point3.y()), m_point1.y());
    int right = QMAX(QMAX(m_point2.x(), m_point3.x()), m_point1.x());
    int bottom = QMAX(QMAX(m_point2.y(), m_point3.y()), m_point1.y());
    QPoint q1(m_point1.x() - left, m_point1.y() - top);
    QPoint q2(m_point2.x() - left, m_point2.y() - top);
    QPoint q3(m_point3.x() - left, m_point3.y() - top);
    QRect r(QPoint(left, top), QPoint(right, bottom));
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

void VLOProtractor::drawControlPoints(QPainter& p)
{
    int len = CONTROL_RECT_SIDE_LEN;
    drawControlSquare(p, m_point1, m_iSelectPart == 1, len);
    drawControlSquare(p, m_point2, m_iSelectPart == 2, len);
    drawControlSquare(p, m_point3, m_iSelectPart == 3, len);
}
