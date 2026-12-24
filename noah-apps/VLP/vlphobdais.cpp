/* vlphobdais.cpp -- VLPHobDais (vendor 0x507420..0x50AA40). */

#include "vlphobdais.h"
#include <stdlib.h>
#include "nk2pub.h"

#define STAND_X     11      /* the post's right side, in pixels */
#define FOOT_Y      188     /* where a burner stands */
#define FOOT_HEIGHT 10


int     VLPHobDais::s_iNum = 0;
QImage* VLPHobDais::s_pImgBase = 0;
QImage* VLPHobDais::s_pImgTieJia = 0;
QImage* VLPHobDais::s_pImgTieQuan = 0;

void VLPHobDais::someUtensilWillBeRemoved(VLPUtensil* u)
{
    if (m_pBurner == u)
        m_pBurner = 0;
    else if (u == m_pVessel)
        m_pVessel = 0;
}

void VLPHobDais::redraw()
{
    *m_pImage = s_pImgBase->copy();
    if (m_bTieJia)
        paintTransImage(*s_pImgTieJia, *m_pImage, 0.5, m_iTieJiaX, m_iTieJiaY, -1, -1);
    if (m_bTieQuan)
        paintTransImage(*s_pImgTieQuan, *m_pImage, 0.5, m_iTieQuanX, m_iTieQuanY, -1, -1);
}

void VLPHobDais::readDataOK()
{
    redraw();
}

void VLPHobDais::setTieQuan(bool b)
{
    m_bTieQuan = b;
    if (!b)
        m_pVessel = 0;
    redraw();
}

void VLPHobDais::setTieJia(bool b)
{
    m_bTieJia = b;
    redraw();
}

void VLPHobDais::freeOriginImages()
{
    if (s_iNum > 0)
        return;
    if (s_pImgBase) {
        delete s_pImgBase;
        s_pImgBase = 0;
    }
    if (s_pImgTieJia) {
        delete s_pImgTieJia;
        s_pImgTieJia = 0;
    }
    if (s_pImgTieQuan) {
        delete s_pImgTieQuan;
        s_pImgTieQuan = 0;
    }
}

void VLPHobDais::positionChanged(int dx, int dy)
{
    if (m_pBurner)
        m_pBurner->moveBy(dx, dy);
    if (m_pVessel)
        m_pVessel->moveBy(dx, dy);
}

void VLPHobDais::resetLinkPointer(long clear)
{
    VLPUtensil::resetLinkPointer(clear);
    if (clear) {
        m_pBurner = 0;
        m_pVessel = 0;
        m_pClamped = 0;
        return;
    }
    m_pBurner = findUtensil((long)m_pBurner);
    m_pVessel = findUtensil((long)m_pVessel);
    m_pClamped = findUtensil((long)m_pClamped);
}

VLPHobDais::~VLPHobDais()
{
    s_iNum--;
    freeOriginImages();
}

/* What stands on the ring goes along; so would the burner, by nothing. */
void VLPHobDais::endMoveSelectedPart(int dx, int dy)
{
    QRect r = tryToMoveSelectedPart(dx, dy);
    if (m_part == HDP_TIE_JIA) {
        m_iTieJiaY = r.top();
    } else if (m_part == HDP_TIE_QUAN) {
        int old = m_iTieQuanY;
        m_iTieQuanY = r.top();
        if (m_pVessel)
            m_pVessel->moveBy(0, r.top() - old);
        if (m_pBurner)
            m_pBurner->moveBy(0, 0);
    }
    redraw();
}

/* Where a flame reaches the ring's underside, on the bench. */
QRect VLPHobDais::burningBottomRect()
{
    if (!m_bTieQuan)
        return QRect();
    QRect r(QPoint(STAND_X, 0), QPoint(m_iTieQuanX + s_pImgTieQuan->width(), m_iTieQuanY + 7));
    r.moveBy(m_rect.left(), m_rect.top());
    return r;
}

QRect VLPHobDais::tryToMoveSelectedPart(int, int dy)
{
    if (m_part == HDP_TIE_JIA) {
        int y = m_iTieJiaY + dy;
        int h = s_pImgTieJia->height();
        if (y < 0)
            y = 0;
        if (y > s_pImgBase->height() - h - FOOT_HEIGHT)
            y = s_pImgBase->height() - h - FOOT_HEIGHT;
        int x = m_iTieJiaX;
        if (x < 0)
            x = 0;
        return QRect(x, y, s_pImgTieJia->width(), h);
    }
    if (m_part == HDP_TIE_QUAN) {
        int y = m_iTieQuanY + dy;
        int h = s_pImgTieQuan->height();
        if (y < 0)
            y = 0;
        if (y > s_pImgBase->height() - h - FOOT_HEIGHT)
            y = s_pImgBase->height() - h - FOOT_HEIGHT;
        int x = m_iTieQuanX;
        if (x < 0)
            x = 0;
        return QRect(x, y, s_pImgTieQuan->width(), h);
    }
    return QRect();
}

/* Takes a burner on the foot, or a beaker on the ring. */
long VLPHobDais::tryToLinkSomeUtensil(VLPUtensil* u)
{
    if (!u || u == this)
        return 0;
    int w = m_pImage->width();
    int h = m_pImage->height();
    if (u->getType() != UT_ALCOHOL_BURNER) {
        if (m_bTieQuan) {
            if (u->getType() != UT_BEAKER)
                return 0;
            if (m_pVessel && u != m_pVessel)
                return 0;
            m_pVessel = 0;
            QRect r(QPoint(STAND_X, m_iTieQuanY - 10),
                    QPoint(m_iTieQuanX + s_pImgTieQuan->width() - u->getRect().width() * 2 / 3,
                           m_iTieQuanY + s_pImgTieQuan->height()));
            r.moveBy(m_rect.left(), m_rect.top());
            if (r.contains(u->getRect().bottomLeft())) {
                int y = m_iTieQuanY + 3 + m_rect.top();
                u->moveBy(0, y - u->getRect().bottom());
                m_pVessel = u;
                return 1;
            }
        }
    } else {
        if (m_pBurner && u != m_pBurner)
            return 0;
        m_pBurner = 0;
        QRect r(QPoint(STAND_X, FOOT_Y - 10), QPoint(w - u->getRect().width() * 2 / 3, h));
        r.moveBy(m_rect.left(), m_rect.top());
        if (r.contains(u->getRect().bottomLeft())) {
            int y = m_rect.top() + FOOT_Y;
            u->moveBy(0, y - u->getRect().bottom());
            m_pBurner = u;
            return 1;
        }
    }
    return 0;
}

QRect VLPHobDais::selectedPartRect()
{
    if (m_part == HDP_TIE_JIA) {
        int x = m_iTieJiaX;
        if (x < 0)
            x = 0;
        return QRect(x, m_iTieJiaY, s_pImgTieJia->width(), s_pImgTieJia->height());
    }
    if (m_part == HDP_TIE_QUAN) {
        int x = m_iTieQuanX;
        if (x < 0)
            x = 0;
        return QRect(x, m_iTieQuanY, s_pImgTieQuan->width(), s_pImgTieQuan->height());
    }
    return QRect();
}

long VLPHobDais::selectPart(int x, int y)
{
    do {
        if (m_bTieJia) {
            int left = m_iTieJiaX;
            if (left < 0)
                left = 0;
            QRect r(left, m_iTieJiaY, s_pImgTieJia->width(), s_pImgTieJia->height());
            if (x >= r.left() && x <= r.right() && y >= r.top() && y <= r.bottom()) {
                m_part = HDP_TIE_JIA;
                break;
            }
        }
        if (m_bTieQuan) {
            int left = m_iTieQuanX;
            if (left < 0)
                left = 0;
            QRect r(left, m_iTieQuanY, s_pImgTieQuan->width(), s_pImgTieQuan->height());
            if (x >= r.left() && x <= r.right() && y >= r.top() && y <= r.bottom()) {
                m_part = HDP_TIE_QUAN;
                break;
            }
        }
        m_part = HDP_NONE;
    } while (0);
    return m_part != HDP_NONE;
}

void VLPHobDais::readDataFromStringList(QStringList& list, int& n)
{
    VLPUtensil::readDataFromStringList(list, n);
    m_bTieJia = list[n++].toInt();
    m_bTieQuan = list[n++].toInt();
    m_iTieJiaY = list[n++].toInt();
    m_iTieQuanY = list[n++].toInt();
    m_pBurner = (VLPUtensil*)list[n++].toULong();
    m_pVessel = (VLPUtensil*)list[n++].toULong();
    m_pClamped = (VLPUtensil*)list[n++].toULong();
}

void VLPHobDais::loadOriginImages()
{
    if (!s_pImgBase) {
        s_pImgBase = new QImage;
        loadResImg(*s_pImgBase, "tiejt_d", 1);
    }
    if (!s_pImgTieJia) {
        s_pImgTieJia = new QImage;
        loadResImg(*s_pImgTieJia, "tiejt_tj", 1);
    }
    if (!s_pImgTieQuan) {
        s_pImgTieQuan = new QImage;
        loadResImg(*s_pImgTieQuan, "tiejt_tq", 1);
    }
}

VLPHobDais::VLPHobDais(int x, int y)
    : VLPUtensil(UT_HOB_DAIS, x, y)
{
    s_iNum++;
    loadOriginImages();
    m_bTieJia = 0;
    m_bTieQuan = 1;
    m_iTieJiaX = -4;
    m_iTieJiaY = 32;
    m_iTieQuanX = -4;
    m_iTieQuanY = 116;
    m_part = HDP_NONE;
    m_pBurner = 0;
    m_pVessel = 0;
    m_pClamped = 0;
    redraw();
    mainImageChanged();
}

void VLPHobDais::saveDataToStringList(QStringList& list)
{
    VLPUtensil::saveDataToStringList(list);
    list.append(QString::number(m_bTieJia));
    list.append(QString::number(m_bTieQuan));
    list.append(QString::number(m_iTieJiaY));
    list.append(QString::number(m_iTieQuanY));
    addUtensilToStringList(list, m_pBurner);
    addUtensilToStringList(list, m_pVessel);
    addUtensilToStringList(list, m_pClamped);
}
