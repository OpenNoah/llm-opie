/* vlpspringbalance.cpp -- VLPSpringBalance (vendor 0x4DCF28..0x4DF85C). */

#include "vlpspringbalance.h"
#include "vlptools.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <math.h>
#include <stdlib.h>
#include "nk2pub.h"

#define MAX_NEWTON      5.0
#define NEWTON_PREC     0.1
#define FULL_LENGTH     50.0    /* pixels */
#define THREAD_LENGTH   5       /* pixels */


int     VLPSpringBalance::s_iNum = 0;
QImage* VLPSpringBalance::s_pImgBase = 0;
QImage* VLPSpringBalance::s_pImgHook = 0;

/* Where things hang, relative to the hook's picture, and how near they must
 * be brought (names ours). */
static QPoint s_pntHang(3, 78);
static QSize  s_szNear(8, 8);

/* A tenth of a newton a pixel. */
double VLPSpringBalance::currentPull()
{
    return m_dbCurrentPos * NEWTON_PREC;
}

long VLPSpringBalance::containsPoint(int x, int y)
{
    QRect r = baseRect();
    return x >= r.left() && x <= r.right() && y >= r.top() && y <= r.bottom();
}

/* What hangs is drawn with a thread, except a grapnel. */
void VLPSpringBalance::redraw()
{
    double pos;
    if (m_iStep == STEP_TARGET || m_iStep == STEP_END)
        pos = m_dbTargetPos;
    else if (m_iStep == STEP_START)
        pos = m_dbCurrentPos;
    else
        pos = m_dbSwingPos;

    int w = s_pImgBase->width();
    int hookX = (w - s_pImgHook->width()) / 2;
    int hookY = (int)(pos + 4);
    m_pntHook = QPoint(hookX, hookY);
    int hangX = hookX + s_pntHang.x();
    int hangY = hookY + s_pntHang.y();

    int y = (int)(pos + 15);
    QPixmap pix(w, hookY + s_pImgHook->height() + 5);
    QPainter p(&pix);
    int x = (s_pImgBase->width() - 8) / 2;
    p.setPen(Qt::red);
    p.drawLine(x, y, x + 8, y);
    int bottom;
    if (m_pHang && m_pHang->getType() != UT_GRAPNEL) {
        p.setPen(Qt::black);
        bottom = hangY + THREAD_LENGTH;
        p.drawLine(hangX, hangY, hangX, bottom);
    } else
        bottom = hangY;
    p.end();
    *m_pImage = pix;
    paintTransImage(*s_pImgBase, *m_pImage, 1, 0, 0, -1, -1);
    paintTransImage(*s_pImgHook, *m_pImage, 1, hookX, hookY, -1, -1);
    mainImageChanged();
    if (m_pHang) {
        QRect r = m_pHang->getRect();
        m_pHang->setPosition(QPoint(m_rect.left() + hangX - r.width() / 2, m_rect.top() + bottom));
    }
    m_dbCurrentPos = pos;
}

/* The pull of what hangs, and where the pointer goes. */
void VLPSpringBalance::calNewton()
{
    double old = m_dbNewton;
    if (m_pHang)
        m_dbNewton = m_pHang->weight() * g_dbGravityAccel / 1000;
    else
        m_dbNewton = 0;
    double d = m_dbNewton - old;
    double pos;
    if (m_dbNewton > MAX_NEWTON)
        pos = FULL_LENGTH + 2;
    else
        pos = m_dbNewton * FULL_LENGTH / MAX_NEWTON;
    m_dbTargetPos = pos;
    m_iStep = STEP_START;
    if (fabs(d) < NEWTON_PREC) {
        m_iStep = STEP_END;
    } else if (m_dbNewton > MAX_NEWTON) {
        m_iStep = STEP_SWING;
        m_dbSwingPos = pos;
    } else {
        double swing;
        if (m_dbNewton < NEWTON_PREC) {
            swing = fabs(d) * NEWTON_PREC;
            if (swing > 1)
                swing = 1;
        } else {
            swing = m_dbNewton + d * 0.5;
            if (swing < NEWTON_PREC)
                swing = 0;
        }
        if (swing > MAX_NEWTON)
            m_dbSwingPos = FULL_LENGTH + 2;
        else
            m_dbSwingPos = swing * FULL_LENGTH / MAX_NEWTON;
    }
    redraw();
}

void VLPSpringBalance::linkUtensilChanged()
{
    calNewton();
}

void VLPSpringBalance::someUtensilWillBeRemoved(VLPUtensil* u)
{
    if (!u || u == this)
        return;
    if (u == m_pHang) {
        m_pHang = 0;
        calNewton();
    }
}

void VLPSpringBalance::readDataOK()
{
    calNewton();
}

void VLPSpringBalance::gravityAccelChanged()
{
    calNewton();
}

void VLPSpringBalance::timeChanged(long)
{
    if (m_iStep < STEP_END) {
        m_iStep++;
        redraw();
    }
}

/* From the vessel in which what hangs is immersed. */
void VLPSpringBalance::setCurrentPull(double pull)
{
    if (pull < 0)
        pull = 0;
    else if (pull > MAX_NEWTON)
        pull = MAX_NEWTON;
    m_dbSwingPos = m_dbTargetPos = pull / 0.1;
    m_iStep = STEP_SWING;
    redraw();
}

void VLPSpringBalance::freeOriginImages()
{
    if (s_iNum > 0)
        return;
    if (s_pImgBase) {
        delete s_pImgBase;
        s_pImgBase = 0;
    }
    if (s_pImgHook) {
        delete s_pImgHook;
        s_pImgHook = 0;
    }
}

void VLPSpringBalance::resetLinkPointer(long clear)
{
    VLPUtensil::resetLinkPointer(clear);
    if (clear) {
        m_pHang = 0;
        return;
    }
    m_pHang = findUtensil((long)m_pHang);
}

VLPSpringBalance::~VLPSpringBalance()
{
    s_iNum--;
    freeOriginImages();
}

/* Without the hook. */
QRect VLPSpringBalance::baseRect()
{
    QRect r(QPoint(0, 0), s_pImgBase->size());
    r.moveBy(m_rect.left(), m_rect.top());
    return r;
}

/* What hangs goes along, into or out of a vessel. */
void VLPSpringBalance::positionChanged(int dx, int dy)
{
    if (!m_pHang)
        return;
    m_pHang->moveBy(dx, dy);
    VLPUtensil* old = m_pHang->getSecond();
    toLinkSecondUtensil(m_pHang);
    if (old && !m_pHang->getSecond())
        setCurrentPull(m_pHang->weight() * g_dbGravityAccel / 1000);
}

/* A grapnel, a wood or a stone is hung if the middle of its top is near the
 * hook (or the end of the thread of the one that hangs). */
long VLPSpringBalance::tryToLinkSomeUtensil(VLPUtensil* u)
{
    if (!u || u == this)
        return 0;
    VLPUtensil* old = m_pHang;
    if (old && u != old)
        return 0;
    switch (u->getType()) {
    case UT_GRAPNEL:
    case UT_WOOD:
    case UT_STONE:
        break;
    default:
        return 0;
    }
    QPoint pos(m_rect.left() + m_pntHook.x() + s_pntHang.x(),
               m_rect.top() + m_pntHook.y() + s_pntHang.y());
    QRect hook, thread;
    hook.setSize(s_szNear);
    hook.moveCenter(pos);
    thread.setSize(s_szNear);
    thread.moveCenter(QPoint(pos.x(), pos.y() + THREAD_LENGTH));
    QPoint top(u->getX() + u->getRect().width() / 2, u->getRect().top());
    if (hook.contains(top)
        || (m_pHang && m_pHang->getType() != UT_GRAPNEL && thread.contains(top))) {
        m_pHang = u;
        calNewton();
        return 1;
    }
    m_pHang = 0;
    if (old)
        calNewton();
    return 0;
}

void VLPSpringBalance::readDataFromStringList(QStringList& list, int& n)
{
    VLPUtensil::readDataFromStringList(list, n);
    m_rect.rTop() = list[n++].toInt();
    m_dbNewton = list[n++].toDouble();
    m_dbTargetPos = list[n++].toDouble();
    m_dbSwingPos = list[n++].toDouble();
    m_dbCurrentPos = list[n++].toDouble();
    m_iStep = list[n++].toInt();
    m_pHang = (VLPUtensil*)(long)list[n++].toInt();
}

void VLPSpringBalance::saveDataToStringList(QStringList& list)
{
    VLPUtensil::saveDataToStringList(list);
    list.append(QString::number(m_rect.top()));
    list.append(QString::number(m_dbNewton));
    list.append(QString::number(m_dbTargetPos));
    list.append(QString::number(m_dbSwingPos));
    list.append(QString::number(m_dbCurrentPos));
    list.append(QString::number(m_iStep));
    addUtensilToStringList(list, m_pHang);
}

void VLPSpringBalance::loadOriginImages()
{
    if (!s_pImgBase) {
        s_pImgBase = new QImage;
        loadResImg(*s_pImgBase, "tanhc", 1);
        s_pImgHook = new QImage;
        loadResImg(*s_pImgHook, "tanhc_g", 1);
    }
}

VLPSpringBalance::VLPSpringBalance(int x, int y)
    : VLPUtensil(UT_SPRING_BALANCE, x, y)
{
    s_iNum++;
    loadOriginImages();
    m_dbNewton = 0;
    m_pHang = 0;
    m_dbCurrentPos = 0;
    calNewton();
}
