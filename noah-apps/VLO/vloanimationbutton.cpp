/* vloanimationbutton.cpp -- VLOAnimationButton, the 动画按钮 utensil
 * (vendor TU 0x4F2170..0x4F6240, static initialiser 0x4F3EC8). See
 * vloanimationbutton.h. Functions are in the vendor's address order;
 * the constructor.. are emitted after the initialiser.
 *
 * Verification: checked against the disassembly only. */

#include "vloanimationbutton.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <qfont.h>
#include <qfontmetrics.h>
#include <stdlib.h>

int VLOAnimationButton::s_iNum = 0;             /* 0x5d77e0 */
static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

/* Uncalled and empty; its name is not in the binary. */
void VLOAnimationButton::emptyHook()
{
}

void VLOAnimationButton::endMoveSelectedPart(int, int)
{
}

long VLOAnimationButton::getMoveWaytoMove()
{
    return m_iMoveWay;
}

void VLOAnimationButton::setMoveWaytoMove(long l)
{
    m_iMoveWay = l;
}

long VLOAnimationButton::getSpeedtoMove()
{
    return m_iSpeedtoMove;
}

void VLOAnimationButton::setSpeedtoMove(long l)
{
    m_iSpeedtoMove = l;
}

long VLOAnimationButton::getRotateWaytoMove()
{
    return m_iRotateWay;
}

void VLOAnimationButton::setRotateWaytoMove(long l)
{
    m_iRotateWay = l;
}

double VLOAnimationButton::getRotateStartAngle()
{
    return m_dRotateStartAngle;
}

void VLOAnimationButton::setRotateStartAngle(double d)
{
    m_dRotateStartAngle = d;
}

double VLOAnimationButton::getRotateEndAngle()
{
    return m_dRotateEndAngle;
}

void VLOAnimationButton::setRotateEndAngle(double d)
{
    m_dRotateEndAngle = d;
}

long VLOAnimationButton::getSpeedtoRotate()
{
    return m_iSpeedtoRotate;
}

void VLOAnimationButton::setSpeedtoRotate(long l)
{
    m_iSpeedtoRotate = l;
}

QString VLOAnimationButton::getTSButton()
{
    return m_tsButton;
}

QString VLOAnimationButton::getRotateQiJian()
{
    return m_rotateQiJian;
}

QString VLOAnimationButton::getAlongQiJian()
{
    return m_alongQiJian;
}

QString VLOAnimationButton::getPartMoveQiJian()
{
    return m_partMoveQiJian;
}

QString VLOAnimationButton::getMoveQiJian()
{
    return m_moveQiJian;
}

QString VLOAnimationButton::getLineText()
{
    return m_lineText;
}

void VLOAnimationButton::setTSButton(QString& s)
{
    m_tsButton = s;
}

void VLOAnimationButton::setRotateQiJian(QString& s)
{
    m_rotateQiJian = s;
}

void VLOAnimationButton::setAlongQiJian(QString& s)
{
    m_alongQiJian = s;
}

void VLOAnimationButton::setPartMoveQiJian(QString& s)
{
    m_partMoveQiJian = s;
}

void VLOAnimationButton::setMoveQiJian(QString& s)
{
    m_moveQiJian = s;
}

void VLOAnimationButton::setShowLineEditText(QString& s)
{
    m_lineText = s;
}

/* The four corners of the button. */
void VLOAnimationButton::drawControlPoints(QPainter& p)
{
    int len = CONTROL_RECT_SIDE_LEN;
    drawControlSquare(p, m_rect.topLeft(), m_iSelectPart == 1, len);
    drawControlSquare(p, m_rect.topRight(), m_iSelectPart == 2, len);
    drawControlSquare(p, m_rect.bottomLeft(), m_iSelectPart == 3, len);
    drawControlSquare(p, m_rect.bottomRight(), m_iSelectPart == 4, len);
}

QRect VLOAnimationButton::tryToMoveSelectedPart(int, int)
{
    return QRect();
}

int VLOAnimationButton::selectPart(int x, int y)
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

/* Not const, so it does not override VLOUtensil::containsPoint (vendor
 * bug); uncalled. */
bool VLOAnimationButton::containsPoint(int x, int y)
{
    return x >= m_rect.left() && x <= m_rect.right() && y >= m_rect.top() && y <= m_rect.bottom();
}

/* The angles are saved as doubles but read back with toInt (vendor
 * bug: fractions are lost). */
void VLOAnimationButton::readDataFromStringList(QStringList& list, int& n)
{
    VLOUtensil::readDataFromStringList(list, n);
    m_lineText = list[n++];
    m_moveQiJian = list[n++];
    m_partMoveQiJian = list[n++];
    m_alongQiJian = list[n++];
    m_iMoveWay = list[n++].toInt();
    m_iSpeedtoMove = list[n++].toInt();
    m_rotateQiJian = list[n++];
    m_iRotateWay = list[n++].toInt();
    m_dRotateStartAngle = list[n++].toInt();
    m_dRotateEndAngle = list[n++].toInt();
    m_iSpeedtoRotate = list[n++].toInt();
    m_tsButton = list[n++];
}

VLOAnimationButton::VLOAnimationButton()
    : VLOUtensil(UT_BUTTON)
{
    s_iNum++;
    m_iWidth = 40;
    m_lineText = "";
    m_moveQiJian = "";
    m_partMoveQiJian = "";
    m_alongQiJian = "";
    m_iMoveWay = 0;
    m_iSpeedtoMove = 0;
    m_rotateQiJian = "";
    m_iRotateWay = 0;
    m_dRotateStartAngle = 0;
    m_dRotateEndAngle = 0;
    m_iSpeedtoRotate = 0;
    m_tsButton = "";
}

void VLOAnimationButton::saveDataToStringList(QStringList& list)
{
    VLOUtensil::saveDataToStringList(list);
    list.append(m_lineText);
    list.append(m_moveQiJian);
    list.append(m_partMoveQiJian);
    list.append(m_alongQiJian);
    list.append(QString::number(m_iMoveWay));
    list.append(QString::number(m_iSpeedtoMove));
    list.append(m_rotateQiJian);
    list.append(QString::number(m_iRotateWay));
    list.append(QString::number(m_dRotateStartAngle));
    list.append(QString::number(m_dRotateEndAngle));
    list.append(QString::number(m_iSpeedtoRotate));
    list.append(m_tsButton);
}

/* A framed label with a drop shadow, its top left at m_point2. */
void VLOAnimationButton::redraw()
{
    m_lineText = m_lineText.stripWhiteSpace();
    if (m_lineText.isEmpty()) {
        m_iWidth = 40;
    } else {
        QFont f;
        QFontMetrics fm(f);
        m_iWidth = fm.width(m_lineText) + 3;
    }
    QRect r1(m_point2, QPoint(m_point2.x() + m_iWidth + 2, m_point2.y() + 22));
    QRect r2(m_point2, QPoint(m_point2.x() + m_iWidth, m_point2.y() + 20));
    QPixmap pix(r1.size());
    QPainter p(&pix);
    p.setPen(QPen(m_lineColor, m_iLineWidth));
    p.drawRect(0, 0, m_iWidth, 20);
    p.drawLine(2, 20, 2, 22);
    p.drawLine(2, 22, m_iWidth + 2, 22);
    p.drawLine(m_iWidth, 2, m_iWidth + 2, 2);
    p.drawLine(m_iWidth + 2, 2, m_iWidth + 2, 22);
    p.drawText(2, 0, m_iWidth, 20, Qt::AlignLeft, m_lineText);
    p.end();
    *m_pImage = pix;
    m_pImage->setAlphaBuffer(true);
    m_rect = r2;
}

VLOAnimationButton::~VLOAnimationButton()
{
    s_iNum--;
}

void VLOAnimationButton::saveDataToImageList(QValueList<QImage>&)
{
}

void VLOAnimationButton::readDataFromImageList(QValueList<QImage>&, int&)
{
}
