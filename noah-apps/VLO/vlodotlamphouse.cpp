/* vlodotlamphouse.cpp -- VLODotLampHouse, the 点光源 utensil (vendor TU
 * 0x4DE800..0x4E4920, static initialiser 0x4E0384). See
 * vlodotlamphouse.h. Functions are in the vendor's address order;
 * getLightAngle.. are emitted after the initialiser.
 *
 * Verification: checked against the disassembly only. */

#include "vlodotlamphouse.h"
#include "vlokernel.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <qfontmetrics.h>
#include <stdlib.h>
#include <math.h>

int VLODotLampHouse::s_iNum = 0;                /* 0x5d7790 */
static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void VLODotLampHouse::setRelatingX(bool b)
{
    m_bRelatingX = b;
}

bool VLODotLampHouse::getRelatingX()
{
    return m_bRelatingX;
}

void VLODotLampHouse::setRelatingRealObject(bool b)
{
    m_bRelatingRealObject = b;
}

bool VLODotLampHouse::getRelatingRealObject()
{
    return m_bRelatingRealObject;
}

void VLODotLampHouse::setShowRelatinHeight(bool b)
{
    m_bShowRelatinHeight = b;
}

bool VLODotLampHouse::getShowRelatinHeight()
{
    return m_bShowRelatinHeight;
}

void VLODotLampHouse::setShowImagingTrack(bool b)
{
    m_bShowImagingTrack = b;
}

bool VLODotLampHouse::getShowImagingTrack()
{
    return m_bShowImagingTrack;
}

void VLODotLampHouse::setLightNum(int n)
{
    if (n > 50)
        m_iLightNum = 50;
    else if (n < 2)
        m_iLightNum = 2;
    else
        m_iLightNum = n;
}

int VLODotLampHouse::getLightNum()
{
    return m_iLightNum;
}

void VLODotLampHouse::setAllowableOffset(double d)
{
    m_dAllowableOffset = d;
}

double VLODotLampHouse::getAllowableOffset()
{
    return m_dAllowableOffset;
}

QString VLODotLampHouse::getMarkText()
{
    return m_markText;
}

void VLODotLampHouse::setMarkText(QString& s)
{
    m_markText = s;
}

void VLODotLampHouse::deleteKernelObjects()
{
    VLOKernel::delImaging(this);
    VLOKernel::delLights(this);
}

/* Moves only the end points; the base does not chain up. */
void VLODotLampHouse::positionChanged(int dx, int dy)
{
    m_endPoints.translate(dx, dy);
}

void VLODotLampHouse::drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint&)
{
    p.drawPoint(p1);
}

/* Control point 1 is the source, 2.. the end points. */
QPoint VLODotLampHouse::getSomePoint(int i)
{
    QPoint pt;
    if (i == 1)
        pt = m_point1;
    for (int k = 0; k < (int)m_endPoints.size(); k++)
        if (k == (uint)(i - 2)) {
            pt = m_endPoints[k];
            break;
        }
    return pt;
}

void VLODotLampHouse::getMinMaxXY(int& minX, int& minY, int& maxX, int& maxY)
{
    minX = m_point1.x();
    maxX = m_point1.x();
    minY = m_point1.y();
    maxY = m_point1.y();
    for (int i = 0; i < m_endPoints.size(); i++) {
        if (m_endPoints[i].x() < minX)
            minX = m_endPoints[i].x();
        if (m_endPoints[i].x() > maxX)
            maxX = m_endPoints[i].x();
        if (m_endPoints[i].y() < minY)
            minY = m_endPoints[i].y();
        if (m_endPoints[i].y() > maxY)
            maxY = m_endPoints[i].y();
    }
}

void VLODotLampHouse::endMoveSelectedPart(int dx, int dy)
{
    if (dx == 0 && dy == 0)
        return;
    int k = m_iSelectPart - 2;
    if (m_iSelectPart == 1)
        m_point1 += QPoint(dx, dy);
    else if (k >= 0 && (uint)k < m_endPoints.size())
        m_endPoints[k] += QPoint(dx, dy);
    redraw();
}

QRect VLODotLampHouse::tryToMoveSelectedPart(int dx, int dy)
{
    QPoint pt(dx, dy);
    int k = m_iSelectPart - 2;
    if (m_iSelectPart == 1)
        pt += m_point1;
    else if (k >= 0 && (uint)k < m_endPoints.size())
        pt += m_endPoints[k];
    return controlRect(pt, CONTROL_RECT_SIDE_LEN);
}

int VLODotLampHouse::selectPart(int x, int y)
{
    int len = CONTROL_RECT_SIDE_LEN;
    if (vloInRect(controlRect(m_point1, len), x, y)) {
        m_iSelectPart = 1;
        return 1;
    }
    for (int i = 0; i < m_endPoints.size(); i++) {
        if (vloInRect(controlRect(m_endPoints[i], len), x, y)) {
            m_iSelectPart = i + 2;
            return 1;
        }
    }
    m_iSelectPart = 0;
    return 0;
}

void VLODotLampHouse::drawControlPoints(QPainter& p)
{
    int len = CONTROL_RECT_SIDE_LEN;
    drawControlSquare(p, m_point1, m_iSelectPart == 1, len);
    for (int i = 0; i < m_endPoints.size(); i++)
        drawControlSquare(p, m_endPoints[i], m_iSelectPart == i + 2, len);
}

/* If the source moved (or the index multiplier differs from
 * m_dOldRatioMul, which stays 1.0: vendor bug, every change of the
 * multiplier away from 1 makes this path permanent) all rays are
 * deleted; otherwise only the rays whose end point moved. Then all
 * end points are added again (addKernelObjects adds every ray, so the
 * unmoved ones are added twice; vendor behaviour). */
void VLODotLampHouse::modifyKernelObjects()
{
    if (m_point1 != m_ptOld || vloSign(m_dOldRatioMul - m_dRefRatioMul) != 0) {
        deleteKernelObjects();
    } else {
        for (int i = 0; i < m_oldEndPoints.size(); i++) {
            bool same = false;
            for (int j = 0; j < m_endPoints.size(); j++) {
                if (m_oldEndPoints[i] == m_endPoints[j]) {
                    same = true;
                    break;
                }
            }
            if (same)
                continue;
            VLOKernelLightData d(this, i + 1, m_dOldRatioMul, VLOPoint(m_oldEndPoints[i]),
                                 m_angles[i], VLOPoint(m_point1.x(), m_point1.y()));
            VLOKernel::delLight(d);
        }
    }
    addKernelObjects();
}

/* Places one end point per angle (degrees) in the list, 80 px out. */
void VLODotLampHouse::setLightAngle(QStringList& list)
{
    double len = 80.0;
    int n = list.count();
    m_endPoints.resize(n);
    for (int i = 0; i < n; i++) {
        QPoint& pt = m_endPoints[i];
        int x = m_point1.x();
        int y = m_point1.y();
        double a = list[i].toDouble() * (PI / 180);
        pt = QPoint((int)(x + len * cos(a)), (int)(y - len * sin(a)));
    }
}

void VLODotLampHouse::saveDataToStringList(QStringList& list)
{
    VLOUtensil::saveDataToStringList(list);
    int n = m_endPoints.size();
    list.append(QString::number(n));
    for (int i = 0; i < n; i++) {
        list.append(QString::number(m_endPoints[i].x()));
        list.append(QString::number(m_endPoints[i].y()));
    }
    list.append(m_markText);
    list.append(QString::number(m_bRelatingX));
    list.append(QString::number(m_bRelatingRealObject));
    list.append(QString::number(m_bShowRelatinHeight));
    list.append(QString::number(m_bShowImagingTrack));
    list.append(QString::number(m_dAllowableOffset));
}

QStringList VLODotLampHouse::getLightAngle()
{
    QStringList list;
    int n = m_endPoints.size();
    list.clear();
    for (int i = 0; i < n; i++)
        list.append(QString::number(m_angles[i]));
    return list;
}

VLODotLampHouse::~VLODotLampHouse()
{
    s_iNum--;
    deleteKernelObjects();
}

VLODotLampHouse::VLODotLampHouse()
    : VLOUtensil(UT_DOT_LAMP_HOUSE)
{
    s_iNum++;
    m_markText = "";
    m_bRelatingX = 0;
    m_bRelatingRealObject = 0;
    m_bShowRelatinHeight = 0;
    m_bShowImagingTrack = 0;
    m_dOldRatioMul = 1.0;
    m_iLightNum = 3;
    m_dAllowableOffset = 2.0;
}

void VLODotLampHouse::addKernelObjects()
{
    int i;
    int n = m_endPoints.size();
    m_angles.clear();
    for (i = 0; i < n; i++) {
        int x1 = m_point1.x();
        int y1 = m_point1.y();
        QPoint pt = m_endPoints[i];
        double a = vloAngle(x1, y1, pt.x(), pt.y());
        VLOKernelLightData d(this, i + 1, m_dRefRatioMul, VLOPoint(m_endPoints[i]), a,
                             VLOPoint(m_point1));
        VLOKernel::addLight(d);
        m_angles.append(a);
    }
    m_ptOld = m_point1;
    m_oldEndPoints = m_endPoints.copy();
    VLOKernel::addImaging(this);
}

void VLODotLampHouse::initEndPoints()
{
    static const double angles[3] = { -30.0, 0.0, 30.0 };
    double len = 80.0;
    m_endPoints = QPointArray(3);
    for (int i = 0; i < 3; i++) {
        QPoint& pt = m_endPoints[i];
        double a = angles[i] * (PI / 180);
        pt = QPoint((int)(m_point1.x() + cos(a) * len), (int)(m_point1.y() - sin(a) * len));
    }
}

/* An arrow from the source to each end point, and the label. */
void VLODotLampHouse::redraw()
{
    if (m_endPoints.isNull())
        initEndPoints();
    QPainter p;
    int minX = 0, maxX = 0, minY = 0, maxY = 0;
    getMinMaxXY(minX, minY, maxX, maxY);
    maxX = QMAX(maxX, m_point1.x() + QFontMetrics(p.font()).width(m_markText));
    int x0 = minX - 3;
    int y0 = minY - 3;
    int w = maxX - x0 + 4;
    int h = maxY - y0 + 4;
    QPixmap pix(w, h);
    p.begin(&pix);
    p.translate(-x0, -y0);
    p.setPen(QPen(m_lineColor, m_iLineWidth));
    p.translate(m_point1.x(), m_point1.y());
    for (int i = 0; i < m_endPoints.size(); i++) {
        int x1 = m_point1.x();
        int y1 = m_point1.y();
        const QPoint& pt = m_endPoints[i];
        int len = (int)sqrt(((double)pt.x() - (double)x1) * ((double)pt.x() - (double)x1)
                              + ((double)pt.y() - (double)y1) * ((double)pt.y() - (double)y1));
        int x2 = m_point1.x();
        int y2 = m_point1.y();
        const QPoint& pt2 = m_endPoints[i];
        double a = vloAngle(x2, y2, pt2.x(), pt2.y());
        p.rotate(270.0 - a);
        p.drawLine(0, 0, 0, len);
        p.drawLine(0, len, -3, len - 6);
        p.drawLine(0, len, 3, len - 6);
        p.rotate(a - 270.0);
    }
    p.drawText(0, QFontMetrics(p.font()).height(), m_markText);
    p.end();
    *m_pImage = pix;
    m_pImage->setAlphaBuffer(true);
    m_rect.setRect(x0, y0, w, h);
}

/* Hit test: the polygon of the source and the end points. */
bool VLODotLampHouse::containsPoint(int x, int y) const
{
    int n = m_endPoints.size();
    QPointArray pa(n + 1);
    pa[0] = m_point1;
    for (int i = 0; i < n; i++)
        pa[i + 1] = m_endPoints[i];
    return PtInRegion(pa, x, y);
}

void VLODotLampHouse::readDataFromStringList(QStringList& list, int& n)
{
    VLOUtensil::readDataFromStringList(list, n);
    int cnt = list[n++].toInt();
    m_endPoints = QPointArray(cnt);
    for (int i = 0; i < cnt; i++) {
        m_endPoints[i].setX(list[n++].toInt());
        m_endPoints[i].setY(list[n++].toInt());
    }
    m_markText = list[n++];
    m_bRelatingX = list[n++].toInt();
    m_bRelatingRealObject = list[n++].toInt();
    m_bShowRelatinHeight = list[n++].toInt();
    m_bShowImagingTrack = list[n++].toInt();
    m_dAllowableOffset = list[n++].toDouble();
}
