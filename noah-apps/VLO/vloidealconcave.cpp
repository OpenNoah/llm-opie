/* vloidealconcave.cpp -- VLOIdealConcave, the 理想凹透镜 utensil (vendor
 * TU 0x4D22E0..0x4D3510, static initialiser 0x4D3214). See
 * vloidealconcave.h. Functions are in the vendor's address order.
 *
 * Verification: checked against the disassembly only. */

#include "vloidealconcave.h"
#include "vlokernel.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <stdlib.h>
#include <math.h>

int VLOIdealConcave::s_iNum = 0;                 /* 0x5d7700 */
static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void VLOIdealConcave::deleteKernelObjects()
{
    VLOKernel::delLines(this);
    VLOKernel::commit();
}

void VLOIdealConcave::drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2)
{
    VLOIdealMirror::drawReadyGraph(p, p1, p2);
}

VLOIdealConcave::~VLOIdealConcave()
{
    s_iNum--;
    deleteKernelObjects();
    if (m_pLine) {
        delete m_pLine;
        m_pLine = 0;
    }
}

VLOIdealConcave::VLOIdealConcave()
    : VLOIdealMirror(UT_IDEAL_CONCAVE)
{
    s_iNum++;
    m_pLine = new VLOKernelLineData;
}

void VLOIdealConcave::modifyKernelObjects()
{
    VLOKernelLineData l(this, 1, m_dRefRatio, VLOPoint(m_point1.x(), m_point1.y()),
                        VLOPoint(m_point2.x(), m_point2.y()), KLT_IDEAL_CONCAVE, m_dFoci);
    VLOKernel::modifyLine(*m_pLine, l);
    *m_pLine = l;
    VLOKernel::commit();
}

void VLOIdealConcave::addKernelObjects()
{
    VLOKernelLineData l(this, 1, m_dRefRatio, VLOPoint(m_point1.x(), m_point1.y()),
                        VLOPoint(m_point2.x(), m_point2.y()), KLT_IDEAL_CONCAVE, m_dFoci);
    VLOKernel::addLine(l);
    *m_pLine = l;
    VLOKernel::commit();
}

/* As VLOIdealConvex::redraw, with the arrow heads pointing inwards
 * (beyond the ends, hence the 6 px of room) and smaller foci. */
void VLOIdealConcave::redraw()
{
    QPoint c((m_point1.x() + m_point2.x()) / 2, (m_point1.y() + m_point2.y()) / 2);
    int h = (int)sqrt(((double)m_point1.x() - (double)c.x()) * ((double)m_point1.x() - (double)c.x())
                      + ((double)m_point1.y() - (double)c.y()) * ((double)m_point1.y() - (double)c.y()));
    int f2 = (int)(m_dFoci * 2);
    int n = f2 < h + 6 ? h + 6 : f2;
    QPixmap pix(n * 2, n * 2);
    QPainter p(&pix);
    p.setPen(QPen(m_lineColor, m_iLineWidth));
    double a = vloAngle(m_point1.x(), m_point1.y(), m_point2.x(), m_point2.y());
    p.translate(n, n);
    p.rotate(270.0 - a);
    p.drawLine(0, -h, 0, h);
    p.drawLine(0, -h, -3, -h - 6);
    p.drawLine(0, -h, 3, -h - 6);
    p.drawLine(0, h, -3, h + 6);
    p.drawLine(0, h, 3, h + 6);
    QRect dot(0, 0, 3, 3);
    dot.moveCenter(QPoint((int)-m_dFoci, 0));
    p.drawEllipse(dot.x(), dot.y(), dot.width(), dot.height());
    dot.moveCenter(QPoint((int)m_dFoci, 0));
    p.drawEllipse(dot.x(), dot.y(), dot.width(), dot.height());
    p.setPen(QPen(m_lineColor, 1, Qt::DashDotLine));
    p.drawLine(-f2, 0, f2, 0);
    p.end();
    *m_pImage = pix;
    m_pImage->setAlphaBuffer(true);
    m_rect.setRect(0, 0, n * 2, n * 2);
    m_rect.moveCenter(c);
    int len = h * 2;
    m_iHitLen = (int)(sqrt((double)(len * len + 9)) + 3.0);
}
