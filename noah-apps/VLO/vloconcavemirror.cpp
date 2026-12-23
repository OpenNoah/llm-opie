/* vloconcavemirror.cpp -- VLOConcaveMirror, the 凹面镜 utensil (vendor TU
 * 0x4D47C0..0x4D5A70, static initialiser 0x4D4EB0). See
 * vloconcavemirror.h. Functions are in the vendor's address order;
 * redraw is emitted after the initialiser.
 *
 * Verification: checked against the disassembly only. */

#include "vloconcavemirror.h"
#include "vlokernel.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <stdlib.h>
#include <math.h>

int VLOConcaveMirror::s_iNum = 0;                /* 0x5d7720 */
static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void VLOConcaveMirror::deleteKernelObjects()
{
    VLOKernel::delLines(this);
    VLOKernel::commit();
}

void VLOConcaveMirror::drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2)
{
    VLOBallMirror::drawReadyGraph(p, p1, p2);
}

VLOConcaveMirror::~VLOConcaveMirror()
{
    s_iNum--;
    deleteKernelObjects();
    if (m_pArc) {
        delete m_pArc;
        m_pArc = 0;
    }
}

VLOConcaveMirror::VLOConcaveMirror()
    : VLOBallMirror(UT_CONCAVE_MIRROR)
{
    s_iNum++;
    m_pArc = new VLOKernelLineData;
}

void VLOConcaveMirror::modifyKernelObjects()
{
    VLOKernelLineData l(this, 1, m_dRefRatio, VLOPoint(m_point1),
                        m_dRadius, m_dAngle1, m_dAngle2, KLT_ARC_MIRROR3);
    VLOKernel::modifyLine(*m_pArc, l);
    *m_pArc = l;
    VLOKernel::commit();
}

void VLOConcaveMirror::addKernelObjects()
{
    VLOKernelLineData l(this, 1, m_dRefRatio, VLOPoint(m_point1),
                        m_dRadius, m_dAngle1, m_dAngle2, KLT_ARC_MIRROR3);
    VLOKernel::addLine(l);
    *m_pArc = l;
    VLOKernel::commit();
}

/* Draws the arc, the centre dot, a hatch stroke every 15 degrees from
 * the arc 6 px outwards, and the dash-dotted axis. */
void VLOConcaveMirror::redraw()
{
    int n = (int)(m_dRadius + 18.0);
    int d = n * 2;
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
    int len = (int)(m_dRadius + 6.0);
    for (double a = a1 * (PI / 180); a <= end; a += PI / 12) {
        double cx = c.x(), cy = c.y();
        p.drawLine((int)(cx + m_dRadius * cos(a)), (int)(cy - m_dRadius * sin(a)),
                   (int)(cx + len * cos(a)), (int)(cy - len * sin(a)));
    }
    p.setPen(QPen(m_lineColor, 1, Qt::DashDotLine));
    double a = (m_dAngle2 + m_dAngle1) / 2 * (PI / 180);
    int cx = c.x(), cy = c.y();
    int x = (int)(cx + n * cos(a));
    int y = (int)(cy - n * sin(a));
    p.drawLine(x, y, cx * 2 - x, cy * 2 - y);
    p.end();
    *m_pImage = pix;
    m_pImage->setAlphaBuffer(true);
    m_rect = r;
    m_rect.moveCenter(m_point1);
    VLOBallMirror::redraw();
}
