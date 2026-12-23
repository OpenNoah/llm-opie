/* vloconvexmirror.cpp -- VLOConvexMirror, the 凸面镜 utensil (vendor TU
 * 0x4D3510..0x4D47C0, static initialiser 0x4D3C00). See
 * vloconvexmirror.h. Functions are in the vendor's address order;
 * redraw is emitted after the initialiser.
 *
 * Verification: checked against the disassembly only. */

#include "vloconvexmirror.h"
#include "vlokernel.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <stdlib.h>
#include <math.h>

int VLOConvexMirror::s_iNum = 0;                /* 0x5d7710 */
static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void VLOConvexMirror::deleteKernelObjects()
{
    VLOKernel::delLines(this);
    VLOKernel::commit();
}

void VLOConvexMirror::drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2)
{
    VLOBallMirror::drawReadyGraph(p, p1, p2);
}

VLOConvexMirror::~VLOConvexMirror()
{
    s_iNum--;
    deleteKernelObjects();
    if (m_pArc) {
        delete m_pArc;
        m_pArc = 0;
    }
}

VLOConvexMirror::VLOConvexMirror()
    : VLOBallMirror(UT_CONVEX_MIRROR)
{
    s_iNum++;
    m_pArc = new VLOKernelLineData;
}

void VLOConvexMirror::modifyKernelObjects()
{
    VLOKernelLineData l(this, 1, m_dRefRatio, VLOPoint(m_point1),
                        m_dRadius, m_dAngle1, m_dAngle2, KLT_ARC_MIRROR2);
    VLOKernel::modifyLine(*m_pArc, l);
    *m_pArc = l;
    VLOKernel::commit();
}

void VLOConvexMirror::addKernelObjects()
{
    VLOKernelLineData l(this, 1, m_dRefRatio, VLOPoint(m_point1),
                        m_dRadius, m_dAngle1, m_dAngle2, KLT_ARC_MIRROR2);
    VLOKernel::addLine(l);
    *m_pArc = l;
    VLOKernel::commit();
}

/* Draws the arc, the centre dot, a hatch stroke every 15 degrees from
 * the arc 6 px inwards, and the dash-dotted axis. */
void VLOConvexMirror::redraw()
{
    double r2 = m_dRadius + 12.0;
    int d = (int)(r2 * 2);
    QRect r(0, 0, d, d);
    QRect arc(0, 0, (int)(m_dRadius * 2), (int)(m_dRadius * 2));
    QPoint c = r.center();
    arc.moveCenter(c);
    QPixmap pix(d, d);
    QPainter p(&pix);
    p.setPen(QPen(m_lineColor, m_iLineWidth));
    p.drawArc(arc.x(), arc.y(), arc.width(), arc.height(),
              (int)(m_dAngle1 * 16), (int)((m_dAngle2 - m_dAngle1) * 16));
    QRect dot(0, 0, 3, 3);
    dot.moveCenter(c);
    p.drawEllipse(dot.x(), dot.y(), dot.width(), dot.height());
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
    if (a2 < a1)
        a1 -= 360.0;
    double end = a2 * (PI / 180);
    int len = (int)(m_dRadius - 6.0);
    for (double a = a1 * (PI / 180); a <= end; a += PI / 12) {
        double cx = c.x(), cy = c.y();
        p.drawLine((int)(cx + m_dRadius * cos(a)), (int)(cy - m_dRadius * sin(a)),
                   (int)(cx + len * cos(a)), (int)(cy - len * sin(a)));
    }
    p.setPen(QPen(m_lineColor, 1, Qt::DashDotLine));
    double a = (m_dAngle2 + m_dAngle1) / 2 * (PI / 180);
    int cx = c.x(), cy = c.y();
    int x = (int)(cx + r2 * cos(a));
    int y = (int)(cy - r2 * sin(a));
    p.drawLine(x, y, cx * 2 - x, cy * 2 - y);
    p.end();
    *m_pImage = pix;
    m_pImage->setAlphaBuffer(true);
    m_rect = r;
    m_rect.moveCenter(m_point1);
    VLOBallMirror::redraw();
}
