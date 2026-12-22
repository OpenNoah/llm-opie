/* vlotrimedium.cpp -- VLOTriMedium, the 三角介质 utensil (vendor TU
 * 0x4CBB20..0x4CD750, static initialiser 0x4CD26C). See
 * vlotrimedium.h. Functions are in the vendor's address order;
 * containsPoint is emitted after the initialiser.
 *
 * Verification: checked against the disassembly only. */

#include "vlotrimedium.h"
#include "vlokernel.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <qpointarray.h>
#include <stdlib.h>

int VLOTriMedium::s_iNum = 0;                   /* 0x5d76c0 */
static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

QPoint VLOTriMedium::getSomePoint(int i)
{
    QPoint pt;
    switch (i) {
    case 1: pt = m_point1; break;
    case 2: pt = m_point2; break;
    case 3: pt = m_point3; break;
    }
    return pt;
}

void VLOTriMedium::deleteKernelObjects()
{
    VLOKernel::delLines(this);
    VLOKernel::commit();
}

void VLOTriMedium::drawControlPoints(QPainter& p)
{
    int len = CONTROL_RECT_SIDE_LEN;
    drawControlSquare(p, m_point1, m_iSelectPart == 1, len);
    drawControlSquare(p, m_point2, m_iSelectPart == 2, len);
    drawControlSquare(p, m_point3, m_iSelectPart == 3, len);
}

void VLOTriMedium::init()
{
    m_line[0] = new VLOKernelLineData;
    m_line[1] = new VLOKernelLineData;
    m_line[2] = new VLOKernelLineData;
}

VLOTriMedium::~VLOTriMedium()
{
    s_iNum--;
    deleteKernelObjects();
    if (m_line[0]) {
        delete m_line[0];
        m_line[0] = 0;
    }
    if (m_line[1]) {
        delete m_line[1];
        m_line[1] = 0;
    }
    if (m_line[2]) {
        delete m_line[2];
        m_line[2] = 0;
    }
}

VLOTriMedium::VLOTriMedium()
    : VLOUtensil(UT_TRI_MEDIUM)
{
    s_iNum++;
    init();
}

VLOTriMedium::VLOTriMedium(const QPoint& p1, const QPoint& p2, const QPoint& p3)
    : VLOUtensil(UT_TRI_MEDIUM)
{
    s_iNum++;
    setPoint1(p1);
    setPoint2(p2);
    setPoint3(p3);
    init();
}

void VLOTriMedium::modifyKernelObjects()
{
    VLOKernelLineData l1(this, 1, m_dRefRatio, VLOPoint(m_point1.x(), m_point1.y()),
                         VLOPoint(m_point2.x(), m_point2.y()), KLT_REFRACT, 0);
    VLOKernelLineData l2(this, 2, m_dRefRatio, VLOPoint(m_point1.x(), m_point1.y()),
                         VLOPoint(m_point3.x(), m_point3.y()), KLT_REFRACT, 0);
    VLOKernelLineData l3(this, 3, m_dRefRatio, VLOPoint(m_point2.x(), m_point2.y()),
                         VLOPoint(m_point3.x(), m_point3.y()), KLT_REFRACT, 0);
    VLOKernel::modifyLine(*m_line[0], l1);
    VLOKernel::modifyLine(*m_line[1], l2);
    VLOKernel::modifyLine(*m_line[2], l3);
    *m_line[0] = l1;
    *m_line[1] = l2;
    *m_line[2] = l3;
    VLOKernel::commit();
}

void VLOTriMedium::addKernelObjects()
{
    VLOKernelLineData l1(this, 1, m_dRefRatio, VLOPoint(m_point1.x(), m_point1.y()),
                         VLOPoint(m_point2.x(), m_point2.y()), KLT_REFRACT, 0);
    VLOKernelLineData l2(this, 2, m_dRefRatio, VLOPoint(m_point1.x(), m_point1.y()),
                         VLOPoint(m_point3.x(), m_point3.y()), KLT_REFRACT, 0);
    VLOKernelLineData l3(this, 3, m_dRefRatio, VLOPoint(m_point2.x(), m_point2.y()),
                         VLOPoint(m_point3.x(), m_point3.y()), KLT_REFRACT, 0);
    VLOKernel::addLine(l1);
    VLOKernel::addLine(l2);
    VLOKernel::addLine(l3);
    *m_line[0] = l1;
    *m_line[1] = l2;
    *m_line[2] = l3;
    VLOKernel::commit();
}

void VLOTriMedium::endMoveSelectedPart(int dx, int dy)
{
    if (m_iSelectPart == 1) {
        m_point1.ry() += dy;
        m_point1.rx() += dx;
    } else if (m_iSelectPart == 2) {
        m_point2.rx() += dx;
        m_point2.ry() += dy;
    } else if (m_iSelectPart == 3) {
        m_point3.rx() += dx;
        m_point3.ry() += dy;
    }
    redraw();
}

QRect VLOTriMedium::tryToMoveSelectedPart(int dx, int dy)
{
    if (m_iSelectPart == 1)
        return controlRect(QPoint(m_point1.x() + dx, m_point1.y() + dy), CONTROL_RECT_SIDE_LEN);
    if (m_iSelectPart == 2)
        return controlRect(QPoint(m_point2.x() + dx, m_point2.y() + dy), CONTROL_RECT_SIDE_LEN);
    if (m_iSelectPart == 3)
        return controlRect(QPoint(m_point3.x() + dx, m_point3.y() + dy), CONTROL_RECT_SIDE_LEN);
    return QRect();
}

int VLOTriMedium::selectPart(int x, int y)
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
    QRect r3 = controlRect(m_point3, len);
    if (x >= r3.left() && x <= r3.right() && y >= r3.top() && y <= r3.bottom()) {
        m_iSelectPart = 3;
        return 1;
    }
    m_iSelectPart = 0;
    return 0;
}

/* The outline shown while the pen drags out a new one: an isosceles
 * triangle with its apex at p1 and p2 as one base corner. */
void VLOTriMedium::drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2)
{
    QPoint p3(p1.x() * 2 - p2.x(), p2.y());
    p.moveTo(p1.x(), p1.y());
    p.lineTo(p2.x(), p2.y());
    p.lineTo(p3.x(), p3.y());
    p.lineTo(p1.x(), p1.y());
}

void VLOTriMedium::redraw()
{
    int left = QMIN(m_point1.x(), QMIN(m_point2.x(), m_point3.x()));
    int top = QMIN(m_point1.y(), QMIN(m_point2.y(), m_point3.y()));
    QPoint p1(m_point1.x() - left, m_point1.y() - top);
    QPoint p2(m_point2.x() - left, m_point2.y() - top);
    QPoint p3(m_point3.x() - left, m_point3.y() - top);
    QRect r(QPoint(left, top),
            QPoint(QMAX(m_point1.x(), QMAX(m_point2.x(), m_point3.x())),
                   QMAX(m_point1.y(), QMAX(m_point2.y(), m_point3.y()))));
    QPixmap pix(QSize(r.width(), r.height()));
    QPainter p(&pix);
    p.setPen(QPen(m_lineColor, m_iLineWidth));
    p.moveTo(p1.x(), p1.y());
    p.lineTo(p2.x(), p2.y());
    p.lineTo(p3.x(), p3.y());
    p.lineTo(p1.x(), p1.y());
    p.end();
    *m_pImage = pix;
    m_pImage->setAlphaBuffer(true);
    m_rect = r;
}

bool VLOTriMedium::containsPoint(int x, int y) const
{
    QPointArray pa(3);
    pa[0] = m_point1;
    pa[1] = m_point2;
    pa[2] = m_point3;
    return PtInRegion(pa, x, y);
}
