/* vloray.cpp -- VLORay, the 光线 utensil (vendor TU 0x4D9FB0..0x4DB380,
 * static initialiser 0x4DA758). See vloray.h. Functions are in the
 * vendor's address order; redraw and modifyKernelObjects are emitted
 * after the initialiser.
 *
 * The light sources do not call VLOKernel::commit() themselves (the
 * canvas does).
 *
 * Verification: checked against the disassembly only. */

#include "vloray.h"
#include "vlokernel.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <stdlib.h>
#include <math.h>

int VLORay::s_iNum = 0;                         /* 0x5d7770 */
static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void VLORay::deleteKernelObjects()
{
    VLOKernel::delLights(this);
}

void VLORay::drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2)
{
    VLOIdealMirror::drawReadyGraph(p, p1, p2);
}

VLORay::~VLORay()
{
    s_iNum--;
    deleteKernelObjects();
    if (m_pLight) {
        delete m_pLight;
        m_pLight = 0;
    }
}

VLORay::VLORay()
    : VLOIdealMirror(UT_RAY)
{
    s_iNum++;
    m_pLight = new VLOKernelLightData;
}

void VLORay::addKernelObjects()
{
    double a = vloAngle(m_point1.x(), m_point1.y(), m_point2.x(), m_point2.y());
    VLOKernelLightData d(this, 1, m_dRefRatioMul, VLOPoint(m_point2.x(), m_point2.y()), a,
                         VLOPoint(m_point1.x(), m_point1.y()));
    VLOKernel::addLight(d);
    *m_pLight = d;
}

/* An arrow from m_point1 to m_point2, upright and rotated. */
void VLORay::redraw()
{
    QPoint c((m_point1.x() + m_point2.x()) / 2, (m_point1.y() + m_point2.y()) / 2);
    int h = (int)sqrt(((double)m_point1.x() - (double)c.x()) * ((double)m_point1.x() - (double)c.x())
                      + ((double)m_point1.y() - (double)c.y()) * ((double)m_point1.y() - (double)c.y()));
    int n = h < 3 ? 3 : h;
    QPixmap pix(n * 2, n * 2);
    QPainter p(&pix);
    p.setPen(QPen(m_lineColor, m_iLineWidth));
    double a = vloAngle(m_point1.x(), m_point1.y(), m_point2.x(), m_point2.y());
    p.translate(n, n);
    p.rotate(270.0 - a);
    p.drawLine(0, -h, 0, h);
    p.drawLine(0, h, -3, h - 6);
    p.drawLine(0, h, 3, h - 6);
    p.end();
    *m_pImage = pix;
    m_pImage->setAlphaBuffer(true);
    m_rect.setRect(0, 0, n * 2, n * 2);
    m_rect.moveCenter(c);
    int len = h * 2;
    m_iHitLen = (int)(sqrt((double)(len * len + 9)) + 3.0);
}

void VLORay::modifyKernelObjects()
{
    double a = vloAngle(m_point1.x(), m_point1.y(), m_point2.x(), m_point2.y());
    VLOKernelLightData d(this, 1, m_dRefRatioMul, VLOPoint(m_point2.x(), m_point2.y()), a,
                         VLOPoint(m_point1.x(), m_point1.y()));
    VLOKernel::modifyLight(*m_pLight, d);
    *m_pLight = d;
}
