/* vlowhitescreen.cpp -- VLOWhiteScreen, the 白屏 utensil (vendor TU
 * 0x4F1020..0x4F2170, static initialiser 0x4F128C). See
 * vlowhitescreen.h. Functions are in the vendor's address order;
 * drawControlPoints and redraw are emitted after the initialiser.
 *
 * Verification: checked against the disassembly only. */

#include "vlowhitescreen.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <stdlib.h>
#include <math.h>

int VLOWhiteScreen::s_iNum = 0;                 /* 0x5d77d0 */
static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

long VLOWhiteScreen::getId()
{
    return m_lId;
}

void VLOWhiteScreen::setID(long id)
{
    m_lId = id;
}

/* The screen is not resized by dragging its ends. */
void VLOWhiteScreen::endMoveSelectedPart(int, int)
{
}

void VLOWhiteScreen::drawReadyGraph(QPainter& p, const QPoint& p1, const QPoint& p2)
{
    VLOIdealMirror::drawReadyGraph(p, p1, p2);
}

VLOWhiteScreen::~VLOWhiteScreen()
{
    s_iNum--;
}

VLOWhiteScreen::VLOWhiteScreen()
    : VLOIdealMirror(UT_WHITE_SCREEN)
{
    s_iNum++;
    m_lId = 0;
}

QRect VLOWhiteScreen::tryToMoveSelectedPart(int, int)
{
    return QRect();
}

int VLOWhiteScreen::getWhiteScreenHeight()
{
    return (int)vloDistance(m_point1, m_point2);
}

/* Draws the two end squares (never highlighted) and moves the ends to
 * a vertical segment of the same length standing on the lower end. */
void VLOWhiteScreen::drawControlPoints(QPainter& p)
{
    QPoint c((m_point1.x() + m_point2.x()) / 2, (m_point1.y() + m_point2.y()) / 2);
    int h = (int)sqrt(((double)m_point1.x() - (double)c.x()) * ((double)m_point1.x() - (double)c.x())
                      + ((double)m_point1.y() - (double)c.y()) * ((double)m_point1.y() - (double)c.y()));
    if (m_point2.y() > m_point1.y()) {
        QPoint top(m_point1.x(), m_point2.y() - h * 2);
        QPoint bottom(m_point1.x(), m_point2.y());
        drawControlSquare(p, QPoint(bottom.x() + 1, bottom.y()), false, CONTROL_RECT_SIDE_LEN);
        drawControlSquare(p, QPoint(top.x() + 1, top.y()), false, CONTROL_RECT_SIDE_LEN);
        setPoint1(top);
        setPoint2(bottom);
    } else {
        QPoint top(m_point1.x(), m_point1.y() - h * 2);
        QPoint bottom(m_point1.x(), m_point1.y());
        drawControlSquare(p, QPoint(bottom.x() + 1, bottom.y()), false, CONTROL_RECT_SIDE_LEN);
        drawControlSquare(p, QPoint(top.x() + 1, top.y()), false, CONTROL_RECT_SIDE_LEN);
        setPoint1(top);
        setPoint2(bottom);
    }
}

/* The screen with its hatching, upright in a square pixmap centred on
 * the straightened segment. The angle is taken against the corner
 * (m_point1.x, m_point2.y) as it was on entry: from m_point1 to it, or
 * from it to m_point2, which is 0 once the screen is vertical (vendor
 * code). */
void VLOWhiteScreen::redraw()
{
    QPoint corner(m_point1.x(), m_point2.y());
    QPoint c((m_point1.x() + m_point2.x()) / 2, (m_point1.y() + m_point2.y()) / 2);
    int h = (int)sqrt(((double)m_point1.x() - (double)c.x()) * ((double)m_point1.x() - (double)c.x())
                      + ((double)m_point1.y() - (double)c.y()) * ((double)m_point1.y() - (double)c.y()));
    int n;
    if (h < 3)
        n = 12;
    else
        n = h + 10;
    QPixmap pix(n * 2, n * 2);
    QPainter p(&pix);
    p.setPen(QPen(m_lineColor, m_iLineWidth));
    if (m_point2.y() > m_point1.y()) {
        double a = vloAngle(m_point1, corner);
        p.translate(n, n);
        p.rotate(270.0 - a);
    } else {
        double a = vloAngle(corner, m_point2);
        p.translate(n, n);
        p.rotate(360.0 - a);
    }
    p.drawLine(-3, -h - 4, -3, h - 4);
    p.drawLine(0, -h, 0, h);
    p.drawLine(3, 4 - h, 3, h + 4);
    p.drawLine(-3, h - 4, 3, h + 4);
    p.drawLine(-3, -h - 4, 3, 4 - h);
    p.drawLine(0, h, 0, h + 6);
    p.drawLine(-3, h + 2, 3, h + 10);
    p.end();
    *m_pImage = pix;
    m_pImage->setAlphaBuffer(true);
    m_rect.setRect(0, 0, n * 2, n * 2);
    int len = h * 2;
    int top;
    if (m_point2.y() > m_point1.y())
        top = m_point2.y() - len;
    else
        top = m_point1.y() - len;
    m_rect.moveCenter(QPoint((m_point1.x() + m_point1.x()) / 2, (top + len + top) / 2));
    m_iHitLen = (int)(sqrt((double)(len * len + 4)) + 2.0);
}
