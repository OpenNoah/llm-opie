/* vlplever.cpp -- VLPLever (vendor 0x4EB700..0x4EE300). */

#include "vlplever.h"
#include "vlpgrapnel.h"
#include <qpixmap.h>
#include <stdlib.h>
#include "nk2pub.h"

#define LEVER_ANGLE 22      /* degrees between two pictures */
#define AXIS_Y      12      /* pixels, in the base's picture */


int     VLPLever::s_iNum = 0;
QImage* VLPLever::s_pImgBase = 0;
QImage* VLPLever::s_ppImgLever[LEVERS] = { 0 };
QPoint  VLPLever::s_leftHookPoints[LEVERS][HOOKS];
QPoint  VLPLever::s_rightHookPoints[LEVERS][HOOKS];

/* The holes of the level lever and how near grapnels must be brought (names
 * ours). */
static QPoint s_pntLeft[VLPLever::HOOKS] = {
    QPoint(94, 17), QPoint(71, 17), QPoint(49, 17), QPoint(26, 17), QPoint(4, 17)
};
static QPoint s_pntRight[VLPLever::HOOKS] = {
    QPoint(139, 17), QPoint(162, 17), QPoint(185, 17), QPoint(207, 17), QPoint(229, 17)
};
static QSize s_szNear(8, 8);

void VLPLever::calOffset()
{
    double left = 0, right = 0;
    for (int i = 0; i < HOOKS; i++) {
        if (m_pLeft[i])
            left += m_pLeft[i]->weight() * (i + 1);
        if (m_pRight[i])
            right += m_pRight[i]->weight() * (i + 1);
    }
    m_iOffset = (int)right - (int)left;
}

void VLPLever::removeLink(VLPUtensil* u)
{
    if (!u)
        return;
    for (int i = 0; i < HOOKS; i++) {
        if (u == m_pLeft[i]) {
            m_pLeft[i] = 0;
            calOffset();
            return;
        }
        if (u == m_pRight[i]) {
            m_pRight[i] = 0;
            calOffset();
            return;
        }
    }
}

void VLPLever::someUtensilWillBeRemoved(VLPUtensil* u)
{
    if (!u || u == this)
        return;
    removeLink(u);
}

void VLPLever::linkUtensilChanged()
{
    calOffset();
}

/* The picture holds the base and the lever, which may stick out at the left
 * and at the top. (The vendor passes the opacity 0.) */
void VLPLever::redraw()
{
    int w = s_pImgBase->width();
    int h = s_pImgBase->height();
    int x = w / 2 - s_ppImgLever[m_iImageNo]->width() / 2;
    int y = AXIS_Y - s_ppImgLever[m_iImageNo]->height() / 2;
    int baseX = 0;
    int baseY = 0;
    if (x < 0) {
        baseX = -x;
        w -= 2 * x;
        x = 0;
    }
    if (y < 0) {
        baseY = -y;
        h -= y;
        y = 0;
    }
    QPixmap pix(w, h);
    *m_pImage = pix;
    paintTransImage(*s_pImgBase, *m_pImage, 0, baseX, baseY, -1, -1);
    paintTransImage(*s_ppImgLever[m_iImageNo], *m_pImage, 0, x, y, -1, -1);
    m_iLeverX = x;
    m_iLeverY = y;
    mainImageChanged();
}

void VLPLever::readDataOK()
{
    calOffset();
    redraw();
}

void VLPLever::freeOriginImages()
{
    if (s_iNum > 0)
        return;
    if (s_pImgBase) {
        delete s_pImgBase;
        s_pImgBase = 0;
    }
    for (int i = 0; i < LEVERS; i++) {
        if (s_ppImgLever[i]) {
            delete s_ppImgLever[i];
            s_ppImgLever[i] = 0;
        }
    }
}

void VLPLever::positionChanged(int dx, int dy)
{
    for (int i = 0; i < HOOKS; i++) {
        if (m_pLeft[i])
            m_pLeft[i]->moveBy(dx, dy);
        if (m_pRight[i])
            m_pRight[i]->moveBy(dx, dy);
    }
}

void VLPLever::resetLinkPointer(long clear)
{
    VLPUtensil::resetLinkPointer(clear);
    if (clear) {
        for (int i = 0; i < HOOKS; i++) {
            m_pLeft[i] = 0;
            m_pRight[i] = 0;
        }
        return;
    }
    for (int i = 0; i < HOOKS; i++) {
        m_pLeft[i] = findUtensil((long)m_pLeft[i]);
        m_pRight[i] = findUtensil((long)m_pRight[i]);
    }
}

VLPLever::~VLPLever()
{
    s_iNum--;
    freeOriginImages();
}

/* A picture at a time towards the heavier side; the grapnels go along. */
void VLPLever::timeChanged(long)
{
    int old = m_iImageNo;
    if (m_iOffset < 0) {
        if (m_iImageNo > 0)
            m_iImageNo--;
    } else if (m_iOffset == 0) {
        if (m_iImageNo < LEVEL)
            m_iImageNo++;
        else if (m_iImageNo > LEVEL)
            m_iImageNo--;
    } else {
        if (m_iImageNo < LEVERS - 1)
            m_iImageNo++;
    }
    if (old != m_iImageNo) {
        int x = m_rect.left();
        int y = m_rect.top();
        redraw();
        x = m_rect.left() - x;
        y = m_rect.top() - y;
        for (int i = 0; i < HOOKS; i++) {
            if (m_pLeft[i])
                m_pLeft[i]->moveBy(x + s_leftHookPoints[m_iImageNo][i].x() - s_leftHookPoints[old][i].x(),
                                   y + s_leftHookPoints[m_iImageNo][i].y() - s_leftHookPoints[old][i].y());
            if (m_pRight[i])
                m_pRight[i]->moveBy(x + s_rightHookPoints[m_iImageNo][i].x() - s_rightHookPoints[old][i].x(),
                                    y + s_rightHookPoints[m_iImageNo][i].y() - s_rightHookPoints[old][i].y());
        }
    }
}

long VLPLever::tryToLinkSomeUtensil(VLPUtensil* u)
{
    if (!u || u == this || u->getType() != UT_GRAPNEL)
        return 0;
    removeLink(u);
    VLPGrapnel* g = (VLPGrapnel*)u;
    QPoint top = g->topHookPoint() + u->getRect().topLeft();
    QPoint base(m_rect.left() + m_iLeverX, m_rect.top() + m_iLeverY);
    QRect r;
    QPoint pos;
    r.setSize(s_szNear);
    for (int i = 0; i < HOOKS; i++) {
        if (!m_pLeft[i]) {
            pos = base + s_leftHookPoints[m_iImageNo][i];
            r.moveCenter(pos);
            if (r.contains(top)) {
                m_pLeft[i] = u;
                u->setPosition(pos - g->topHookPoint());
                calOffset();
                return 1;
            }
        }
        if (!m_pRight[i]) {
            pos = base + s_rightHookPoints[m_iImageNo][i];
            r.moveCenter(pos);
            if (r.contains(top)) {
                m_pRight[i] = u;
                u->setPosition(pos - g->topHookPoint());
                calOffset();
                return 1;
            }
        }
    }
    return 0;
}

/* The tilted levers are read from files if there are any, or made from the
 * level one. */
void VLPLever::loadOriginImages()
{
    if (s_pImgBase)
        return;
    s_pImgBase = new QImage;
    loadResImg(*s_pImgBase, "ganggand", 1);
    int i;
    for (i = 0; i < LEVERS; i++)
        s_ppImgLever[i] = new QImage;
    for (i = 0; i < HOOKS; i++) {
        s_leftHookPoints[LEVEL][i] = s_pntLeft[i];
        s_rightHookPoints[LEVEL][i] = s_pntRight[i];
    }
    QImage& level = *s_ppImgLever[LEVEL];
    loadResImg(level, "gangghl", 1);
    for (i = 0; i < LEVERS; i++) {
        if (i == LEVEL)
            continue;
        double angle = (LEVEL - i) * LEVER_ANGLE;
        if (!loadResImg(*s_ppImgLever[i], QString("gangghl_%1_%2").arg(LEVERS).arg(i), 1)) {
            rotateImage(level, *s_ppImgLever[i], angle);
            transResImg(*s_ppImgLever[i], Qt::white, 0);
        }
        for (int j = 0; j < HOOKS; j++) {
            s_leftHookPoints[i][j] = rotatePoint(level.size(), s_pntLeft[j], angle);
            s_rightHookPoints[i][j] = rotatePoint(level.size(), s_pntRight[j], angle);
        }
    }
}

VLPLever::VLPLever(int x, int y)
    : VLPUtensil(UT_LEVER, x, y)
{
    s_iNum++;
    loadOriginImages();
    for (int i = 0; i < HOOKS; i++) {
        m_pLeft[i] = 0;
        m_pRight[i] = 0;
    }
    m_iOffset = 0;
    m_iImageNo = LEVEL;
    redraw();
}

void VLPLever::saveDataToStringList(QStringList& list)
{
    VLPUtensil::saveDataToStringList(list);
    list.append(QString::number(m_iImageNo));
    list.append(QString::number(m_rect.bottom()));
    for (int i = 0; i < HOOKS; i++) {
        addUtensilToStringList(list, m_pLeft[i]);
        addUtensilToStringList(list, m_pRight[i]);
    }
}

void VLPLever::readDataFromStringList(QStringList& list, int& n)
{
    VLPUtensil::readDataFromStringList(list, n);
    m_iImageNo = list[n++].toInt();
    m_rect.rBottom() = list[n++].toInt();
    for (int i = 0; i < HOOKS; i++) {
        m_pLeft[i] = (VLPUtensil*)(long)list[n++].toInt();
        m_pRight[i] = (VLPUtensil*)(long)list[n++].toInt();
    }
}
