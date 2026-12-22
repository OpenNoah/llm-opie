/* vlosqumedium.cpp -- VLOSquMedium, the 方形介质 utensil (vendor TU
 * 0x4C9D80..0x4CBB20, static initialiser 0x4CB824). See
 * vlosqumedium.h. Functions are in the vendor's address order.
 *
 * Verification: checked against the disassembly only. */

#include "vlosqumedium.h"
#include "vlokernel.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <stdlib.h>

int VLOSquMedium::s_iNum = 0;                   /* 0x5d76b0 */
static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

bool VLOSquMedium::containsPoint(int x, int y) const
{
    return x >= m_rect.left() && x <= m_rect.right()
        && y >= m_rect.top() && y <= m_rect.bottom();
}

void VLOSquMedium::deleteKernelObjects()
{
    VLOKernel::delLines(this);
    VLOKernel::commit();
}

void VLOSquMedium::drawControlPoints(QPainter& p)
{
    int len = CONTROL_RECT_SIDE_LEN;
    drawControlSquare(p, m_rect.topLeft(), m_iSelectPart == 1, len);
    drawControlSquare(p, m_rect.topRight(), m_iSelectPart == 2, len);
    drawControlSquare(p, m_rect.bottomLeft(), m_iSelectPart == 3, len);
    drawControlSquare(p, m_rect.bottomRight(), m_iSelectPart == 4, len);
}

/* The outline shown while the pen drags out a new one. */
void VLOSquMedium::drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2)
{
    QRect r(p1, p2);
    p.drawRect(r.x(), r.y(), r.width(), r.height());
}

/* Normalises the corners, then draws the outline into m_pImage. */
void VLOSquMedium::redraw()
{
    if (m_point2.x() < m_point1.x()) {
        int t = m_point2.x();
        m_point2.setX(m_point1.x());
        m_point1.setX(t);
    }
    if (m_point2.y() < m_point1.y()) {
        int t = m_point2.y();
        m_point2.setY(m_point1.y());
        m_point1.setY(t);
    }
    QRect r(m_point1, m_point2);
    QPixmap pix(QSize(r.width(), r.height()));
    QPainter p(&pix);
    p.setPen(QPen(m_lineColor, m_iLineWidth));
    p.drawRect(0, 0, r.width(), r.height());
    p.end();
    *m_pImage = pix;
    m_pImage->setAlphaBuffer(true);
    m_rect = r;
}

void VLOSquMedium::init()
{
    m_line[0] = new VLOKernelLineData;
    m_line[1] = new VLOKernelLineData;
    m_line[2] = new VLOKernelLineData;
    m_line[3] = new VLOKernelLineData;
}

VLOSquMedium::~VLOSquMedium()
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
    if (m_line[3]) {
        delete m_line[3];
        m_line[3] = 0;
    }
}

VLOSquMedium::VLOSquMedium()
    : VLOUtensil(UT_SQU_MEDIUM)
{
    s_iNum++;
    init();
}

VLOSquMedium::VLOSquMedium(const QPoint& p1, const QPoint& p2)
    : VLOUtensil(UT_SQU_MEDIUM)
{
    s_iNum++;
    setPoint1(p1);
    setPoint2(p2);
    init();
}

void VLOSquMedium::modifyKernelObjects()
{
    VLOKernelLineData l1(this, 1, m_dRefRatio, VLOPoint(m_point1.x(), m_point1.y()),
                         VLOPoint(m_point1.x(), m_point2.y()), KLT_REFRACT, 0);
    VLOKernelLineData l2(this, 2, m_dRefRatio, VLOPoint(m_point1.x(), m_point1.y()),
                         VLOPoint(m_point2.x(), m_point1.y()), KLT_REFRACT, 0);
    VLOKernelLineData l3(this, 3, m_dRefRatio, VLOPoint(m_point2.x(), m_point2.y()),
                         VLOPoint(m_point1.x(), m_point2.y()), KLT_REFRACT, 0);
    VLOKernelLineData l4(this, 4, m_dRefRatio, VLOPoint(m_point2.x(), m_point2.y()),
                         VLOPoint(m_point2.x(), m_point1.y()), KLT_REFRACT, 0);
    VLOKernel::modifyLine(*m_line[0], l1);
    VLOKernel::modifyLine(*m_line[1], l2);
    VLOKernel::modifyLine(*m_line[2], l3);
    VLOKernel::modifyLine(*m_line[3], l4);
    *m_line[0] = l1;
    *m_line[1] = l2;
    *m_line[2] = l3;
    *m_line[3] = l4;
    VLOKernel::commit();
}

void VLOSquMedium::addKernelObjects()
{
    VLOKernelLineData l1(this, 1, m_dRefRatio, VLOPoint(m_point1.x(), m_point1.y()),
                         VLOPoint(m_point1.x(), m_point2.y()), KLT_REFRACT, 0);
    VLOKernelLineData l2(this, 2, m_dRefRatio, VLOPoint(m_point1.x(), m_point1.y()),
                         VLOPoint(m_point2.x(), m_point1.y()), KLT_REFRACT, 0);
    VLOKernelLineData l3(this, 3, m_dRefRatio, VLOPoint(m_point2.x(), m_point2.y()),
                         VLOPoint(m_point1.x(), m_point2.y()), KLT_REFRACT, 0);
    VLOKernelLineData l4(this, 4, m_dRefRatio, VLOPoint(m_point2.x(), m_point2.y()),
                         VLOPoint(m_point2.x(), m_point1.y()), KLT_REFRACT, 0);
    VLOKernel::addLine(l1);
    VLOKernel::addLine(l2);
    VLOKernel::addLine(l3);
    VLOKernel::addLine(l4);
    *m_line[0] = l1;
    *m_line[1] = l2;
    *m_line[2] = l3;
    *m_line[3] = l4;
    VLOKernel::commit();
}

QPoint VLOSquMedium::getSomePoint(int i)
{
    QPoint pt;
    switch (i) {
    case 1: pt = QPoint(m_point1.x(), m_point1.y()); break;
    case 2: pt = QPoint(m_point2.x(), m_point1.y()); break;
    case 3: pt = QPoint(m_point1.x(), m_point2.y()); break;
    case 4: pt = QPoint(m_point2.x(), m_point2.y()); break;
    }
    return pt;
}

void VLOSquMedium::endMoveSelectedPart(int dx, int dy)
{
    if (m_iSelectPart == 1) {
        m_point1.ry() += dy;
        m_point1.rx() += dx;
    } else if (m_iSelectPart == 2) {
        m_point2.rx() += dx;
        m_point1.ry() += dy;
    } else if (m_iSelectPart == 3) {
        m_point1.rx() += dx;
        m_point2.ry() += dy;
    } else if (m_iSelectPart == 4) {
        m_point2.rx() += dx;
        m_point2.ry() += dy;
    }
    QRect r = tryToMoveSelectedPart(dx, dy);
    QPoint c = r.center();
    redraw();
    selectPart(c.x(), c.y());
}

QRect VLOSquMedium::tryToMoveSelectedPart(int dx, int dy)
{
    if (m_iSelectPart == 1)
        return controlRect(QPoint(m_rect.left() + dx, m_rect.top() + dy), CONTROL_RECT_SIDE_LEN);
    if (m_iSelectPart == 2)
        return controlRect(QPoint(m_rect.right() + dx, m_rect.top() + dy), CONTROL_RECT_SIDE_LEN);
    if (m_iSelectPart == 3)
        return controlRect(QPoint(m_rect.left() + dx, m_rect.bottom() + dy), CONTROL_RECT_SIDE_LEN);
    if (m_iSelectPart == 4)
        return controlRect(QPoint(m_rect.right() + dx, m_rect.bottom() + dy), CONTROL_RECT_SIDE_LEN);
    return QRect();
}

int VLOSquMedium::selectPart(int x, int y)
{
    int len = CONTROL_RECT_SIDE_LEN;
    QRect r1 = controlRect(m_rect.topLeft(), len);
    if (x >= r1.left() && x <= r1.right() && y >= r1.top() && y <= r1.bottom()) {
        m_iSelectPart = 1;
        return 1;
    }
    QRect r2 = controlRect(m_rect.topRight(), len);
    if (x >= r2.left() && x <= r2.right() && y >= r2.top() && y <= r2.bottom()) {
        m_iSelectPart = 2;
        return 1;
    }
    QRect r3 = controlRect(m_rect.bottomLeft(), len);
    if (x >= r3.left() && x <= r3.right() && y >= r3.top() && y <= r3.bottom()) {
        m_iSelectPart = 3;
        return 1;
    }
    QRect r4 = controlRect(m_rect.bottomRight(), len);
    if (x >= r4.left() && x <= r4.right() && y >= r4.top() && y <= r4.bottom()) {
        m_iSelectPart = 4;
        return 1;
    }
    m_iSelectPart = 0;
    return 0;
}
