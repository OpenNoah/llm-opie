/* vlolinesegment.cpp -- VLOLineSegment, the 普通线段 utensil (vendor TU
 * 0x4D8DC0..0x4D9FB0, static initialiser 0x4D9824). See
 * vlolinesegment.h. Functions are in the vendor's address order;
 * saveDataToStringList.. are emitted after the initialiser.
 *
 * Verification: checked against the disassembly only. */

#include "vlolinesegment.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <stdlib.h>
#include <math.h>

int VLOLineSegment::s_iNum = 0;                 /* 0x5d7760 */
static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

int VLOLineSegment::getRealXuLineFlag()
{
    return m_iRealXuLine;
}

void VLOLineSegment::setRealXuLineFlag(int f)
{
    m_iRealXuLine = f;
}

void VLOLineSegment::drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2)
{
    VLOIdealMirror::drawReadyGraph(p, p1, p2);
}

VLOLineSegment::~VLOLineSegment()
{
    s_iNum--;
}

VLOLineSegment::VLOLineSegment()
    : VLOIdealMirror(UT_LINE_SEGMENT)
{
    s_iNum++;
    m_iRealXuLine = 0;
}

void VLOLineSegment::redraw()
{
    QPoint c((m_point1.x() + m_point2.x()) / 2, (m_point1.y() + m_point2.y()) / 2);
    int h = (int)sqrt(((double)m_point1.x() - (double)c.x()) * ((double)m_point1.x() - (double)c.x())
                      + ((double)m_point1.y() - (double)c.y()) * ((double)m_point1.y() - (double)c.y()));
    int n = h < 2 ? 2 : h;
    QPixmap pix(n * 2, n * 2);
    QPainter p(&pix);
    if (m_iRealXuLine == 0)
        p.setPen(QPen(m_lineColor, m_iLineWidth, Qt::SolidLine));
    else if (m_iRealXuLine == 1)
        p.setPen(QPen(m_lineColor, m_iLineWidth, Qt::DashLine));
    double a = vloAngle(m_point1.x(), m_point1.y(), m_point2.x(), m_point2.y());
    p.translate(n, n);
    p.rotate(270.0 - a);
    p.drawLine(0, -h, 0, h);
    p.end();
    *m_pImage = pix;
    m_pImage->setAlphaBuffer(true);
    m_rect.setRect(0, 0, n * 2, n * 2);
    m_rect.moveCenter(c);
    int len = h * 2;
    m_iHitLen = (int)(sqrt((double)(len * len + 4)) + 2.0);
}

void VLOLineSegment::readDataFromStringList(QStringList& list, int& n)
{
    VLOUtensil::readDataFromStringList(list, n);
    m_iRealXuLine = list[n++].toInt();
}

void VLOLineSegment::saveDataToStringList(QStringList& list)
{
    VLOUtensil::saveDataToStringList(list);
    list.append(QString::number(m_iRealXuLine));
}

void VLOLineSegment::saveDataToImageList(QValueList<QImage>&)
{
}

void VLOLineSegment::readDataFromImageList(QValueList<QImage>&, int&)
{
}
