/* vlorealconvex.cpp -- VLORealConvex, the 真实凸透镜 utensil (vendor TU
 * 0x4CD750..0x4CEA70, static initialiser 0x4CE100). See
 * vlorealconvex.h. Functions are in the vendor's address order;
 * redraw is emitted after the initialiser.
 *
 * Verification: checked against the disassembly only. */

#include "vlorealconvex.h"
#include "vlokernel.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <stdlib.h>
#include <math.h>

int VLORealConvex::s_iNum = 0;                  /* 0x5d76d0 */
static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void VLORealConvex::deleteKernelObjects()
{
    VLOKernel::delLines(this);
    VLOKernel::commit();
}

void VLORealConvex::drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2)
{
    VLOBallMirror::drawReadyGraph(p, p1, p2);
}

VLORealConvex::~VLORealConvex()
{
    s_iNum--;
    deleteKernelObjects();
    if (m_pArc) {
        delete m_pArc;
        m_pArc = 0;
    }
    if (m_pChord) {
        delete m_pChord;
        m_pChord = 0;
    }
}

void VLORealConvex::modifyKernelObjects()
{
    VLOKernelLineData l1(this, 1, m_dRefRatio, VLOPoint(m_ptEnd1.x(), m_ptEnd1.y()),
                         VLOPoint(m_ptEnd2.x(), m_ptEnd2.y()), KLT_REFRACT, 0);
    VLOKernel::modifyLine(*m_pChord, l1);
    *m_pChord = l1;
    VLOKernelLineData l2(this, 2, m_dRefRatio, VLOPoint(m_point1.x(), m_point1.y()),
                         m_dRadius, m_dAngle1, m_dAngle2, KLT_ARC_REFRACT);
    VLOKernel::modifyLine(*m_pArc, l2);
    *m_pArc = l2;
    VLOKernel::commit();
}

void VLORealConvex::addKernelObjects()
{
    VLOKernelLineData l1(this, 1, m_dRefRatio, VLOPoint(m_ptEnd1.x(), m_ptEnd1.y()),
                         VLOPoint(m_ptEnd2.x(), m_ptEnd2.y()), KLT_REFRACT, 0);
    VLOKernel::addLine(l1);
    *m_pChord = l1;
    VLOKernelLineData l2(this, 2, m_dRefRatio, VLOPoint(m_point1.x(), m_point1.y()),
                         m_dRadius, m_dAngle1, m_dAngle2, KLT_ARC_REFRACT);
    VLOKernel::addLine(l2);
    *m_pArc = l2;
    VLOKernel::commit();
}

VLORealConvex::VLORealConvex()
    : VLOBallMirror(UT_REAL_CONVEX)
{
    s_iNum++;
    m_pArc = new VLOKernelLineData;
    m_pChord = new VLOKernelLineData;
}

/* Draws the arc, its chord, the centre dot and the dash-dotted axis
 * into a square of the circle's diameter.
 *
 * Vendor bug kept: a lens placed by a tap (no drag) has radius 0, so
 * the pixmap is 0x0; painting it and then copying it into m_pImage
 * crashes the vendor app (SIGSEGV). Notes 44 describe it. */
void VLORealConvex::redraw()
{
    int d = (int)(m_dRadius * 2);
    QRect r(0, 0, d, d);
    QPixmap pix(d, d);
    QPainter p(&pix);
    p.setPen(QPen(m_lineColor, m_iLineWidth));
    p.drawArc(0, 0, r.width(), r.height(),
              (int)(m_dAngle1 * 16), (int)((m_dAngle2 - m_dAngle1) * 16));
    QPoint c = r.center();
    double a1 = m_dAngle1 * (PI / 180);
    double a2 = m_dAngle2 * (PI / 180);
    p.drawLine((int)(c.x() + m_dRadius * cos(a1)), (int)(c.y() - m_dRadius * sin(a1)),
               (int)(c.x() + m_dRadius * cos(a2)), (int)(c.y() - m_dRadius * sin(a2)));
    QRect dot(0, 0, 3, 3);
    dot.moveCenter(c);
    p.drawEllipse(dot.x(), dot.y(), dot.width(), dot.height());
    p.setPen(QPen(m_lineColor, 1, Qt::DashDotLine));
    double a = (m_dAngle2 + m_dAngle1) / 2 * (PI / 180);
    int x = (int)(c.x() + m_dRadius * cos(a));
    int y = (int)(c.y() - m_dRadius * sin(a));
    p.drawLine(x, y, c.x() * 2 - x, c.y() * 2 - y);
    p.end();
    *m_pImage = pix;
    m_pImage->setAlphaBuffer(true);
    m_rect = r;
    m_rect.moveCenter(m_point1);
    VLOBallMirror::redraw();
}
