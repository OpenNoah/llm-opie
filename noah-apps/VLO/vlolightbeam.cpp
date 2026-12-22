/* vlolightbeam.cpp -- VLOLightBeam, the 平行光 utensil (vendor TU
 * 0x4DB380..0x4DE800, static initialiser 0x4DB4C0). See
 * vlolightbeam.h. Functions are in the vendor's address order;
 * containsPoint.. are emitted after the initialiser.
 *
 * Like VLORay, the kernel calls are not followed by commit().
 *
 * Verification: checked against the disassembly only. */

#include "vlolightbeam.h"
#include "vlokernel.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <stdlib.h>
#include <math.h>

int VLOLightBeam::s_iNum = 0;                   /* 0x5d7780 */
static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

int VLOLightBeam::lightNum() const
{
    return m_pBeam->m_iNum;
}

int VLOLightBeam::lightSpace() const
{
    return m_pBeam->m_iSpace;
}

void VLOLightBeam::setLightNum(int n)
{
    if (n > 0)
        m_pBeam->m_iNum = n;
}

void VLOLightBeam::setLightSpace(int n)
{
    if (n > 0)
        m_pBeam->m_iSpace = n;
}

void VLOLightBeam::deleteKernelObjects()
{
    VLOKernel::delLights(this);
}

void VLOLightBeam::drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2)
{
    VLOIdealMirror::drawReadyGraph(p, p1, p2);
}

/* Moves only the beam's own points; the base does not chain up. */
void VLOLightBeam::positionChanged(int dx, int dy)
{
    m_ptFar1 += QPoint(dx, dy);
    m_ptFar2 += QPoint(dx, dy);
    m_pBeam->m_from.translate(dx, dy);
    m_pBeam->m_start.translate(dx, dy);
}

/* Hit test: the quadrilateral p1, p2, far2, far1. */
bool VLOLightBeam::containsPoint(int x, int y) const
{
    QPointArray pa(4);
    pa[0] = m_point1;
    pa[1] = m_point2;
    pa[2] = m_ptFar2;
    pa[3] = m_ptFar1;
    return PtInRegion(pa, x, y);
}

/* Lays out the rays perpendicular to the segment and draws them as
 * arrows, rotated to the segment's direction, in a pixmap just big
 * enough for the rotated beam. */
void VLOLightBeam::redraw()
{
    m_pBeam->m_from = QPointArray(m_pBeam->m_iNum);
    m_pBeam->m_start = QPointArray(m_pBeam->m_iNum);
    int len = (int)(sqrt(((double)m_point2.x() - (double)m_point1.x()) * ((double)m_point2.x() - (double)m_point1.x())
                         + ((double)m_point2.y() - (double)m_point1.y()) * ((double)m_point2.y() - (double)m_point1.y()))
                    + 1.0);
    int space = m_pBeam->m_iSpace;
    int num = m_pBeam->m_iNum;
    double a = vloAngle(m_point1.x(), m_point1.y(), m_point2.x(), m_point2.y());
    double b1 = (90.0 - a) * PI / 180;
    double b2 = (a - 270.0) * PI / 180;
    double dx = cos(b1) * -space;
    double dy = -space * sin(b1);
    double s = fabs(sin(b2));
    double c = fabs(cos(b2));
    double wide = num * space + 9;
    int x0 = (int)(s * len);
    int t = (int)(s * wide);
    int w = (int)(s * len + c * wide + 2.0);
    int h = (int)(c * len + t);
    int ty, tx;
    if (a < 90.0) {
        tx = w - x0 + 2;
        ty = h;
    } else if (a < 180.0) {
        tx = w + 2;
        ty = h - t;
    } else if (a < 270.0) {
        tx = x0 + 2;
        ty = 0;
    } else {
        tx = 2;
        ty = t;
    }
    QPixmap pix(w, h);
    QPainter p(&pix);
    p.translate(tx, ty);
    p.rotate(270.0 - a);
    p.setPen(QPen(m_lineColor, m_iLineWidth));
    p.drawLine(4, 0, 4, len);
    int x = 4;
    for (int i = 0; i < m_pBeam->m_iNum; i++) {
        x += m_pBeam->m_iSpace;
        p.drawLine(x, 0, x, len);
        p.drawLine(x, len, x - 3, len - 6);
        p.drawLine(x, len, x + 3, len - 6);
        m_pBeam->m_from[i] = QPoint((int)(m_point1.x() + dx * (i + 1)), (int)(m_point1.y() + dy * (i + 1)));
        m_pBeam->m_start[i] = QPoint((int)(m_point2.x() + dx * (i + 1)), (int)(m_point2.y() + dy * (i + 1)));
    }
    p.end();
    *m_pImage = pix;
    m_pImage->setAlphaBuffer(true);
    m_rect.setRect(m_point1.x() - tx, m_point1.y() - ty, w, h);
    m_ptFar1 = QPoint((int)(m_point1.x() + wide * cos(b2)), (int)(m_point1.y() - wide * sin(b2)));
    m_ptFar2 = QPoint((int)(m_point2.x() + wide * cos(b2)), (int)(m_point2.y() - wide * sin(b2)));
    m_iHitLen = 0;
    m_pBeam->m_dAngle = a;
}

void VLOLightBeam::readDataFromStringList(QStringList& list, int& n)
{
    VLOUtensil::readDataFromStringList(list, n);
    m_pBeam->m_iNum = list[n++].toInt();
    m_pBeam->m_iSpace = list[n++].toInt();
}

void VLOLightBeam::saveDataToStringList(QStringList& list)
{
    VLOUtensil::saveDataToStringList(list);
    list.append(QString::number(m_pBeam->m_iNum));
    list.append(QString::number(m_pBeam->m_iSpace));
}

void VLOLightBeam::addKernelObjects()
{
    for (int i = 0; i < m_pBeam->m_iNum; i++) {
        VLOKernelLightData d(this, i + 1, m_dRefRatioMul, VLOPoint(m_pBeam->m_start[i]), m_pBeam->m_dAngle,
                             VLOPoint(m_pBeam->m_from[i]));
        VLOKernel::addLight(d);
    }
    *m_pOld = *m_pBeam;
    m_ptOld2 = m_point2;
    m_dOldRatioMul = m_dRefRatioMul;
}

/* If the direction, m_point2, the spacing or the index changed, all
 * rays are replaced; otherwise only the rays added or removed by a
 * change of count. (The rays left in place keep their old start
 * points; vendor behaviour.) */
void VLOLightBeam::modifyKernelObjects()
{
    if (vloSign(m_pOld->m_dAngle - m_pBeam->m_dAngle) != 0
        || m_ptOld2 != m_point2
        || m_pOld->m_iSpace != m_pBeam->m_iSpace
        || vloSign(m_dOldRatioMul - m_dRefRatioMul) != 0) {
        deleteKernelObjects();
        addKernelObjects();
        return;
    }
    if (m_pBeam->m_iNum < m_pOld->m_iNum) {
        for (int i = m_pBeam->m_iNum; i < m_pOld->m_iNum; i++) {
            VLOKernelLightData d(this, i + 1, m_dOldRatioMul, VLOPoint(m_pOld->m_start[i]), m_pOld->m_dAngle,
                                 VLOPoint(m_pOld->m_from[i]));
            VLOKernel::delLight(d);
        }
    } else if (m_pOld->m_iNum < m_pBeam->m_iNum) {
        for (int i = m_pOld->m_iNum; i < m_pBeam->m_iNum; i++) {
            VLOKernelLightData d(this, i + 1, m_dRefRatioMul, VLOPoint(m_pBeam->m_start[i]), m_pBeam->m_dAngle,
                                 VLOPoint(m_pBeam->m_from[i]));
            VLOKernel::addLight(d);
        }
    }
    *m_pOld = *m_pBeam;
    m_ptOld2 = m_point2;
}

VLOLightBeam::VLOLightBeam()
    : VLOIdealMirror(UT_LIGHT_BEAM)
{
    s_iNum++;
    m_pBeam = new VLOBeamInfo;
    m_pOld = new VLOBeamInfo;
    m_dOldRatioMul = 1.0;
}

VLOLightBeam::~VLOLightBeam()
{
    s_iNum--;
    deleteKernelObjects();
    if (m_pBeam) {
        delete m_pBeam;
        m_pBeam = 0;
    }
    if (m_pOld) {
        delete m_pOld;
        m_pOld = 0;
    }
}
