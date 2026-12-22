/* vlolightobject.cpp -- VLOLightObject, the 物体 utensil (vendor TU
 * 0x4E4920..0x4EC7F0, static initialiser 0x4E5284). See
 * vlolightobject.h. Functions are in the vendor's address order;
 * saveDataToStringList.. are emitted after the initialiser.
 *
 * The ...1/...2 kernel functions are the same code for the two ends.
 *
 * Verification: checked against the disassembly only. */

#include "vlolightobject.h"
#include "vlokernel.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <stdlib.h>
#include <math.h>

int VLOLightObject::s_iNum = 0;                 /* 0x5d77a0 */
static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void VLOLightObject::deleteKernelObjects()
{
    VLOKernel::delLights(this);
    VLOKernel::delImaging(this);
}

/* Moves only the end points; the base does not chain up. */
void VLOLightObject::positionChanged(int dx, int dy)
{
    m_endPoints1.translate(dx, dy);
    m_endPoints2.translate(dx, dy);
}

void VLOLightObject::drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2)
{
    p.drawLine(p1, p2);
}

void VLOLightObject::endMoveSelectedPart(int dx, int dy)
{
    if (dx == 0 && dy == 0)
        return;
    int k = m_iSelectPart - 3;
    if (m_iSelectPart == 1)
        m_point1 += QPoint(dx, dy);
    else if (m_iSelectPart == 2)
        m_point2 += QPoint(dx, dy);
    else if (k >= 0 && (uint)k < m_endPoints1.size())
        m_endPoints1[k] += QPoint(dx, dy);
    else if ((k = m_iSelectPart - 53) >= 0 && (uint)k < m_endPoints2.size())
        m_endPoints2[k] += QPoint(dx, dy);
    redraw();
}

QRect VLOLightObject::tryToMoveSelectedPart(int dx, int dy)
{
    QPoint pt(dx, dy);
    int k = m_iSelectPart - 3;
    if (m_iSelectPart == 1)
        pt += m_point1;
    else if (m_iSelectPart == 2)
        pt += m_point2;
    else if (k >= 0 && (uint)k < m_endPoints1.size())
        pt += m_endPoints1[k];
    else if ((k = m_iSelectPart - 53) >= 0 && (uint)k < m_endPoints2.size())
        pt += m_endPoints2[k];
    return controlRect(pt, CONTROL_RECT_SIDE_LEN);
}

int VLOLightObject::selectPart(int x, int y)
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
    for (uint i = 0; i < m_endPoints1.size(); i++) {
        QRect r = controlRect(m_endPoints1[i], len);
        if (x >= r.left() && x <= r.right() && y >= r.top() && y <= r.bottom()) {
            m_iSelectPart = i + 3;
            return 1;
        }
    }
    for (uint i = 0; i < m_endPoints2.size(); i++) {
        QRect r = controlRect(m_endPoints2[i], len);
        if (x >= r.left() && x <= r.right() && y >= r.top() && y <= r.bottom()) {
            m_iSelectPart = i + 53;
            return 1;
        }
    }
    m_iSelectPart = 0;
    return 0;
}

void VLOLightObject::drawControlPoints(QPainter& p)
{
    int len = CONTROL_RECT_SIDE_LEN;
    drawControlSquare(p, m_point1, m_iSelectPart == 1, len);
    drawControlSquare(p, m_point2, m_iSelectPart == 2, len);
    for (uint i = 0; i < m_endPoints1.size(); i++)
        drawControlSquare(p, m_endPoints1[i], (uint)m_iSelectPart == i + 3, len);
    for (uint i = 0; i < m_endPoints2.size(); i++)
        drawControlSquare(p, m_endPoints2[i], (uint)m_iSelectPart == i + 53, len);
}

void VLOLightObject::saveDataToStringList(QStringList& list)
{
    VLOUtensil::saveDataToStringList(list);
    int n;
    n = m_endPoints1.size();
    list.append(QString::number(n));
    for (int i = 0; i < n; i++) {
        list.append(QString::number(m_endPoints1[i].x()));
        list.append(QString::number(m_endPoints1[i].y()));
    }
    n = m_endPoints2.size();
    list.append(QString::number(n));
    for (int i = 0; i < n; i++) {
        list.append(QString::number(m_endPoints2[i].x()));
        list.append(QString::number(m_endPoints2[i].y()));
    }
    list.append(QString::number(m_bShowLength));
}

/* Draws an image (from..to) as a thick arrow, solid for a real image
 * and dotted for a virtual one, with its length in white. */
void VLOLightObject::drawImaging(QPainter& p, const QPoint& from, const QPoint& to, long real)
{
    if (real)
        p.setPen(QPen(m_lineColor, m_iLineWidth * 3, Qt::SolidLine));
    else
        p.setPen(QPen(m_lineColor, m_iLineWidth * 3, Qt::DotLine));
    p.drawLine(from, to);
    p.translate(to.x(), to.y());
    double a = vloAngle(from, to);
    p.rotate(270.0 - a);
    p.moveTo(0, 0);
    p.lineTo(-3, -6);
    p.moveTo(0, 0);
    p.lineTo(3, -6);
    p.rotate(a - 270.0);
    p.translate(-to.x(), -to.y());
    if (m_bShowLength) {
        p.setPen(Qt::white);
        double len = vloDistance(from, to);
        p.drawText((from.x() + to.x()) / 2, (from.y() + to.y()) / 2,
                   QString::number(getNumPrec(len, 2)));
    }
}

void VLOLightObject::deleteKernelObjects2()
{
    for (uint i = 0; i < m_oldEndPoints2.size(); i++) {
        VLOKernelLightData d(this, i + 1, m_dOldRatioMul, VLOPoint(m_oldEndPoints2[i]),
                             m_angles2[i], VLOPoint(m_point2));
        VLOKernel::delLight(d);
    }
}

void VLOLightObject::deleteKernelObjects1()
{
    for (uint i = 0; i < m_oldEndPoints1.size(); i++) {
        VLOKernelLightData d(this, i + 1, m_dOldRatioMul, VLOPoint(m_oldEndPoints1[i]),
                             m_angles1[i], VLOPoint(m_point1));
        VLOKernel::delLight(d);
    }
}

void VLOLightObject::initEndPoints()
{
    static const double angles[2] = { 30.0, 0.0 };
    m_endPoints1 = QPointArray(2);
    m_endPoints2 = QPointArray(2);
    for (int i = 0; i < 2; i++) {
        double a = angles[i] * (PI / 180);
        m_endPoints1[i] = QPoint((int)(m_point1.x() + cos(a) * 60.0),
                                 (int)(m_point1.y() - sin(a) * 60.0));
        m_endPoints2[i] = QPoint((int)(m_point2.x() + cos(a) * 60.0),
                                 (int)(m_point2.y() - sin(a) * 60.0));
    }
}

/* The object arrow (thick, with its length if m_bShowLength), then the
 * rays of both ends. */
void VLOLightObject::redraw()
{
    if (m_endPoints1.isNull() || m_endPoints2.isNull())
        initEndPoints();
    int minX = m_point1.x();
    int maxX = m_point1.x();
    if (m_point2.x() < minX)
        minX = m_point2.x();
    if (m_point2.x() > maxX)
        maxX = m_point2.x();
    int minY = m_point1.y();
    int maxY = m_point1.y();
    if (m_point2.y() < minY)
        minY = m_point2.y();
    if (m_point2.y() > maxY)
        maxY = m_point2.y();
    for (uint i = 0; i < m_endPoints1.size(); i++) {
        if (m_endPoints1[i].x() < minX)
            minX = m_endPoints1[i].x();
        if (m_endPoints1[i].x() > maxX)
            maxX = m_endPoints1[i].x();
        if (m_endPoints1[i].y() < minY)
            minY = m_endPoints1[i].y();
        if (m_endPoints1[i].y() > maxY)
            maxY = m_endPoints1[i].y();
    }
    for (uint i = 0; i < m_endPoints2.size(); i++) {
        if (m_endPoints2[i].x() < minX)
            minX = m_endPoints2[i].x();
        if (m_endPoints2[i].x() > maxX)
            maxX = m_endPoints2[i].x();
        if (m_endPoints2[i].y() < minY)
            minY = m_endPoints2[i].y();
        if (m_endPoints2[i].y() > maxY)
            maxY = m_endPoints2[i].y();
    }
    int x0 = minX - 3;
    int y0 = minY - 3;
    int w = maxX - x0 + 4;
    int h = maxY - y0 + 4;
    QPixmap pix(w, h);
    QPainter p(&pix);
    p.translate(-x0, -y0);
    p.setPen(QPen(m_lineColor, m_iLineWidth * 3));
    p.drawLine(m_point1, m_point2);
    p.translate(m_point2.x(), m_point2.y());
    double a = vloAngle(m_point1, m_point2);
    p.rotate(270.0 - a);
    p.moveTo(0, 0);
    p.lineTo(-3, -6);
    p.moveTo(0, 0);
    p.lineTo(3, -6);
    p.rotate(a - 270.0);
    p.translate(-m_point2.x(), -m_point2.y());
    if (m_bShowLength) {
        p.setPen(m_lineColor);
        double len = vloDistance(m_point1, m_point2);
        p.drawText((m_point1.x() + m_point2.x()) / 2, (m_point1.y() + m_point2.y()) / 2,
                   QString::number(getNumPrec(len, 2)));
    }
    p.setPen(QPen(m_lineColor, m_iLineWidth));
    p.translate(m_point1.x(), m_point1.y());
    for (uint i = 0; i < m_endPoints1.size(); i++) {
        int len = (int)vloDistance(m_point1, m_endPoints1[i]);
        double a = vloAngle(m_point1, m_endPoints1[i]);
        p.rotate(270.0 - a);
        p.drawLine(0, 0, 0, len);
        p.drawLine(0, len, -3, len - 6);
        p.drawLine(0, len, 3, len - 6);
        p.rotate(a - 270.0);
    }
    p.translate(m_point2.x() - m_point1.x(), m_point2.y() - m_point1.y());
    for (uint i = 0; i < m_endPoints2.size(); i++) {
        int len = (int)vloDistance(m_point2, m_endPoints2[i]);
        double a = vloAngle(m_point2, m_endPoints2[i]);
        p.rotate(270.0 - a);
        p.drawLine(0, 0, 0, len);
        p.drawLine(0, len, -3, len - 6);
        p.drawLine(0, len, 3, len - 6);
        p.rotate(a - 270.0);
    }
    p.end();
    *m_pImage = pix;
    m_pImage->setAlphaBuffer(true);
    m_rect.setRect(x0, y0, w, h);
}

/* Hit test: either fan polygon, or the arrow's shaft. */
bool VLOLightObject::containsPoint(int x, int y) const
{
    QPointArray pa;
    uint n;
    n = m_endPoints1.size();
    pa = QPointArray(n + 1);
    pa[0] = m_point1;
    for (uint i = 0; i < n; i++)
        pa[i + 1] = m_endPoints1[i];
    if (PtInRegion(pa, x, y))
        return true;
    n = m_endPoints2.size();
    pa = QPointArray(n + 1);
    pa[0] = m_point2;
    for (uint i = 0; i < n; i++)
        pa[i + 1] = m_endPoints2[i];
    if (PtInRegion(pa, x, y))
        return true;
    pa = QPointArray(4);
    pa[0] = m_point1;
    pa[1] = m_point2;
    pa[2] = m_point2 + QPoint(2, 2);
    pa[3] = m_point1 + QPoint(2, 2);
    return PtInRegion(pa, x, y);
}

void VLOLightObject::readDataFromStringList(QStringList& list, int& n)
{
    VLOUtensil::readDataFromStringList(list, n);
    int cnt;
    cnt = list[n++].toInt();
    m_endPoints1 = QPointArray(cnt);
    for (int i = 0; i < cnt; i++) {
        m_endPoints1[i].setX(list[n++].toInt());
        m_endPoints1[i].setY(list[n++].toInt());
    }
    cnt = list[n++].toInt();
    m_endPoints2 = QPointArray(cnt);
    for (int i = 0; i < cnt; i++) {
        m_endPoints2[i].setX(list[n++].toInt());
        m_endPoints2[i].setY(list[n++].toInt());
    }
    m_bShowLength = list[n++].toInt();
}

void VLOLightObject::addKernelObjects1()
{
    uint n = m_endPoints1.size();
    m_angles1.clear();
    for (uint i = 0; i < n; i++) {
        double a = vloAngle(m_point1, m_endPoints1[i]);
        VLOKernelLightData d(this, i + 1, m_dRefRatioMul, VLOPoint(m_endPoints1[i]), a,
                             VLOPoint(m_point1));
        VLOKernel::addLight(d);
        m_angles1.append(a);
    }
    m_ptOld1 = m_point1;
    m_oldEndPoints1 = m_endPoints1.copy();
}

/* As VLODotLampHouse::modifyKernelObjects, for the rays from
 * m_point1 (m_dOldRatioMul stays 1.0 here too). */
void VLOLightObject::modifyKernelObjects1()
{
    if (m_point1 != m_ptOld1 || vloSign(m_dOldRatioMul - m_dRefRatioMul) != 0) {
        deleteKernelObjects1();
    } else {
        for (uint i = 0; i < m_oldEndPoints1.size(); i++) {
            bool same = false;
            for (uint j = 0; j < m_endPoints1.size(); j++) {
                if (m_oldEndPoints1[i] == m_endPoints1[j]) {
                    same = true;
                    break;
                }
            }
            if (same)
                continue;
            VLOKernelLightData d(this, i + 1, m_dOldRatioMul, VLOPoint(m_oldEndPoints1[i]),
                                 m_angles1[i], VLOPoint(m_point1));
            VLOKernel::delLight(d);
        }
    }
    addKernelObjects1();
}

VLOLightObject::VLOLightObject()
    : VLOUtensil(UT_LIGHT_OBJECT)
{
    s_iNum++;
    m_dOldRatioMul = 1.0;
    m_bShowLength = 0;
}

VLOLightObject::~VLOLightObject()
{
    s_iNum--;
    deleteKernelObjects();
}

void VLOLightObject::addKernelObjects2()
{
    uint n = m_endPoints2.size();
    m_angles2.clear();
    for (uint i = 0; i < n; i++) {
        double a = vloAngle(m_point2, m_endPoints2[i]);
        VLOKernelLightData d(this, i + 1, m_dRefRatioMul, VLOPoint(m_endPoints2[i]), a,
                             VLOPoint(m_point2));
        VLOKernel::addLight(d);
        m_angles2.append(a);
    }
    m_ptOld2 = m_point2;
    m_oldEndPoints2 = m_endPoints2.copy();
}

/* As VLODotLampHouse::modifyKernelObjects, for the rays from
 * m_point2 (m_dOldRatioMul stays 1.0 here too). */
void VLOLightObject::modifyKernelObjects2()
{
    if (m_point2 != m_ptOld2 || vloSign(m_dOldRatioMul - m_dRefRatioMul) != 0) {
        deleteKernelObjects2();
    } else {
        for (uint i = 0; i < m_oldEndPoints2.size(); i++) {
            bool same = false;
            for (uint j = 0; j < m_endPoints2.size(); j++) {
                if (m_oldEndPoints2[i] == m_endPoints2[j]) {
                    same = true;
                    break;
                }
            }
            if (same)
                continue;
            VLOKernelLightData d(this, i + 1, m_dOldRatioMul, VLOPoint(m_oldEndPoints2[i]),
                                 m_angles2[i], VLOPoint(m_point2));
            VLOKernel::delLight(d);
        }
    }
    addKernelObjects2();
}

void VLOLightObject::modifyKernelObjects()
{
    modifyKernelObjects1();
    modifyKernelObjects2();
    VLOKernel::delImaging(this);
    VLOKernel::addImaging(this);
}

void VLOLightObject::addKernelObjects()
{
    addKernelObjects1();
    addKernelObjects2();
    VLOKernel::addImaging(this);
}
