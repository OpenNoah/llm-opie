/* vloballmirror.cpp -- VLOBallMirror, the base of the curved utensils
 * (vendor TU 0x4D6A60..0x4D84A0, static initialiser 0x4D6F2C). See
 * vloballmirror.h. Functions are in the vendor's address order.
 *
 * Verification: checked against the disassembly only. */

#include "vloballmirror.h"
#include <qpainter.h>
#include <qpointarray.h>
#include <stdlib.h>
#include <math.h>

static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void VLOBallMirror::drawControlPoints(QPainter& p)
{
    int len = CONTROL_RECT_SIDE_LEN;
    drawControlSquare(p, m_ptEnd1, m_iSelectPart == 1, len);
    drawControlSquare(p, m_ptEnd2, m_iSelectPart == 2, len);
}

VLOBallMirror::~VLOBallMirror()
{
}

VLOBallMirror::VLOBallMirror(UTENSIL_TYPE type)
    : VLOUtensil(type)
{
}

void VLOBallMirror::positionChanged(int dx, int dy)
{
    m_ptEnd1 += QPoint(dx, dy);
    m_ptEnd2 += QPoint(dx, dy);
    m_ptMid += QPoint(dx, dy);
}

/* The middle (part 3) can be picked but is neither drawn nor moved. */
int VLOBallMirror::selectPart(int x, int y)
{
    int len = CONTROL_RECT_SIDE_LEN;
    QRect r1 = controlRect(m_ptEnd1, len);
    if (x >= r1.left() && x <= r1.right() && y >= r1.top() && y <= r1.bottom()) {
        m_iSelectPart = 1;
        return 1;
    }
    QRect r2 = controlRect(m_ptEnd2, len);
    if (x >= r2.left() && x <= r2.right() && y >= r2.top() && y <= r2.bottom()) {
        m_iSelectPart = 2;
        return 1;
    }
    QRect r3 = controlRect(m_ptMid, len);
    if (x >= r3.left() && x <= r3.right() && y >= r3.top() && y <= r3.bottom()) {
        m_iSelectPart = 3;
        return 1;
    }
    m_iSelectPart = 0;
    return 0;
}

/* The outline shown while the pen drags out a new one: the circle
 * about p1 through p2. */
void VLOBallMirror::drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2)
{
    int r = (int)sqrt(((double)p2.x() - (double)p1.x()) * ((double)p2.x() - (double)p1.x())
                      + ((double)p2.y() - (double)p1.y()) * ((double)p2.y() - (double)p1.y()));
    p.drawEllipse(p1.x() - r, p1.y() - r, r * 2, r * 2);
}

/* An end follows the pen around the circle. */
QRect VLOBallMirror::tryToMoveSelectedPart(int dx, int dy)
{
    QPoint pt;
    if (m_iSelectPart == 1)
        pt = QPoint(dx + m_ptEnd1.x(), dy + m_ptEnd1.y());
    else if (m_iSelectPart == 2)
        pt = QPoint(dx + m_ptEnd2.x(), dy + m_ptEnd2.y());
    else
        return QRect();
    double a = vloAngle(m_point1.x(), m_point1.y(), pt.x(), pt.y()) * (PI / 180);
    pt.setX((int)(m_point1.x() + m_dRadius * cos(a)));
    pt.setY((int)(m_point1.y() - m_dRadius * sin(a)));
    return controlRect(pt, CONTROL_RECT_SIDE_LEN);
}

void VLOBallMirror::redraw()
{
    double a = m_dAngle1 * (PI / 180);
    m_ptEnd1 = QPoint((int)(m_point1.x() + m_dRadius * cos(a)),
                      (int)(m_point1.y() - m_dRadius * sin(a)));
    a = m_dAngle2 * (PI / 180);
    m_ptEnd2 = QPoint((int)(m_point1.x() + m_dRadius * cos(a)),
                      (int)(m_point1.y() - m_dRadius * sin(a)));
    a = (m_dAngle2 + m_dAngle1) / 2 * (PI / 180);
    m_ptMid = QPoint((int)(m_point1.x() + m_dRadius * cos(a)),
                     (int)(m_point1.y() - m_dRadius * sin(a)));
}

/* Inside the circle, within the arc's angles, and outside the triangle
 * of the centre and the two ends (pulled 2 px towards the centre): the
 * circular segment the arc bounds. */
bool VLOBallMirror::containsPoint(int x, int y) const
{
    double d = sqrt(((double)x - (double)m_point1.x()) * ((double)x - (double)m_point1.x())
                    + ((double)y - (double)m_point1.y()) * ((double)y - (double)m_point1.y()));
    if (vloSign(d - m_dRadius) > 0)
        return false;
    double a = vloAngle(m_point1.x(), m_point1.y(), x, y);
    double a1 = m_dAngle1;
    while (a1 < 0)
        a1 += 360.0;
    while (a1 >= 360.0)
        a1 -= 360.0;
    double a2 = m_dAngle2;
    while (a2 < 0)
        a2 += 360.0;
    while (a2 >= 360.0)
        a2 -= 360.0;
    if (a2 < a1) {
        if (a < a1 && a > a2)
            return false;
    } else if (a1 < a2) {
        if (a > a2)
            return false;
        if (a < a1)
            return false;
    } else if (a != a1) {
        return false;
    }
    int cx = m_point1.x();
    int cy = m_point1.y();
    int x1 = m_ptEnd1.x();
    int y1 = m_ptEnd1.y();
    int x2 = m_ptEnd2.x();
    int y2 = m_ptEnd2.y();
    if (x1 < cx)
        x1 += 2;
    else if (x1 > cx)
        x1 -= 2;
    if (x2 < cx)
        x2 += 2;
    else if (x2 > cx)
        x2 -= 2;
    if (y1 < cy)
        y1 += 2;
    else if (y1 > cy)
        y1 -= 2;
    if (y2 < cy)
        y2 += 2;
    else if (y2 > cy)
        y2 -= 2;
    QPointArray pa(3);
    pa[0] = m_point1;
    pa[1] = QPoint(x1, y1);
    pa[2] = QPoint(x2, y2);
    return !PtInRegion(pa, x, y);
}

/* Dragging an end turns the arc: the other end keeps the span. */
void VLOBallMirror::endMoveSelectedPart(int dx, int dy)
{
    if (dx == 0 && dy == 0)
        return;
    if (m_iSelectPart == 1) {
        double a = vloAngle(m_point1.x(), m_point1.y(), m_ptEnd1.x() + dx, m_ptEnd1.y() + dy);
        double old = m_dAngle1;
        m_dAngle1 = a;
        m_dAngle2 += a - old;
    } else if (m_iSelectPart == 2) {
        double a = vloAngle(m_point1.x(), m_point1.y(), m_ptEnd2.x() + dx, m_ptEnd2.y() + dy);
        double old = m_dAngle2;
        m_dAngle2 = a;
        m_dAngle1 += a - old;
    }
    redraw();
}
