/* vlorealconcave.cpp -- VLORealConcave, the 真实凹透镜 utensil (vendor
 * TU 0x4CEA70..0x4D10B0, static initialiser 0x4CFCAC). See
 * vlorealconcave.h. Functions are in the vendor's address order;
 * containsPoint.. are emitted after the initialiser.
 *
 * Verification: checked against the disassembly only. */

#include "vlorealconcave.h"
#include "vlokernel.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <qpointarray.h>
#include <stdlib.h>
#include <math.h>

int VLORealConcave::s_iNum = 0;                 /* 0x5d76e0 */
static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void VLORealConcave::deleteKernelObjects()
{
    VLOKernel::delLines(this);
    VLOKernel::commit();
}

void VLORealConcave::drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2)
{
    VLOBallMirror::drawReadyGraph(p, p1, p2);
}

VLORealConcave::~VLORealConcave()
{
    s_iNum--;
    deleteKernelObjects();
    if (m_pArc) {
        delete m_pArc;
        m_pArc = 0;
    }
    if (m_pLine[0]) {
        delete m_pLine[0];
        m_pLine[0] = 0;
    }
    if (m_pLine[1]) {
        delete m_pLine[1];
        m_pLine[1] = 0;
    }
    if (m_pLine[2]) {
        delete m_pLine[2];
        m_pLine[2] = 0;
    }
}

void VLORealConcave::modifyKernelObjects()
{
    VLOKernelLineData l1(this, 1, m_dRefRatio, VLOPoint(m_ptEnd1.x(), m_ptEnd1.y()),
                         VLOPoint(m_ptCorner1.x(), m_ptCorner1.y()), KLT_REFRACT, 0);
    VLOKernelLineData l2(this, 2, m_dRefRatio, VLOPoint(m_ptCorner1.x(), m_ptCorner1.y()),
                         VLOPoint(m_ptCorner2.x(), m_ptCorner2.y()), KLT_REFRACT, 0);
    VLOKernelLineData l3(this, 3, m_dRefRatio, VLOPoint(m_ptEnd2.x(), m_ptEnd2.y()),
                         VLOPoint(m_ptCorner2.x(), m_ptCorner2.y()), KLT_REFRACT, 0);
    VLOKernel::modifyLine(*m_pLine[0], l1);
    VLOKernel::modifyLine(*m_pLine[1], l2);
    VLOKernel::modifyLine(*m_pLine[2], l3);
    *m_pLine[0] = l1;
    *m_pLine[1] = l2;
    *m_pLine[2] = l3;
    VLOKernelLineData l4(this, 4, m_dRefRatio, VLOPoint(m_point1.x(), m_point1.y()),
                         m_dRadius, m_dAngle1, m_dAngle2, KLT_ARC_REFRACT);
    VLOKernel::modifyLine(*m_pArc, l4);
    *m_pArc = l4;
    VLOKernel::commit();
}

void VLORealConcave::addKernelObjects()
{
    VLOKernelLineData l1(this, 1, m_dRefRatio, VLOPoint(m_ptEnd1.x(), m_ptEnd1.y()),
                         VLOPoint(m_ptCorner1.x(), m_ptCorner1.y()), KLT_REFRACT, 0);
    VLOKernelLineData l2(this, 2, m_dRefRatio, VLOPoint(m_ptCorner1.x(), m_ptCorner1.y()),
                         VLOPoint(m_ptCorner2.x(), m_ptCorner2.y()), KLT_REFRACT, 0);
    VLOKernelLineData l3(this, 3, m_dRefRatio, VLOPoint(m_ptEnd2.x(), m_ptEnd2.y()),
                         VLOPoint(m_ptCorner2.x(), m_ptCorner2.y()), KLT_REFRACT, 0);
    VLOKernel::addLine(l1);
    VLOKernel::addLine(l2);
    VLOKernel::addLine(l3);
    *m_pLine[0] = l1;
    *m_pLine[1] = l2;
    *m_pLine[2] = l3;
    VLOKernelLineData l4(this, 4, m_dRefRatio, VLOPoint(m_point1.x(), m_point1.y()),
                         m_dRadius, m_dAngle1, m_dAngle2, KLT_ARC_REFRACT);
    VLOKernel::addLine(l4);
    *m_pArc = l4;
    VLOKernel::commit();
}

VLORealConcave::VLORealConcave()
    : VLOBallMirror(UT_REAL_CONCAVE)
{
    s_iNum++;
    m_pArc = new VLOKernelLineData;
    m_pLine[0] = new VLOKernelLineData;
    m_pLine[1] = new VLOKernelLineData;
    m_pLine[2] = new VLOKernelLineData;
}

void VLORealConcave::positionChanged(int dx, int dy)
{
    m_ptCorner1 += QPoint(dx, dy);
    m_ptCorner2 += QPoint(dx, dy);
    VLOBallMirror::positionChanged(dx, dy);
}

void VLORealConcave::readDataFromStringList(QStringList& list, int& n)
{
    VLOUtensil::readDataFromStringList(list, n);
    m_iThick = list[n++].toInt();
}

/* The hollow (the circular segment) and the polygon both count. */
bool VLORealConcave::containsPoint(int x, int y) const
{
    if (VLOBallMirror::containsPoint(x, y))
        return true;
    QPointArray pa(4);
    pa[0] = m_ptEnd2;
    pa[1] = m_ptEnd1;
    pa[2] = m_ptCorner1;
    pa[3] = m_ptCorner2;
    return PtInRegion(pa, x, y);
}

void VLORealConcave::saveDataToStringList(QStringList& list)
{
    VLOUtensil::saveDataToStringList(list);
    list.append(QString::number(m_iThick));
}

/* Draws the arc, the polygon end1-corner1-corner2-end2, the centre dot
 * and the dash-dotted axis into a square of side 2n (n = the distance
 * from the centre to a corner), then places the corners on the
 * canvas. */
void VLORealConcave::redraw()
{
    double half = (m_dAngle2 - m_dAngle1) * PI / 180 / 2;
    double mid = (m_dAngle1 + m_dAngle2) / 2;
    double dist = m_dRadius + m_iThick;
    double halfChord = sin(half) * m_dRadius;
    int n = (int)sqrt(dist * dist + halfChord * halfChord);
    QRect r(0, 0, n * 2, n * 2);
    QPoint c = r.center();
    QRect arc(0, 0, (int)(m_dRadius * 2), (int)(m_dRadius * 2));
    arc.moveCenter(c);
    QPixmap pix(n * 2, n * 2);
    QPainter p(&pix);
    p.setPen(QPen(m_lineColor, m_iLineWidth));
    p.drawArc(arc.x(), arc.y(), arc.width(), arc.height(),
              (int)(m_dAngle1 * 16), (int)((m_dAngle2 - m_dAngle1) * 16));
    double a1 = m_dAngle1 * (PI / 180);
    double a2 = m_dAngle2 * (PI / 180);
    int x2 = (int)(c.x() + m_dRadius * cos(a2));
    int y2 = (int)(c.y() - m_dRadius * sin(a2));
    double delta = atan(halfChord / dist) * 180 / PI;
    double b = (mid - delta) * (PI / 180);
    double e = (mid + delta) * (PI / 180);
    int bx = (int)(c.x() + n * cos(b));
    int by = (int)(c.y() - n * sin(b));
    int ex = (int)(c.x() + n * cos(e));
    int ey = (int)(c.y() - n * sin(e));
    int x1 = (int)(c.x() + m_dRadius * cos(a1));
    int y1 = (int)(c.y() - m_dRadius * sin(a1));
    p.moveTo(x1, y1);
    p.lineTo(bx, by);
    p.lineTo(ex, ey);
    p.lineTo(x2, y2);
    QRect dot(0, 0, 3, 3);
    dot.moveCenter(c);
    p.drawEllipse(dot.x(), dot.y(), dot.width(), dot.height());
    p.setPen(QPen(m_lineColor, 1, Qt::DashDotLine));
    double a = (m_dAngle2 + m_dAngle1) / 2 * (PI / 180);
    int x = (int)(c.x() + n * cos(a));
    int y = (int)(c.y() - n * sin(a));
    p.drawLine(x, y, c.x() * 2 - x, c.y() * 2 - y);
    p.end();
    *m_pImage = pix;
    m_pImage->setAlphaBuffer(true);
    m_rect = r;
    m_rect.moveCenter(m_point1);
    int ox = m_point1.x() - n;
    int oy = m_point1.y() - n;
    m_ptCorner1 = QPoint(bx + ox, by + oy);
    m_ptCorner2 = QPoint(ex + ox, ey + oy);
    VLOBallMirror::redraw();
}
