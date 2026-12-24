/* vlppulleygroup.cpp -- VLPPulleyGroup (vendor 0x4EE300..0x4F39C0). */

#include "vlppulleygroup.h"
#include "vlpgrapnel.h"
#include "vlptools.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <qfontmetrics.h>
#include <qobject.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "nk2pub.h"

#define HAND_RADIUS 3       /* pixels */
#define DEFAULT_ROPE_LENGTH 0.3
#define DEFAULT_ROPE_ANGLE  (PI / 12)
#define DEFAULT_DISTANCE    15


int     VLPPulleyGroup::s_iNum = 0;
QImage* VLPPulleyGroup::s_pImgWoodBox = 0;
QImage* VLPPulleyGroup::s_pImgIronBox = 0;
QImage* VLPPulleyGroup::s_pImgWaterBarrel = 0;
QImage* VLPPulleyGroup::s_pImgDing0 = 0;
QImage* VLPPulleyGroup::s_pImgDing1 = 0;
QImage* VLPPulleyGroup::s_pImgDing2 = 0;
QImage* VLPPulleyGroup::s_pImgDong0 = 0;
QImage* VLPPulleyGroup::s_pImgDong1 = 0;
QImage* VLPPulleyGroup::s_pImgDong2 = 0;
QImage* VLPPulleyGroup::s_pImgHook = 0;
QImage* VLPPulleyGroup::s_pImgCeiling = 0;

/* In grams. */
static const int HEAVY_WEIGHT[PHT_COUNT] = { 0, 200000, 500000, 20000 };

/* The axes in the blocks' pictures and how near a grapnel must be brought to
 * the hook (names ours): the one fixed pulley, a fixed block of one, the two
 * wheels of a fixed block of two, and the same of the movable ones. */
static QPoint s_pntDing0(18, 18);
static QPoint s_pntDing1(18, 17);
static QPoint s_pntDing2(18, 17);
static QPoint s_pntDing2Low(18, 38);
static QPoint s_pntDong0(10, 9);
static QPoint s_pntDong1(10, 17);
static QPoint s_pntDong2(10, 37);
static QPoint s_pntDong2High(10, 16);
static QSize  s_szNear(8, 8);

void VLPPulleyGroup::setPulleyType(PULLEY_GROUP_TYPE type)
{
    if (m_type != type) {
        m_type = type;
        m_dbRopeLength = DEFAULT_ROPE_LENGTH;
    }
}

void VLPPulleyGroup::setHeavyType(PULLEY_HEAVY_TYPE type)
{
    m_heavy = type;
}

void VLPPulleyGroup::setMachineEfficiency(double percent)
{
    m_dbEfficiency = percent;
}

void VLPPulleyGroup::setShowLinePull(long show)
{
    m_bShowPull = show;
}

void VLPPulleyGroup::setImmobilePulleyNum(int n)
{
    m_iImmobileNum = n;
}

void VLPPulleyGroup::setMobilePulleyNum(int n)
{
    m_iMobileNum = n;
}

void VLPPulleyGroup::gravityAccelChanged()
{
    attrChanged();
}

void VLPPulleyGroup::linkUtensilChanged()
{
    attrChanged();
}

void VLPPulleyGroup::someUtensilWillBeRemoved(VLPUtensil* u)
{
    if (m_pHang == u) {
        m_pHang = 0;
        attrChanged();
    }
}

/* ding, dong: the blocks' places. */
QPoint VLPPulleyGroup::getRopeDotsPoint(const QPoint& ding, const QPoint& dong, int dingNum, int dongNum,
                                        GROUP_ROPE_DOT_TYPE dot)
{
    switch (dot) {
    case GRD_DING_HOOK: {
        QImage* img = dingNum == 1 ? s_pImgDing1 : s_pImgDing2;
        return QPoint(ding.x() + img->width() / 2, ding.y() + img->height());
    }
    case GRD_DING_LEFT: {
        QPoint p;
        if (dingNum == 1)
            p = s_pntDing1;
        else
            p = s_pntDing2;
        return QPoint(p.x() + -10 + ding.x(), p.y() + ding.y());
    }
    case GRD_DING_RIGHT: {
        QPoint p;
        if (dingNum == 1)
            p = s_pntDing1;
        else
            p = s_pntDing2;
        return QPoint(ding.x() + 10 + p.x(), p.y() + ding.y());
    }
    case GRD_DING2_LEFT:
        return QPoint(s_pntDing2Low.x() + -8 + ding.x(), ding.y() + s_pntDing2Low.y());
    case GRD_DING2_RIGHT:
        return QPoint(s_pntDing2Low.x() + 8 + ding.x(), ding.y() + s_pntDing2Low.y());
    case GRD_DONG_HOOK: {
        QImage* img = dongNum == 1 ? s_pImgDong1 : s_pImgDong2;
        return QPoint(dong.x() + img->width() / 2, dong.y());
    }
    case GRD_DONG_LEFT: {
        QPoint p;
        if (dongNum == 1)
            p = s_pntDong1;
        else
            p = s_pntDong2;
        return QPoint(p.x() + -10 + dong.x(), p.y() + dong.y());
    }
    case GRD_DONG_RIGHT: {
        QPoint p;
        if (dongNum == 1)
            p = s_pntDong1;
        else
            p = s_pntDong2;
        return QPoint(dong.x() + 10 + p.x(), p.y() + dong.y());
    }
    case GRD_DONG2_LEFT:
        return QPoint(s_pntDong2High.x() + -8 + dong.x(), dong.y() + s_pntDong2High.y());
    case GRD_DONG2_RIGHT:
        return QPoint(s_pntDong2High.x() + 8 + dong.x(), dong.y() + s_pntDong2High.y());
    default:
        return QPoint(0, 0);
    }
}

/* From the weight in grams; the efficiency is in percent. */
void VLPPulleyGroup::calLinePull()
{
    double w = 0;
    w += HEAVY_WEIGHT[m_heavy];
    if (m_pHang)
        w += m_pHang->weight();
    m_dbLinePull = w * g_dbGravityAccel / 10 / m_dbEfficiency;
    if (m_type == PGT_IMMOBILE) {
    } else if (m_type == PGT_MOBILE) {
        m_dbLinePull = m_dbLinePull / 2;
    } else if (m_type == PGT_GROUP) {
        if (m_iDirY == 1)
            m_dbLinePull = m_dbLinePull / (m_iRopeNum - 1);
        else
            m_dbLinePull = m_dbLinePull / m_iRopeNum;
    }
    m_dbLinePull = getNumPrec(m_dbLinePull, 1);
}

QRect VLPPulleyGroup::baseRect()
{
    QRect r = m_rectBase;
    r.moveBy(m_rect.left(), m_rect.top());
    return r;
}

void VLPPulleyGroup::positionChanged(int dx, int dy)
{
    if (m_pHang)
        m_pHang->moveBy(dx, dy);
}

void VLPPulleyGroup::freeOriginImages()
{
    if (s_iNum > 0)
        return;
    if (s_pImgWoodBox) {
        delete s_pImgWoodBox;
        s_pImgWoodBox = 0;
    }
    if (s_pImgIronBox) {
        delete s_pImgIronBox;
        s_pImgIronBox = 0;
    }
    if (s_pImgWaterBarrel) {
        delete s_pImgWaterBarrel;
        s_pImgWaterBarrel = 0;
    }
    if (s_pImgDing0) {
        delete s_pImgDing0;
        s_pImgDing0 = 0;
    }
    if (s_pImgDing1) {
        delete s_pImgDing1;
        s_pImgDing1 = 0;
    }
    if (s_pImgDing2) {
        delete s_pImgDing2;
        s_pImgDing2 = 0;
    }
    if (s_pImgDong0) {
        delete s_pImgDong0;
        s_pImgDong0 = 0;
    }
    if (s_pImgDong1) {
        delete s_pImgDong1;
        s_pImgDong1 = 0;
    }
    if (s_pImgDong2) {
        delete s_pImgDong2;
        s_pImgDong2 = 0;
    }
    if (s_pImgHook) {
        delete s_pImgHook;
        s_pImgHook = 0;
    }
    if (s_pImgCeiling) {
        delete s_pImgCeiling;
        s_pImgCeiling = 0;
    }
}

void VLPPulleyGroup::resetLinkPointer(long clear)
{
    VLPUtensil::resetLinkPointer(clear);
    if (clear) {
        m_pHang = 0;
        return;
    }
    m_pHang = findUtensil((long)m_pHang);
}

/* keep: the hand and the movable block stay where they are. */
void VLPPulleyGroup::setRopeDots(GROUP_ROPE_DOT_TYPE* dots, int num, long keep)
{
    if (!dots)
        return;
    if (num > ROPE_DOTS)
        num = ROPE_DOTS;
    else if (num <= 0)
        return;
    int i;
    long same = 1;
    for (i = 0; i < num; i++) {
        if (m_dots[i] != dots[i]) {
            same = 0;
            break;
        }
    }
    if (same)
        return;
    if (!keep) {
        m_iDistance = DEFAULT_DISTANCE;
        m_iHandX = -1;
        m_dbRopeAngle = DEFAULT_ROPE_ANGLE;
    }
    memcpy(m_dots, dots, num * sizeof(GROUP_ROPE_DOT_TYPE));
    for (i = 0; i < ROPE_DOTS; i++)
        if (m_dots[i] == GRD_NONE)
            break;
    if (i > 0) {
        GROUP_ROPE_DOT_TYPE last = m_dots[i - 1];
        if (last >= GRD_DONG_HOOK && last <= GRD_DONG2_RIGHT)
            m_iDirY = -1;
        else
            m_iDirY = 1;
        if (last == GRD_DING_LEFT || last == GRD_DING2_LEFT || last == GRD_DONG_LEFT || last == GRD_DONG2_LEFT)
            m_iDirX = -1;
        else
            m_iDirX = 1;
    }
    m_iRopeNum = (i + 1) / 2;
    m_iHandX = -1;
}

void VLPPulleyGroup::getRopeDots(GROUP_ROPE_DOT_TYPE** dots, int num)
{
    if (!dots || !*dots)
        return;
    if (num > ROPE_DOTS)
        num = ROPE_DOTS;
    memcpy(*dots, m_dots, num * sizeof(GROUP_ROPE_DOT_TYPE));
}

VLPPulleyGroup::~VLPPulleyGroup()
{
    s_iNum--;
    freeOriginImages();
}

void VLPPulleyGroup::readDataOK()
{
    m_pntHook = QPoint(0, 0);
    attrChanged();
}

QRect VLPPulleyGroup::selectedPartRect()
{
    if (!m_bSelected)
        return QRect();
    return m_rectHand;
}

/* Takes a grapnel at the hook. */
long VLPPulleyGroup::tryToLinkSomeUtensil(VLPUtensil* u)
{
    if (!u || u == this)
        return 0;
    VLPUtensil* old = m_pHang;
    if (old && u != old)
        return 0;
    m_pHang = 0;
    if (u->getType() == UT_GRAPNEL) {
        VLPGrapnel* g = (VLPGrapnel*)u;
        QPoint top = g->topHookPoint() + u->getRect().topLeft();
        QPoint hook = m_pntHook + m_rect.topLeft();
        QRect r;
        r.setSize(s_szNear);
        r.moveCenter(hook);
        if (r.contains(top)) {
            m_pHang = u;
            u->setPosition(hook - g->topHookPoint());
            attrChanged();
            return 1;
        }
    }
    if (old)
        attrChanged();
    return 0;
}

long VLPPulleyGroup::selectPart(int x, int y)
{
    m_bSelected = x >= m_rectHand.left() && x <= m_rectHand.right()
                  && y >= m_rectHand.top() && y <= m_rectHand.bottom();
    return m_bSelected;
}

long VLPPulleyGroup::containsPoint(int x, int y)
{
    QRect r = baseRect();
    if (x >= r.left() && x <= r.right() && y >= r.top() && y <= r.bottom())
        return 1;
    QRect hand = m_rectHand;
    hand.moveBy(m_rect.left(), m_rect.top());
    return x >= hand.left() && x <= hand.right() && y >= hand.top() && y <= hand.bottom();
}

/* The hand moves up and down only; in a group the rope keeps between touching
 * the block and its greatest length. */
QRect VLPPulleyGroup::tryToMoveSelectedPart(int, int dy)
{
    int y = (m_rectHand.top() + m_rectHand.bottom()) / 2 + dy;
    int y0 = m_pntRope.y();
    if (m_type == PGT_IMMOBILE) {
        if (y < y0 + 10)
            y = y0 + 10;
        else if ((int)fabs((double)(y - y0)) > 90)
            y = y0 + 90;
    } else if (m_type == PGT_MOBILE) {
        int bottom = m_pntDing.y() + s_pImgCeiling->height();
        if (y < bottom - 80)
            y = bottom - 80;
        else if (y > bottom + 80)
            y = bottom + 80;
    } else {
        int x = (m_rectHand.left() + m_rectHand.right()) / 2;
        int a = (int)fabs((double)(x - m_pntRope.x()));
        int b = (int)fabs((double)(m_iAxisX - x));
        int max = m_iRopeNum * 15 + 60;
        a = a * a;
        int y1 = y0 + (int)sqrt((double)(b * b - a)) * m_iDirY;
        int y2 = y0 + (int)sqrt((double)(max * max - a)) * m_iDirY;
        if (y1 > y2) {
            int t = y1;
            y1 = y2;
            y2 = t;
        }
        if (y < y1)
            y = y1;
        else if (y > y2)
            y = y2;
    }
    QRect r = m_rectHand;
    r.moveCenter(QPoint((r.left() + r.right()) / 2, y));
    return r;
}

/* The vendor frees the array with `delete`. */
void VLPPulleyGroup::readDataFromStringList(QStringList& list, int& n)
{
    VLPUtensil::readDataFromStringList(list, n);
    m_type = (PULLEY_GROUP_TYPE)list[n++].toULong();
    m_heavy = (PULLEY_HEAVY_TYPE)list[n++].toULong();
    m_dbEfficiency = list[n++].toDouble();
    m_bShowPull = list[n++].toInt();
    m_dbRopeLength = list[n++].toDouble();
    m_dbRopeAngle = list[n++].toDouble();
    m_iImmobileNum = list[n++].toInt();
    m_iMobileNum = list[n++].toInt();
    int num = list[n++].toInt();
    GROUP_ROPE_DOT_TYPE* dots = new GROUP_ROPE_DOT_TYPE[num];
    memset(dots, 0, num * sizeof(GROUP_ROPE_DOT_TYPE));
    for (int i = 0; i < num; i++)
        dots[i] = (GROUP_ROPE_DOT_TYPE)list[n++].toULong();
    setRopeDots(dots, num, 1);
    if (dots)
        delete dots;
    m_iDistance = list[n++].toInt();
    m_iHandX = list[n++].toInt();
    m_pHang = (VLPUtensil*)list[n++].toULong();
}

/* A rope through a fixed and a movable block. */
void VLPPulleyGroup::redrawGroup()
{
    QString text = QObject::tr("\xb4\xf3\xd4\xbc%1\xc5\xa3\xb6\xd9"  /* 大约%1牛顿 */).arg(m_dbLinePull);
    QImage* heavy = 0;
    if (m_heavy == PHT_WOOD_BOX)
        heavy = s_pImgWoodBox;
    else if (m_heavy == PHT_IRON_BOX)
        heavy = s_pImgIronBox;
    else if (m_heavy == PHT_WATER_BARREL)
        heavy = s_pImgWaterBarrel;
    int heavyW = 0, heavyH = 0;
    if (heavy) {
        heavyW = heavy->width();
        heavyH = heavy->height();
    }
    QImage* ding = m_iImmobileNum == 2 ? s_pImgDing2 : s_pImgDing1;
    QImage* dong = m_iMobileNum == 2 ? s_pImgDong2 : s_pImgDong1;
    int length = (int)(m_dbRopeLength * 200);
    int n;
    for (n = 0; n < ROPE_DOTS; n++)
        if (m_dots[n] == GRD_NONE)
            break;
    int axis = ding->width() / 2;
    QPoint pntDing(0, 0);
    QPoint pntDong(axis - dong->width() / 2, ding->height() + m_iDistance);
    m_pntDing = pntDing;
    m_pntDong = pntDong;
    int x0 = 0, y0 = 0, x1 = 0, y1 = 0;     /* the hand's end */
    if (n > 0) {
        QPoint start = getRopeDotsPoint(m_pntDing, m_pntDong, m_iImmobileNum, m_iMobileNum, m_dots[n - 1]);
        x1 = start.x() + (int)(length * sin(m_dbRopeAngle)) * m_iDirX;
        y1 = start.y() + (int)(length * cos(m_dbRopeAngle)) * m_iDirY;
        int dx = x1 - HAND_RADIUS < 0 ? HAND_RADIUS - x1 : 0;
        int dy = y1 - HAND_RADIUS < 0 ? HAND_RADIUS - y1 : 0;
        x0 = start.x() + dx;
        y0 = start.y() + dy;
        x1 += dx;
        y1 += dy;
        axis += dx;
        pntDing += QPoint(dx, dy);
        pntDong += QPoint(dx, dy);
        m_pntDing = pntDing;
        m_pntDong = pntDong;
        if (m_iHandX < 0)
            m_iHandX = x1;
        x1 = m_iHandX;
    }
    int bottom = pntDong.y() + dong->height();
    QPoint pntHeavy(axis - heavyW / 2, bottom + 5);
    int textX = pntDing.x() + ding->width();
    int textY = pntDing.y() + QFontMetrics(m_font).height();
    m_rectBase = QRect(pntDing, QPoint(pntDing.x() + ding->width(), bottom));
    m_rectHand.setRect(x1 - HAND_RADIUS, y1 - HAND_RADIUS, 2 * HAND_RADIUS, 2 * HAND_RADIUS);
    m_pntRope = QPoint(x0, y0);
    m_iAxisX = axis;
    m_pntHook = QPoint(axis, bottom);

    int w = textX + 1 + QFontMetrics(m_font).width(text);
    int h = pntHeavy.y() + heavyH;
    if (h < y1 + HAND_RADIUS)
        h = y1 + HAND_RADIUS;
    QPixmap pix(w, h);
    pix.fill(Qt::white);
    QPainter p(&pix);
    p.setPen(Qt::black);
    p.drawImage(pntDing, *ding);
    p.drawImage(pntDong, *dong);
    if (m_bShowPull) {
        p.setFont(m_font);
        p.drawText(textX, textY, text);
    }
    if (heavy) {
        p.drawLine(axis, bottom, axis, pntHeavy.y());
        p.drawImage(pntHeavy, *heavy);
    }
    /* Every second piece goes around a wheel and is not drawn. */
    QPoint from = getRopeDotsPoint(m_pntDing, m_pntDong, m_iImmobileNum, m_iMobileNum, m_dots[0]);
    int i;
    for (i = 0; i < ROPE_DOTS - 1; i++) {
        if (m_dots[i + 1] == GRD_NONE)
            break;
        QPoint to = getRopeDotsPoint(m_pntDing, m_pntDong, m_iImmobileNum, m_iMobileNum, m_dots[i + 1]);
        if (i % 2 == 0)
            p.drawLine(from.x(), from.y(), to.x(), to.y());
        from = to;
    }
    if (i > 0) {
        p.drawLine(x0, y0, x1, y1);
        p.setBrush(Qt::black);
        p.drawEllipse(m_rectHand);
    }
    p.end();
    *m_pImage = pix;
    transResImg(*m_pImage, Qt::white, 0);
}

/* The rope goes from the ceiling around the movable pulley up to the hand. */
void VLPPulleyGroup::redrawMobile()
{
    QString text = QObject::tr("\xb4\xf3\xd4\xbc%1\xc5\xa3\xb6\xd9"  /* 大约%1牛顿 */).arg(m_dbLinePull);
    QImage* heavy = 0;
    if (m_heavy == PHT_WOOD_BOX)
        heavy = s_pImgWoodBox;
    else if (m_heavy == PHT_IRON_BOX)
        heavy = s_pImgIronBox;
    else if (m_heavy == PHT_WATER_BARREL)
        heavy = s_pImgWaterBarrel;
    int heavyW = 0, heavyH = 0;
    if (heavy) {
        heavyW = heavy->width();
        heavyH = heavy->height();
    }
    int length = (int)(m_dbRopeLength * 100);
    int rest = 100 - length;
    int top = rest + s_pImgCeiling->height() - length - HAND_RADIUS;
    QPoint pntCeiling(0, top > 0 ? 0 : -top);
    int x = s_pImgCeiling->width() / 2;
    int y0 = pntCeiling.y() + s_pImgCeiling->height();
    int axis = x + 10;
    int y1 = rest + y0;
    QPoint pntDong(axis - s_pntDong0.x(), y1 - s_pntDong0.y());
    int bottom = pntDong.y() + s_pImgDong0->height();
    QPoint pntHeavy(axis - heavyW / 2, bottom + 5);
    int handX = x + 20;
    int handY = y1 - length;
    int textX = x + 26;
    int textY = handY + QFontMetrics(m_font).height();
    int w = textX + 1 + QFontMetrics(m_font).width(text);
    int h = pntHeavy.y() + heavyH;
    m_rectBase = QRect(pntCeiling, QPoint(textX, bottom));
    m_rectHand.setRect(handX - HAND_RADIUS, handY - HAND_RADIUS, 2 * HAND_RADIUS, 2 * HAND_RADIUS);
    m_pntDing = pntCeiling;
    m_pntRope = QPoint(handX, y1);
    m_pntHook = QPoint(axis, bottom);

    QPixmap pix(w, h);
    pix.fill(Qt::white);
    QPainter p(&pix);
    p.setPen(Qt::black);
    p.drawImage(pntCeiling, *s_pImgCeiling);
    p.drawImage(pntDong, *s_pImgDong0);
    p.drawLine(x, y0, x, y1);
    p.drawLine(handX, handY, handX, y1);
    p.setBrush(Qt::black);
    p.drawEllipse(m_rectHand);
    if (m_bShowPull) {
        p.setFont(m_font);
        p.drawText(textX, textY, text);
    }
    if (heavy) {
        p.drawLine(axis, bottom, axis, pntHeavy.y());
        p.drawImage(pntHeavy, *heavy);
    }
    p.end();
    *m_pImage = pix;
    transResImg(*m_pImage, Qt::white, 0);
}

/* The load at the left, the hand at the right of the pulley. */
void VLPPulleyGroup::redrawImmobile()
{
    QString text = QObject::tr("\xb4\xf3\xd4\xbc%1\xc5\xa3\xb6\xd9"  /* 大约%1牛顿 */).arg(m_dbLinePull);
    QImage* heavy = 0;
    if (m_heavy == PHT_WOOD_BOX)
        heavy = s_pImgWoodBox;
    else if (m_heavy == PHT_IRON_BOX)
        heavy = s_pImgIronBox;
    else if (m_heavy == PHT_WATER_BARREL)
        heavy = s_pImgWaterBarrel;
    int heavyW = 0, heavyH = 0;
    if (heavy) {
        heavyW = heavy->width();
        heavyH = heavy->height();
    }
    int length = (int)(m_dbRopeLength * 100);
    int rest = 100 - length;
    int left = s_pntDing0.x() - heavyW / 2 - 10;
    QPoint pntDing(left > 0 ? 0 : -left, 0);
    int x = pntDing.x() + s_pntDing0.x();
    int y = pntDing.y() + s_pntDing0.y();
    int x0 = x - 10;
    int hookY = rest + y;
    QPoint pntHook(x0 - s_pImgHook->width() / 2, hookY);
    int bottom = hookY + s_pImgHook->height();
    QPoint pntHeavy(x0 - heavyW / 2, bottom + 5);
    int textX = x + 16;
    int x1 = x + 10;
    int handY = y + length;
    int w = textX + 1 + QFontMetrics(m_font).width(text);
    int h = pntHeavy.y() + heavyH;
    if (h < handY + HAND_RADIUS)
        h = handY + HAND_RADIUS;
    m_rectBase = QRect(pntDing, QPoint(pntDing.x() + s_pImgDing0->width(), bottom));
    m_rectHand.setRect(x1 - HAND_RADIUS, handY - HAND_RADIUS, 2 * HAND_RADIUS, 2 * HAND_RADIUS);
    m_pntDing = pntDing;
    m_pntRope = QPoint(x1, y);
    m_pntHook = QPoint(x0, bottom);

    QPixmap pix(w, h);
    pix.fill(Qt::white);
    QPainter p(&pix);
    p.drawImage(pntDing, *s_pImgDing0);
    p.setPen(Qt::black);
    p.drawLine(x1, y, x1, handY);
    p.setBrush(Qt::black);
    p.drawEllipse(m_rectHand);
    p.setPen(Qt::black);
    p.drawLine(x0, y, x0, hookY);
    p.drawImage(pntHook, *s_pImgHook);
    if (m_bShowPull) {
        p.setFont(m_font);
        p.drawText(textX, handY, text);
    }
    if (heavy) {
        p.drawLine(x0, bottom, x0, pntHeavy.y());
        p.drawImage(pntHeavy, *heavy);
    }
    p.end();
    *m_pImage = pix;
    transResImg(*m_pImage, Qt::white, 0);
}

/* The fixed block stays where it is on the bench; what hangs follows the
 * hook. */
void VLPPulleyGroup::redraw()
{
    QPoint ding = m_pntDing;
    QPoint hook = m_pntHook;
    if (m_type == PGT_IMMOBILE)
        redrawImmobile();
    else if (m_type == PGT_MOBILE)
        redrawMobile();
    else if (m_type == PGT_GROUP)
        redrawGroup();
    if (hook.isNull()) {
        mainImageChanged();
    } else {
        int dx = ding.x() - m_pntDing.x();
        int dy = ding.y() - m_pntDing.y();
        m_rect.moveBy(dx, dy);
        m_rect.setSize(m_pImage->size());
        if (m_pHang)
            m_pHang->moveBy(dx + (m_pntHook.x() - hook.x()), dy + (m_pntHook.y() - hook.y()));
    }
}

/* In a group the movable block moves with the hand. */
void VLPPulleyGroup::endMoveSelectedPart(int dx, int dy)
{
    QRect r = tryToMoveSelectedPart(dx, dy);
    int y = (r.top() + r.bottom()) / 2;
    int y0 = m_pntRope.y();
    if (m_type == PGT_IMMOBILE) {
        m_dbRopeLength = (int)fabs((double)(y - y0)) / 100.0;
    } else if (m_type == PGT_MOBILE) {
        m_dbRopeLength = (int)fabs((double)(y - (y0 + (y - (m_rectHand.top() + m_rectHand.bottom()) / 2) / 2))) / 100.0;
    } else {
        int b = (int)fabs((double)(y0 - y));
        int a = (int)fabs((double)((r.left() + r.right()) / 2 - m_pntRope.x()));
        int old = (int)(m_dbRopeLength * 200);
        int length = (int)sqrt((double)(a * a + b * b));
        m_dbRopeLength = length / 200.0;
        m_iDistance += (old - length) / m_iRopeNum;
        m_dbRopeAngle = asin(a / (double)length);
    }
    redraw();
}

void VLPPulleyGroup::attrChanged()
{
    calLinePull();
    redraw();
    VLPUtensil::attrChanged();
}

void VLPPulleyGroup::saveDataToStringList(QStringList& list)
{
    VLPUtensil::saveDataToStringList(list);
    list.append(QString::number((int)m_type));
    list.append(QString::number((int)m_heavy));
    list.append(QString::number(m_dbEfficiency));
    list.append(QString::number(m_bShowPull));
    list.append(QString::number(m_dbRopeLength));
    list.append(QString::number(m_dbRopeAngle));
    list.append(QString::number(m_iImmobileNum));
    list.append(QString::number(m_iMobileNum));
    list.append(QString::number(ROPE_DOTS));
    for (int i = 0; i < ROPE_DOTS; i++)
        list.append(QString::number((int)m_dots[i]));
    list.append(QString::number(m_iDistance));
    list.append(QString::number(m_iHandX));
    addUtensilToStringList(list, m_pHang);
}

void VLPPulleyGroup::loadOriginImages()
{
    if (s_iNum > 1)
        return;
    s_pImgWoodBox = new QImage;
    s_pImgIronBox = new QImage;
    s_pImgWaterBarrel = new QImage;
    s_pImgDing0 = new QImage;
    s_pImgDing1 = new QImage;
    s_pImgDing2 = new QImage;
    s_pImgDong0 = new QImage;
    s_pImgDong1 = new QImage;
    s_pImgDong2 = new QImage;
    s_pImgHook = new QImage;
    s_pImgCeiling = new QImage;
    loadResImg(*s_pImgWoodBox, "f_hl_mu", 0);
    loadResImg(*s_pImgIronBox, "f_hl_tie", 0);
    loadResImg(*s_pImgWaterBarrel, "f_hl_ton", 0);
    loadResImg(*s_pImgDing0, "hl_ding0", 0);
    loadResImg(*s_pImgDing1, "hl_ding1", 0);
    loadResImg(*s_pImgDing2, "hl_ding2", 0);
    loadResImg(*s_pImgDong0, "hl_dong0", 0);
    loadResImg(*s_pImgDong1, "hl_dong1", 0);
    loadResImg(*s_pImgDong2, "hl_dong2", 0);
    loadResImg(*s_pImgHook, "hl_g", 0);
    loadResImg(*s_pImgCeiling, "hl_sline", 0);
}

VLPPulleyGroup::VLPPulleyGroup(int x, int y)
    : VLPUtensil(UT_PULLEY_GROUP, x, y)
{
    s_iNum++;
    loadOriginImages();
    m_type = PGT_IMMOBILE;
    m_heavy = PHT_NONE;
    m_dbEfficiency = 100;
    m_bShowPull = 1;
    m_pHang = 0;
    m_iImmobileNum = 1;
    m_iMobileNum = 1;
    m_dbRopeAngle = 0;
    m_bSelected = 0;
    memset(m_dots, 0, sizeof(m_dots));
    m_font = QFont("noah", 12);
    m_iHandX = -1;
    m_dbRopeLength = DEFAULT_ROPE_LENGTH;
    m_iDistance = DEFAULT_DISTANCE;
    m_iDirX = 1;
    m_iDirY = 1;
    m_iRopeNum = 0;
    m_iAxisX = 0;
    m_dbLinePull = 0;
    m_pntHook = QPoint(0, 0);
    redraw();
}
