/* vlpthermometer.cpp -- VLPThermometer (vendor 0x4E05B0..0x4E4360). */

#include "vlpthermometer.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <qfontmetrics.h>
#include <stdio.h>
#include <stdlib.h>
#include "nk2pub.h"

#define BULB_X      4       /* pixels, relative to the thermometer */
#define BULB_Y      105
#define START_TEMP  20.0    /* degrees C, at pixel 94 */


/* The colours of the readings (name ours). */
static const unsigned int TEXT_COLOR[VLPThermometer::COLORS] = {
    0xff0000, 0x9010ff, 0x00ff00, 0x545352, 0x990033,
    0xffff00, 0x330033, 0x999999, 0xff6633, 0x000000
};

int     VLPThermometer::s_iNum = 0;
QImage* VLPThermometer::s_pImgBase = 0;
long    VLPThermometer::s_bColorUsed[COLORS] = { 0 };

/* The column, the ground of the reading and the ground of a yellow reading
 * (names ours). */
static QColor s_colorColumn(Qt::red);
static QColor s_colorBack(Qt::yellow);
static QColor s_colorBack2(Qt::black);

/* Without the reading. */
QRect VLPThermometer::baseRect()
{
    return QRect(m_rect.left() + m_iBaseX, m_rect.top() + m_iBaseY,
                 s_pImgBase->width(), s_pImgBase->height());
}

long VLPThermometer::containsPoint(int x, int y)
{
    QRect r = baseRect();
    return x >= r.left() && x <= r.right() && y >= r.top() && y <= r.bottom();
}

void VLPThermometer::vesselLiquidChanged(VLPBeaker* b)
{
    tryToLinkSomeUtensil(b);
}

/* What it showed the last time this was asked. */
double VLPThermometer::prevValue()
{
    double prev = m_dbPrevValue;
    m_dbPrevValue = m_dbValue;
    return prev;
}

void VLPThermometer::freeTextColor()
{
    for (int i = 0; i < COLORS; i++) {
        if ((m_colorText.rgb() & 0xffffff) == TEXT_COLOR[i]) {
            s_bColorUsed[i] = 0;
            return;
        }
    }
}

void VLPThermometer::mallocTextColor()
{
    for (int i = 0; i < COLORS; i++) {
        if (!s_bColorUsed[i]) {
            s_bColorUsed[i] = 1;
            m_colorText = QColor(TEXT_COLOR[i]);
            return;
        }
    }
    m_colorText = Qt::red;
}

/* Whether the bulb is in b's liquid. */
long VLPThermometer::canLinkBeaker(VLPBeaker* b)
{
    if (b && b->getStatus() == VLPVessel::VS_UPRIGHT) {
        QPoint bulb(m_iBaseX + m_rect.left() + BULB_X, m_iBaseY + m_rect.top() + BULB_Y);
        QRect r = b->realLiquidRect();
        r.moveBy(b->getRect().left(), b->getRect().top());
        return r.contains(bulb);
    }
    return 0;
}

void VLPThermometer::selectOneCanLink()
{
    int top = 100000;
    m_pBeaker = 0;
    for (VLPBeaker* b = m_beakerList.first(); b; b = m_beakerList.next()) {
        if (b->getY() < top) {
            m_pBeaker = b;
            top = b->getY();
        }
    }
}

void VLPThermometer::removeOneCanLink(VLPBeaker* b)
{
    if (!b)
        return;
    m_beakerList.remove(b);
    if (b == m_pBeaker)
        selectOneCanLink();
}

void VLPThermometer::freeOriginImages()
{
    if (s_iNum > 0)
        return;
    if (s_pImgBase) {
        delete s_pImgBase;
        s_pImgBase = 0;
    }
}

void VLPThermometer::someUtensilWillBeRemoved(VLPUtensil* u)
{
    if (!u || u == this)
        return;
    if (u->getType() == UT_BEAKER)
        removeOneCanLink((VLPBeaker*)u);
}

void VLPThermometer::addOneCanLink(VLPBeaker* b)
{
    if (!b)
        return;
    if (m_beakerList.find(b) < 0)
        m_beakerList.append(b);
    if (!m_pBeaker || b->getY() < m_pBeaker->getY())
        m_pBeaker = b;
}

long VLPThermometer::tryToLinkSomeUtensil(VLPUtensil* u)
{
    if (!u || u == this)
        return 0;
    if (u->getType() != UT_BEAKER)
        return 0;
    VLPBeaker* b = (VLPBeaker*)u;
    if (m_beakerList.find(b) >= 0) {
        if (canLinkBeaker(b))
            selectOneCanLink();
        else
            removeOneCanLink(b);
    } else {
        if (canLinkBeaker(b))
            addOneCanLink(b);
    }
    return 0;
}

void VLPThermometer::positionChanged(int, int)
{
    m_beakerList.clear();
    m_pBeaker = 0;
    for (VLPUtensil* u = g_utensilList.first(); u; u = g_utensilList.next())
        if (u->getType() == UT_BEAKER && canLinkBeaker((VLPBeaker*)u))
            addOneCanLink((VLPBeaker*)u);
}

void VLPThermometer::calRect()
{
    int w = QFontMetrics(m_font).width("c") * 5;
    m_size.setHeight(s_pImgBase->height());
    m_size.setWidth(w + s_pImgBase->width());
}

void VLPThermometer::redraw()
{
    int x = m_iBaseX + BULB_X;
    int y = (int)((START_TEMP - m_dbValue) * 0.8) + 94;
    if (y < 3)
        y = 3;
    else if (y > BULB_Y)
        y = BULB_Y;
    y += m_iBaseY;
    QPixmap pix(m_size);
    QPainter p(&pix);
    p.setPen(s_colorColumn);
    p.drawLine(x, y, x, m_iBaseY + BULB_Y);

    char text[12];
    int h = QFontMetrics(m_font).height();
    int tx = m_iBaseX + s_pImgBase->width();
    int ty = y + h / 2;
    sprintf(text, "%.1f", m_dbValue);
    int w = QFontMetrics(m_font).width(text);
    QColor back = s_colorBack;
    if (m_colorText == back)
        back = s_colorBack2;
    p.setBrush(back);
    p.setPen(back);
    p.drawRect(tx, y - h / 2, w, h);
    p.setPen(m_colorText);
    p.setFont(m_font);
    p.drawText(tx, ty, text);
    p.end();
    *m_pImage = pix;
    paintTransImage(*s_pImgBase, *m_pImage, 1, m_iBaseX, m_iBaseY, -1, -1);
}

void VLPThermometer::readDataOK()
{
    redraw();
}

/* The reading follows the temperature by 0.3 degrees a call, faster above 20
 * degrees. */
void VLPThermometer::timeChanged(long)
{
    if (m_pBeaker)
        m_dbTarget = m_pBeaker->temperature();
    else
        m_dbTarget = g_dbEnvTemperatue;
    double step;
    if (m_dbTarget <= START_TEMP)
        step = 0.3;
    else
        step = m_dbTarget * 0.3 / START_TEMP;
    if (m_dbValue < m_dbTarget) {
        m_dbValue += step;
        if (m_dbValue > m_dbTarget)
            m_dbValue = m_dbTarget;
        redraw();
    } else if (m_dbValue > m_dbTarget) {
        m_dbValue -= step;
        if (m_dbValue < m_dbTarget)
            m_dbValue = m_dbTarget;
        redraw();
    }
}

void VLPThermometer::loadOriginImages()
{
    if (!s_pImgBase) {
        s_pImgBase = new QImage;
        loadResImg(*s_pImgBase, "wendj", 1);
    }
}

void VLPThermometer::resetLinkPointer(long clear)
{
    VLPUtensil::resetLinkPointer(clear);
    if (clear) {
        m_pBeaker = 0;
        m_beakerList.clear();
        return;
    }
    m_pBeaker = (VLPBeaker*)findUtensil((long)m_pBeaker);
    QList<VLPBeaker> l;
    l.clear();
    for (VLPBeaker* b = m_beakerList.first(); b; b = m_beakerList.next())
        l.append((VLPBeaker*)findUtensil((long)b));
    m_beakerList = l;
}

VLPThermometer::~VLPThermometer()
{
    freeTextColor();
    s_iNum--;
    freeOriginImages();
}

VLPThermometer::VLPThermometer(int x, int y)
    : VLPUtensil(UT_THERMOMETER, x, y)
{
    s_iNum++;
    loadOriginImages();
    m_dbTarget = g_dbEnvTemperatue;
    m_dbPrevValue = m_dbValue = START_TEMP;
    m_font = QFont("noah", 12);
    m_iBaseX = 0;
    m_iBaseY = 0;
    m_pBeaker = 0;
    m_beakerList.setAutoDelete(FALSE);
    m_beakerList.clear();
    mallocTextColor();
    calRect();
    redraw();
    mainImageChanged();
}

void VLPThermometer::readDataFromStringList(QStringList& list, int& n)
{
    VLPUtensil::readDataFromStringList(list, n);
    m_dbValue = list[n++].toDouble();
    m_dbTarget = list[n++].toDouble();
    m_pBeaker = (VLPBeaker*)(long)list[n++].toInt();
    int count = list[n++].toInt();
    m_beakerList.clear();
    for (int i = 0; i < count; i++)
        m_beakerList.append((VLPBeaker*)(long)list[n++].toInt());
}

void VLPThermometer::saveDataToStringList(QStringList& list)
{
    VLPUtensil::saveDataToStringList(list);
    list.append(QString::number(m_dbValue));
    list.append(QString::number(m_dbTarget));
    addUtensilToStringList(list, m_pBeaker);
    list.append(QString::number(m_beakerList.count()));
    for (VLPBeaker* b = m_beakerList.first(); b; b = m_beakerList.next())
        addUtensilToStringList(list, b);
}
