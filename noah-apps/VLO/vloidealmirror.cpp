/* vloidealmirror.cpp -- VLOIdealMirror, the base of the straight
 * utensils (vendor TU 0x4D84A0..0x4D8DC0, static initialiser
 * 0x4D8AC8). See vloidealmirror.h. Functions are in the vendor's
 * address order.
 *
 * Verification: checked against the disassembly only. */

#include "vloidealmirror.h"
#include <qpainter.h>
#include <stdlib.h>
#include <math.h>

static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

/* The subclasses draw. */
void VLOIdealMirror::redraw()
{
}

QPoint VLOIdealMirror::getSomePoint(int i)
{
    QPoint pt;
    if (i == 1)
        pt = m_point1;
    else if (i == 2)
        pt = m_point2;
    return pt;
}

void VLOIdealMirror::drawControlPoints(QPainter& p)
{
    int len = CONTROL_RECT_SIDE_LEN;
    drawControlSquare(p, m_point1, m_iSelectPart == 1, len);
    drawControlSquare(p, m_point2, m_iSelectPart == 2, len);
}

/* The line shown while the pen drags out a new one. */
void VLOIdealMirror::drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2)
{
    p.drawLine(p1.x(), p1.y(), p2.x(), p2.y());
}

VLOIdealMirror::~VLOIdealMirror()
{
}

VLOIdealMirror::VLOIdealMirror(UTENSIL_TYPE type)
    : VLOUtensil(type)
{
    m_iHitLen = 0;
}

void VLOIdealMirror::endMoveSelectedPart(int dx, int dy)
{
    if (m_iSelectPart == 1) {
        m_point1.ry() += dy;
        m_point1.rx() += dx;
    } else if (m_iSelectPart == 2) {
        m_point2.rx() += dx;
        m_point2.ry() += dy;
    }
    redraw();
}

/* Vendor quirk kept: with no part selected the rectangle is centred on
 * (dx, dy) itself. */
QRect VLOIdealMirror::tryToMoveSelectedPart(int dx, int dy)
{
    QPoint pt(dx, dy);
    if (m_iSelectPart == 1)
        pt += m_point1;
    else if (m_iSelectPart == 2)
        pt += m_point2;
    return controlRect(pt, CONTROL_RECT_SIDE_LEN);
}

int VLOIdealMirror::selectPart(int x, int y)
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
    m_iSelectPart = 0;
    return 0;
}

/* A hit is inside the thin ellipse about the two ends. */
bool VLOIdealMirror::containsPoint(int x, int y) const
{
    int d1 = (int)sqrt(((double)x - (double)m_point1.x()) * ((double)x - (double)m_point1.x())
                       + ((double)y - (double)m_point1.y()) * ((double)y - (double)m_point1.y()));
    int d2 = (int)sqrt(((double)x - (double)m_point2.x()) * ((double)x - (double)m_point2.x())
                       + ((double)y - (double)m_point2.y()) * ((double)y - (double)m_point2.y()));
    return d1 + d2 <= m_iHitLen;
}
