/* vlpgrapnel.cpp -- VLPGrapnel (vendor 0x4F3C20..0x4F5760). */

#include "vlpgrapnel.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <qfontmetrics.h>
#include <stdlib.h>
#include "nk2pub.h"

#define MIN_WEIGHT  5.0
#define MAX_WEIGHT  500.0


int     VLPGrapnel::s_iNum = 0;
QImage* VLPGrapnel::s_pImgOrigin = 0;

/* The hooks in the picture and how near things must be brought (names
 * ours). */
static QPoint s_pntTopHook(10, 1);
static QPoint s_pntBottomHook(10, 19);
static QSize  s_szNear(8, 5);

QPoint VLPGrapnel::topHookPoint()
{
    return s_pntTopHook;
}

void VLPGrapnel::someUtensilWillBeRemoved(VLPUtensil* u)
{
    if (m_pHang == u) {
        m_pHang = 0;
        linkUtensilChanged();
    }
}

/* With what hangs on it. */
double VLPGrapnel::weight()
{
    if (m_pHang)
        return m_dbWeight + m_pHang->weight();
    return m_dbWeight;
}

double VLPGrapnel::netWeight()
{
    return m_dbWeight;
}

void VLPGrapnel::setWeight(double w)
{
    m_dbWeight = w;
    if (m_dbWeight < MIN_WEIGHT)
        m_dbWeight = MIN_WEIGHT;
    else if (m_dbWeight > MAX_WEIGHT)
        m_dbWeight = MAX_WEIGHT;
}

void VLPGrapnel::freeOriginImages()
{
    if (s_iNum > 0)
        return;
    if (s_pImgOrigin) {
        delete s_pImgOrigin;
        s_pImgOrigin = 0;
    }
}

void VLPGrapnel::positionChanged(int dx, int dy)
{
    if (m_pHang)
        m_pHang->moveBy(dx, dy);
}

void VLPGrapnel::resetLinkPointer(long clear)
{
    VLPUtensil::resetLinkPointer(clear);
    if (clear) {
        m_pHang = 0;
        return;
    }
    m_pHang = findUtensil((long)m_pHang);
}

void VLPGrapnel::linkUtensilChanged()
{
    VLPUtensil::attrChanged();
}

VLPGrapnel::~VLPGrapnel()
{
    s_iNum--;
    freeOriginImages();
}

/* The vendor does not look at u's type: anything is taken for a grapnel
 * (topHookPoint() uses no member). */
long VLPGrapnel::tryToLinkSomeUtensil(VLPUtensil* u)
{
    if (!u || u == this)
        return 0;
    VLPUtensil* old = m_pHang;
    if (old && u != old)
        return 0;
    VLPGrapnel* g = (VLPGrapnel*)u;
    m_pHang = 0;
    QPoint top = g->topHookPoint() + u->getRect().topLeft();
    QPoint hook = m_rect.topLeft() + s_pntBottomHook;
    QRect r;
    r.setSize(s_szNear);
    r.moveCenter(hook);
    if (r.contains(top)) {
        m_pHang = u;
        u->setPosition(hook - g->topHookPoint());
        linkUtensilChanged();
        return 1;
    }
    if (!m_pHang && old)
        linkUtensilChanged();
    return 0;
}

void VLPGrapnel::readDataFromStringList(QStringList& list, int& n)
{
    VLPUtensil::readDataFromStringList(list, n);
    m_dbWeight = list[n++].toDouble();
    setWeight(m_dbWeight);
    m_pHang = (VLPUtensil*)(long)list[n++].toInt();
}

void VLPGrapnel::loadOriginImages()
{
    if (!s_pImgOrigin) {
        s_pImgOrigin = new QImage;
        loadResImg(*s_pImgOrigin, "gouma", 1);
    }
}

void VLPGrapnel::saveDataToStringList(QStringList& list)
{
    VLPUtensil::saveDataToStringList(list);
    list.append(QString::number(m_dbWeight));
    addUtensilToStringList(list, m_pHang);
}

/* Its weight is written in its middle. */
void VLPGrapnel::redraw()
{
    QPixmap pix(s_pImgOrigin->size());
    QPainter p(&pix);
    QFont font("noah", 12);
    p.setFont(font);
    QFontMetrics fm(font);
    QString text = QString::number(m_dbWeight);
    int x = (pix.width() - fm.width(text)) / 2;
    int y = (pix.height() - fm.height()) / 2 + fm.height() - 2;
    p.setPen(Qt::black);
    p.drawText(x, y, text);
    p.end();
    *m_pImage = pix;
    paintTransImage(*s_pImgOrigin, *m_pImage, 1, 0, 0, -1, -1);
}

void VLPGrapnel::readDataOK()
{
    redraw();
}

void VLPGrapnel::attrChanged()
{
    redraw();
    VLPUtensil::attrChanged();
}

VLPGrapnel::VLPGrapnel(int x, int y)
    : VLPUtensil(UT_GRAPNEL, x, y)
{
    s_iNum++;
    loadOriginImages();
    m_dbWeight = 50;
    m_pHang = 0;
    redraw();
    mainImageChanged();
}
