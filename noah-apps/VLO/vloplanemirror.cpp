/* vloplanemirror.cpp -- VLOPlaneMirror, the 平面镜 utensil (vendor TU
 * 0x4D5A70..0x4D6A60, static initialiser 0x4D6760). See
 * vloplanemirror.h. Functions are in the vendor's address order.
 *
 * Verification: checked against the disassembly only. */

#include "vloplanemirror.h"
#include "vlokernel.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <stdlib.h>
#include <math.h>

int VLOPlaneMirror::s_iNum = 0;                 /* 0x5d7730 */
static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void VLOPlaneMirror::deleteKernelObjects()
{
    VLOKernel::delLines(this);
    VLOKernel::commit();
}

void VLOPlaneMirror::drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2)
{
    VLOIdealMirror::drawReadyGraph(p, p1, p2);
}

VLOPlaneMirror::~VLOPlaneMirror()
{
    s_iNum--;
    deleteKernelObjects();
    if (m_pLine) {
        delete m_pLine;
        m_pLine = 0;
    }
}

VLOPlaneMirror::VLOPlaneMirror()
    : VLOIdealMirror(UT_PLANE_MIRROR)
{
    s_iNum++;
    m_pLine = new VLOKernelLineData;
}

void VLOPlaneMirror::modifyKernelObjects()
{
    VLOKernelLineData l(this, 1, m_dRefRatio, VLOPoint(m_point1.x(), m_point1.y()),
                        VLOPoint(m_point2.x(), m_point2.y()), KLT_REFLECT, 0);
    VLOKernel::modifyLine(*m_pLine, l);
    *m_pLine = l;
    VLOKernel::commit();
}

void VLOPlaneMirror::addKernelObjects()
{
    VLOKernelLineData l(this, 1, m_dRefRatio, VLOPoint(m_point1.x(), m_point1.y()),
                        VLOPoint(m_point2.x(), m_point2.y()), KLT_REFLECT, 0);
    VLOKernel::addLine(l);
    *m_pLine = l;
    VLOKernel::commit();
}

/* Draws the mirror upright about the centre of its square, rotated to
 * the segment's direction, with a hatch stroke every 10 px. */
void VLOPlaneMirror::redraw()
{
    QPoint c((m_point1.x() + m_point2.x()) / 2, (m_point1.y() + m_point2.y()) / 2);
    int h = (int)sqrt(((double)m_point1.x() - (double)c.x()) * ((double)m_point1.x() - (double)c.x())
                      + ((double)m_point1.y() - (double)c.y()) * ((double)m_point1.y() - (double)c.y()));
    int n = h < 8 ? 8 : h;
    QPixmap pix(n * 2, n * 2);
    QPainter p(&pix);
    p.setPen(QPen(m_lineColor, m_iLineWidth));
    double a = vloAngle(m_point1.x(), m_point1.y(), m_point2.x(), m_point2.y());
    p.translate(n, n);
    p.rotate(270.0 - a);
    p.drawLine(0, -h, 0, h);
    for (int y = -h; y <= h; y += 10)
        p.drawLine(0, y, 8, y - 4);
    p.end();
    *m_pImage = pix;
    m_pImage->setAlphaBuffer(true);
    m_rect.setRect(0, 0, n * 2, n * 2);
    m_rect.moveCenter(c);
    int len = h * 2;
    m_iHitLen = (int)(sqrt((double)(len * len + 64)) + 8.0);
}
