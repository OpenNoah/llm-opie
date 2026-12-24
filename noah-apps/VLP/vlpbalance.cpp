/* vlpbalance.cpp -- VLPBalance (vendor 0x4D5700..0x4DCDD0). */

#include "vlpbalance.h"
#include "vlptools.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <math.h>
#include <stdlib.h>
#include "nk2pub.h"

#define BEAM_ANGLE  1.8     /* degrees between two pictures */
#define BALANCE_PREC 0.2    /* grams */


int         VLPBalance::s_iNum = 0;
QImage*     VLPBalance::s_pImgBase = 0;
QImage*     VLPBalance::s_pImgDiagraph = 0;
QImage*     VLPBalance::s_pImgSalver = 0;
QImage*     VLPBalance::s_ppImgBeam[BEAMS] = { 0 };
QImage*     VLPBalance::s_ppImgNut[BEAMS] = { 0 };
QImage*     VLPBalance::s_ppImgFloater[BEAMS] = { 0 };
QPoint      VLPBalance::s_pPntBeam[BEAMS];
QPoint      VLPBalance::s_pPntLeftSalver[BEAMS];
QPoint      VLPBalance::s_pPntRightSalver[BEAMS];
QPoint      VLPBalance::s_pPntFloaterLeft[BEAMS];
QPoint      VLPBalance::s_pPntNutLeft[BEAMS];
QPointArray VLPBalance::s_pFloaterAnglePoints[BEAMS];
QPointArray VLPBalance::s_pNutAnglePoints[BEAMS];
int         VLPBalance::s_iCenterX = 0;
int         VLPBalance::s_iDiagraphX = 0;
int         VLPBalance::s_iBaseX = 0;
int         VLPBalance::s_iBaseY = 0;

/* The tip of the pointer on the scale (name ours). */
static QPoint s_pntPointer[VLPBalance::BEAMS] = {
    QPoint(8, 3), QPoint(10, 3), QPoint(12, 3), QPoint(14, 3),
    QPoint(16, 3), QPoint(18, 3), QPoint(20, 3)
};

/* The next swing goes one picture less far past the target. */
void VLPBalance::calSway()
{
    m_iSway = 0;
    m_iNextImageNo = m_iTargetImageNo;
    if (m_iTargetImageNo >= 6)
        return;
    int d = m_iTargetImageNo - m_iImageNo;
    if (d == 0)
        return;
    int sway;
    if (d < 0)
        sway = -1;
    else
        sway = 1;
    m_iSway = sway;
    m_iNextImageNo = d + m_iTargetImageNo - sway;
    if (m_iNextImageNo > 6)
        m_iNextImageNo = 6;
    else if (m_iNextImageNo < 0)
        m_iNextImageNo = 0;
}

void VLPBalance::calOffset()
{
    double right = 0;
    VLPUtensil* u;
    for (u = m_rightList.first(); u; u = m_rightList.next())
        right += u->weight();
    right = right + m_dbFloaterWeight + m_dbNutWeight;
    qDebug("RightWeight: %f", right);
    double left = 0;
    for (u = m_leftList.first(); u; u = m_leftList.next())
        left += u->weight();
    qDebug("LeftWeight: %f", left);
    m_dbOffset = right - left;
    qDebug("m_dbOffset: %f", m_dbOffset);
    int sign = 0;
    if (m_dbOffset <= -BALANCE_PREC) {
        m_iTargetImageNo = 0;
        sign = -1;
    } else if (m_dbOffset >= BALANCE_PREC) {
        m_iTargetImageNo = 6;
        sign = 1;
    } else
        m_iTargetImageNo = LEVEL;
    if (sign != 0) {
        for (int i = 1; i < LEVEL; i++) {
            if (fabs(m_dbOffset) < BALANCE_PREC * (i + 1)) {
                m_iTargetImageNo = sign * i + LEVEL;
                break;
            }
        }
    }
    qDebug("m_iTargetImageNo: %d", m_iTargetImageNo);
    calSway();
}

/* 1 gram per 3 pixels from the middle. */
void VLPBalance::calNutWeight()
{
    m_dbNutWeight = (m_pntNut.x() - 156) * 2.0 / 6;
    qDebug("..................................");
    qDebug("m_dbNutWeight: %f", m_dbNutWeight);
    calOffset();
}

/* 5 grams along the 75 pixels of its scale. */
void VLPBalance::calFloaterWeight()
{
    m_dbFloaterWeight = (m_pntFloater.x() - 36) * 5.0 / 75;
    qDebug("..................................");
    qDebug("m_dbFloaterWeight: %f", m_dbFloaterWeight);
    calOffset();
}

void VLPBalance::linkUtensilChanged()
{
    calOffset();
}

/* With the last balance. */
void VLPBalance::freeOriginImages()
{
    if (s_iNum > 0)
        return;
    if (s_pImgBase) {
        delete s_pImgBase;
        s_pImgBase = 0;
    }
    if (s_pImgDiagraph) {
        delete s_pImgDiagraph;
        s_pImgDiagraph = 0;
    }
    if (s_pImgSalver) {
        delete s_pImgSalver;
        s_pImgSalver = 0;
    }
    for (int i = 0; i < BEAMS; i++) {
        if (s_ppImgBeam[i]) {
            delete s_ppImgBeam[i];
            s_ppImgBeam[i] = 0;
        }
        if (s_ppImgNut[i]) {
            delete s_ppImgNut[i];
            s_ppImgNut[i] = 0;
        }
        if (s_ppImgFloater[i]) {
            delete s_ppImgFloater[i];
            s_ppImgFloater[i] = 0;
        }
    }
}

void VLPBalance::unionBeam()
{
    m_imgBeam = s_ppImgBeam[m_iImageNo]->copy();
    paintTransImage(*s_ppImgFloater[m_iImageNo], m_imgBeam, 0,
                    m_pntFloater.x(), m_pntFloater.y(), -1, -1);
    paintTransImage(*s_ppImgNut[m_iImageNo], m_imgBeam, 0,
                    m_pntNut.x(), m_pntNut.y(), -1, -1);
}

void VLPBalance::redraw()
{
    unionBeam();
    QPixmap pix(m_pImage->size());
    QPainter p(&pix);
    p.setPen(Qt::red);
    p.setBrush(Qt::NoBrush);
    p.drawLine(s_iCenterX, 62, s_pntPointer[m_iImageNo].x() + s_iDiagraphX,
               s_pntPointer[m_iImageNo].y() + 2);
    p.end();
    *m_pImage = pix;
    paintTransImage(*s_pImgDiagraph, *m_pImage, 1.0, s_iDiagraphX, 2, -1, -1);
    paintTransImage(m_imgBeam, *m_pImage, 0,
                    s_pPntBeam[m_iImageNo].x(), s_pPntBeam[m_iImageNo].y(), -1, -1);
    paintTransImage(*s_pImgSalver, *m_pImage, 0,
                    s_pPntLeftSalver[m_iImageNo].x(), s_pPntLeftSalver[m_iImageNo].y(), -1, -1);
    paintTransImage(*s_pImgSalver, *m_pImage, 0,
                    s_pPntRightSalver[m_iImageNo].x(), s_pPntRightSalver[m_iImageNo].y(), -1, -1);
    paintTransImage(*s_pImgBase, *m_pImage, 0, s_iBaseX, s_iBaseY, -1, -1);
}

/* The floater and the nut slide along the beam. */
QRect VLPBalance::tryToMoveSelectedPart(int dx, int)
{
    double angle = (LEVEL - m_iImageNo) * BEAM_ANGLE * -PI / 180;
    int x, y;
    switch (m_iSelectedPart) {
    case PART_FLOATER:
        x = dx + m_pntFloater.x();
        if (x < 36)
            x = 36;
        else if (x > 111)
            x = 111;
        y = (int)((x - s_pPntFloaterLeft[m_iImageNo].x()) * tan(angle))
            + s_pPntFloaterLeft[m_iImageNo].y();
        return QRect(QPoint(x, y) + s_pPntBeam[m_iImageNo], s_ppImgFloater[m_iImageNo]->size());
    case PART_NUT:
        x = dx + m_pntNut.x();
        if (x < 150)
            x = 150;
        else if (x > 162)
            x = 162;
        y = (int)((x - s_pPntNutLeft[m_iImageNo].x()) * tan(angle))
            + s_pPntNutLeft[m_iImageNo].y();
        return QRect(QPoint(x, y) + s_pPntBeam[m_iImageNo], s_ppImgNut[m_iImageNo]->size());
    }
    return QRect();
}

void VLPBalance::removeLink(VLPUtensil* u)
{
    if (!u)
        return;
    if (m_leftList.remove(u) || m_rightList.remove(u))
        calOffset();
}

/* Beakers, overflow cups, woods, stones and poises can be put on a pan. */
long VLPBalance::tryToLinkSomeUtensil(VLPUtensil* u)
{
    if (!u || u == this)
        return 0;
    switch (u->getType()) {
    case UT_BEAKER:
    case UT_OVERFLOW_CUP:
    case UT_WOOD:
    case UT_STONE:
    case UT_POISE:
        break;
    default:
        return 0;
    }
    QRect r = u->getRect();
    QPoint left = r.bottomLeft();
    QPoint right = r.bottomRight();
    QRect leftPan, rightPan;
    removeLink(u);
    leftPan.setX(s_pPntLeftSalver[m_iImageNo].x() + m_rect.x());
    leftPan.setY(s_pPntLeftSalver[m_iImageNo].y() + m_rect.y() - 20);
    leftPan.setWidth(s_pImgSalver->width());
    leftPan.setHeight(36);
    if (leftPan.contains(left) && leftPan.contains(right)) {
        u->setY(s_pPntLeftSalver[m_iImageNo].y() + m_rect.y() - r.height());
        m_leftList.append(u);
    } else {
        rightPan.setX(s_pPntRightSalver[m_iImageNo].x() + m_rect.x());
        rightPan.setY(s_pPntRightSalver[m_iImageNo].y() + m_rect.y() - 20);
        rightPan.setWidth(s_pImgSalver->width());
        rightPan.setHeight(36);
        if (!rightPan.contains(left) || !rightPan.contains(right))
            return 0;
        u->setY(s_pPntRightSalver[m_iImageNo].y() + m_rect.y() - r.height());
        m_rightList.append(u);
    }
    calOffset();
    return 1;
}

void VLPBalance::someUtensilWillBeRemoved(VLPUtensil* u)
{
    if (!u || u == this)
        return;
    removeLink(u);
}

void VLPBalance::positionChanged(int dx, int dy)
{
    VLPUtensil* u;
    for (u = m_leftList.first(); u; u = m_leftList.next())
        u->moveBy(dx, dy);
    for (u = m_rightList.first(); u; u = m_rightList.next())
        u->moveBy(dx, dy);
}

void VLPBalance::endMoveSelectedPart(int dx, int dy)
{
    QRect r = tryToMoveSelectedPart(dx, dy);
    QPoint pos, d;
    switch (m_iSelectedPart) {
    case PART_FLOATER:
        pos = r.topLeft() - s_pPntBeam[m_iImageNo];
        d = pos - m_pntFloater;
        m_pntFloater = pos;
        calFloaterWeight();
        break;
    case PART_NUT:
        pos = r.topLeft() - s_pPntBeam[m_iImageNo];
        d = pos - m_pntNut;
        m_pntNut = pos;
        calNutWeight();
        break;
    }
    if (d.x() != 0 || d.y() != 0) {
        for (int i = 0; i < m_partRegion.size(); i++)
            m_partRegion[i] += d;
    }
    redraw();
}

void VLPBalance::readDataFromStringList(QStringList& list, int& n)
{
    VLPUtensil::readDataFromStringList(list, n);
    m_iImageNo = list[n++].toInt();
    m_dbNutWeight = list[n++].toDouble();
    m_dbFloaterWeight = list[n++].toDouble();
    m_pLink = (VLPUtensil*)(long)list[n++].toInt();
    int i;
    int count = list[n++].toInt();
    for (i = 0; i < count; i++)
        m_leftList.append((VLPUtensil*)(long)list[n++].toInt());
    count = list[n++].toInt();
    for (i = 0; i < count; i++)
        m_rightList.append((VLPUtensil*)(long)list[n++].toInt());
}

/* The rotated beams, nuts and floaters come from files if there are any,
 * else from the level pictures. */
void VLPBalance::loadOriginImages()
{
    if (s_pImgBase)
        return;
    s_pImgBase = new QImage;
    loadResImg(*s_pImgBase, "tianp0", 1);
    s_pImgDiagraph = new QImage;
    loadResImg(*s_pImgDiagraph, "tianp1", 1);
    s_pImgSalver = new QImage;
    loadResImg(*s_pImgSalver, "tianp3", 1);
    int i;
    for (i = 0; i < BEAMS; i++) {
        s_ppImgBeam[i] = new QImage;
        s_ppImgNut[i] = new QImage;
        s_ppImgFloater[i] = new QImage;
    }
    QImage* beam = s_ppImgBeam[LEVEL];
    QImage* nut = s_ppImgNut[LEVEL];
    QImage* floater = s_ppImgFloater[LEVEL];
    loadResImg(*beam, "tianp2", 1);
    loadResImg(*nut, "tianp5", 1);
    loadResImg(*floater, "tianp4", 1);
    for (i = 0; i < BEAMS; i++) {
        if (i == LEVEL)
            continue;
        double angle = (LEVEL - i) * BEAM_ANGLE;
        if (!loadResImg(*s_ppImgBeam[i], QString("tianp2_%1_%2").arg(BEAMS).arg(i), 1)) {
            rotateImage(*beam, *s_ppImgBeam[i], angle);
            transResImg(*s_ppImgBeam[i], Qt::white, 0);
        }
        if (!loadResImg(*s_ppImgNut[i], QString("tianp5_%1_%2").arg(BEAMS).arg(i), 1)) {
            rotateImage(*nut, *s_ppImgNut[i], angle);
            transResImg(*s_ppImgNut[i], Qt::white, 0);
        }
        if (!loadResImg(*s_ppImgFloater[i], QString("tianp4_%1_%2").arg(BEAMS).arg(i), 1)) {
            rotateImage(*floater, *s_ppImgFloater[i], angle);
            transResImg(*s_ppImgFloater[i], Qt::white, 0);
        }
    }
}

void VLPBalance::saveDataToStringList(QStringList& list)
{
    VLPUtensil::saveDataToStringList(list);
    list.append(QString::number(m_iImageNo));
    list.append(QString::number(m_dbNutWeight));
    list.append(QString::number(m_dbFloaterWeight));
    addUtensilToStringList(list, m_pLink);
    VLPUtensil* u;
    list.append(QString::number(m_leftList.count()));
    for (u = m_leftList.first(); u; u = m_leftList.next())
        addUtensilToStringList(list, u);
    list.append(QString::number(m_rightList.count()));
    for (u = m_rightList.first(); u; u = m_rightList.next())
        addUtensilToStringList(list, u);
}

/* Works out the places of the parts for the 7 pictures. The beam turns
 * about (74, 0) of its picture; the pans hang below its ends. */
void VLPBalance::initData()
{
    s_iCenterX = s_pImgBase->width() / 2;
    s_iBaseX = 0;
    int left = s_pImgSalver->width() / 2 - 26;
    int right = s_ppImgBeam[LEVEL]->width() - s_iCenterX - 74;
    int w = s_pImgBase->width();
    int h = s_pImgBase->height() + s_pImgDiagraph->height();
    if (left > 0) {
        s_iCenterX += left;
        s_iBaseX = left;
        w += left;
    }
    if (right > 0)
        w += right;
    m_pImage->create(w, h, IMG_DEPTH);

    QSize szBeam = s_ppImgBeam[LEVEL]->size();
    QPoint pntCenter(74, 0);
    s_pPntBeam[LEVEL] = QPoint(s_iCenterX - 74, 62);
    int half = s_pImgSalver->width() / 2;
    int rightX = s_iBaseX - half + 149;
    QPoint pntLeft(half - s_pPntBeam[LEVEL].x(), 0);
    QPoint pntRight(half + rightX - s_pPntBeam[LEVEL].x(), 0);
    s_iBaseY = s_pImgDiagraph->height();
    s_iDiagraphX = s_iCenterX - s_pImgDiagraph->width() / 2;
    QPoint p0, p1;
    int cx = s_iCenterX;
    QSize szFloater = s_ppImgFloater[LEVEL]->size();
    QSize szNut = s_ppImgNut[LEVEL]->size();
    s_pPntFloaterLeft[LEVEL].setX(36);
    s_pPntFloaterLeft[LEVEL].setY(10 - (s_ppImgFloater[LEVEL]->height() - 14) / 2);
    s_pPntNutLeft[LEVEL].setX(150);
    s_pPntNutLeft[LEVEL].setY(12 - s_ppImgNut[LEVEL]->height() / 2);
    for (int i = 0; i < BEAMS; i++) {
        double angle = (LEVEL - i) * BEAM_ANGLE;
        QPoint p = rotatePoint(szBeam, pntCenter, angle);
        s_pPntBeam[i].setX(cx - p.x());
        s_pPntBeam[i].setY(62 - p.y());
        s_pPntLeftSalver[i].setX(0);
        p = rotatePoint(szBeam, pntLeft, angle);
        s_pPntLeftSalver[i].setY(s_pPntBeam[i].y() + p.y() - 8);
        s_pPntRightSalver[i].setX(rightX);
        p = rotatePoint(szBeam, pntRight, angle);
        s_pPntRightSalver[i].setY(s_pPntBeam[i].y() + p.y() - 8);

        p0 = rotatePoint(szFloater, QPoint(0, 0), angle);
        p1 = rotatePoint(szBeam, QPoint(s_pPntFloaterLeft[LEVEL].x(),
                                        s_pPntFloaterLeft[LEVEL].y()), angle);
        s_pPntFloaterLeft[i] = p1 - p0;
        p0 = rotatePoint(szNut, QPoint(0, 0), angle);
        p1 = rotatePoint(szBeam, QPoint(s_pPntNutLeft[LEVEL].x(),
                                        s_pPntNutLeft[LEVEL].y()), angle);
        s_pPntNutLeft[i] = p1 - p0;

        QRect r(QPoint(0, 0), szFloater);
        s_pFloaterAnglePoints[i] = QPointArray(4);
        s_pFloaterAnglePoints[i][0] = rotatePoint(szFloater, r.topLeft(), angle);
        s_pFloaterAnglePoints[i][1] = rotatePoint(szFloater, r.topRight(), angle);
        s_pFloaterAnglePoints[i][2] = rotatePoint(szFloater, r.bottomRight(), angle);
        s_pFloaterAnglePoints[i][3] = rotatePoint(szFloater, r.bottomLeft(), angle);
        QRect rNut(QPoint(0, 0), szNut);
        s_pNutAnglePoints[i] = QPointArray(4);
        s_pNutAnglePoints[i][0] = rotatePoint(szNut, rNut.topLeft(), angle);
        s_pNutAnglePoints[i][1] = rotatePoint(szNut, rNut.topRight(), angle);
        s_pNutAnglePoints[i][2] = rotatePoint(szNut, rNut.bottomRight(), angle);
        s_pNutAnglePoints[i][3] = rotatePoint(szNut, rNut.bottomLeft(), angle);
    }
    m_pntFloater = s_pPntFloaterLeft[LEVEL];
    m_pntNut = QPoint(156, s_pPntNutLeft[LEVEL].y());
}

/* From the weights to the places of the floater and the nut. */
void VLPBalance::resetPartPostion()
{
    double angle = (LEVEL - m_iImageNo) * BEAM_ANGLE * -PI / 180;
    int x = (int)(m_dbFloaterWeight * 75 / 5) + 36;
    m_pntFloater.setY((int)((x - s_pPntFloaterLeft[m_iImageNo].x()) * tan(angle))
                      + s_pPntFloaterLeft[m_iImageNo].y());
    m_pntFloater.setX(x);
    x = (int)(m_dbNutWeight * 6 / 2) + 156;
    m_pntNut.setY((int)((x - s_pPntNutLeft[m_iImageNo].x()) * tan(angle))
                  + s_pPntNutLeft[m_iImageNo].y());
    m_pntNut.setX(x);
    int i;
    switch (m_iSelectedPart) {
    case PART_NUT:
        m_partRegion = s_pNutAnglePoints[m_iImageNo].copy();
        for (i = 0; i < m_partRegion.size(); i++)
            m_partRegion[i] += s_pPntBeam[m_iImageNo] + m_pntNut;
        break;
    case PART_FLOATER:
        m_partRegion = s_pFloaterAnglePoints[m_iImageNo].copy();
        for (i = 0; i < m_partRegion.size(); i++)
            m_partRegion[i] += s_pPntBeam[m_iImageNo] + m_pntFloater;
        break;
    }
}

void VLPBalance::readDataOK()
{
    resetPartPostion();
    calOffset();
    redraw();
}

/* The beam goes one picture a tick; what is on the pans goes along. */
void VLPBalance::timeChanged(long)
{
    int old = m_iImageNo;
    if (m_iImageNo < m_iNextImageNo)
        m_iImageNo++;
    else if (m_iImageNo > m_iNextImageNo)
        m_iImageNo--;
    if (m_iSway && m_iImageNo == m_iNextImageNo)
        calSway();
    if (old != m_iImageNo) {
        resetPartPostion();
        redraw();
        int left = s_pPntLeftSalver[m_iImageNo].y() - s_pPntLeftSalver[old].y();
        int right = s_pPntRightSalver[m_iImageNo].y() - s_pPntRightSalver[old].y();
        VLPUtensil* u;
        for (u = m_leftList.first(); u; u = m_leftList.next())
            u->moveBy(0, left);
        for (u = m_rightList.first(); u; u = m_rightList.next())
            u->moveBy(0, right);
    }
}

long VLPBalance::selectPart(int x, int y)
{
    int i;
    m_partRegion = s_pFloaterAnglePoints[m_iImageNo].copy();
    for (i = 0; i < m_partRegion.size(); i++)
        m_partRegion[i] += s_pPntBeam[m_iImageNo] + m_pntFloater;
    if (PtInRegion(m_partRegion, x, y)) {
        m_iSelectedPart = PART_FLOATER;
        return 1;
    }
    m_partRegion = s_pNutAnglePoints[m_iImageNo].copy();
    for (i = 0; i < m_partRegion.size(); i++)
        m_partRegion[i] += s_pPntBeam[m_iImageNo] + m_pntNut;
    if (PtInRegion(m_partRegion, x, y)) {
        m_iSelectedPart = PART_NUT;
        return 1;
    }
    m_partRegion = QPointArray();
    m_iSelectedPart = PART_NONE;
    return 0;
}

void VLPBalance::resetLinkPointer(long clear)
{
    VLPUtensil::resetLinkPointer(clear);
    if (clear) {
        m_pLink = 0;
        m_leftList.clear();
        m_rightList.clear();
        return;
    }
    QList<VLPUtensil> l;
    VLPUtensil* u;
    m_pLink = findUtensil((long)m_pLink);
    l.clear();
    for (u = m_leftList.first(); u; u = m_leftList.next())
        l.append(findUtensil((long)u));
    m_leftList = l;
    l.clear();
    for (u = m_rightList.first(); u; u = m_rightList.next())
        l.append(findUtensil((long)u));
    m_rightList = l;
}

VLPBalance::VLPBalance(int x, int y)
    : VLPUtensil(UT_BALANCE, x, y)
{
    s_iNum++;
    loadOriginImages();
    m_pLink = 0;
    m_iSelectedPart = PART_NONE;
    m_dbOffset = 0;
    m_dbNutWeight = 0;
    m_dbFloaterWeight = 0;
    m_iImageNo = LEVEL;
    m_iTargetImageNo = LEVEL;
    m_iNextImageNo = LEVEL;
    m_iSway = 0;
    m_leftList.clear();
    m_leftList.setAutoDelete(FALSE);
    m_rightList.clear();
    m_rightList.setAutoDelete(FALSE);
    initData();
    redraw();
    mainImageChanged();
}

VLPBalance::~VLPBalance()
{
    s_iNum--;
    freeOriginImages();
}
