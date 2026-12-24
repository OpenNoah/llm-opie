/* vlpliquidpiez.cpp -- VLPLiquidPiez (vendor 0x4E5260..0x4E97B0). */

#include "vlpliquidpiez.h"
#include "vlptools.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <qpen.h>
#include <qfontmetrics.h>
#include <qobject.h>
#include <stdlib.h>
#include "nk2pub.h"


int     VLPLiquidPiez::s_iNum = 0;
QImage* VLPLiquidPiez::s_pImgBase = 0;

/* The columns and where the tube starts, relative to the gauge (names
 * ours). */
static QRect  s_rectLeft(2, 10, 3, 122);
static QRect  s_rectRight(21, 10, 3, 122);
static QPoint s_pntTube(3, 0);
static int    s_iColumnHeight = s_rectLeft.height();
static QColor s_colorTube(0xb4b4c8);
static QColor s_colorProbe(0x2454c7);

void VLPLiquidPiez::freeOriginImages()
{
    if (s_iNum > 0)
        return;
    if (s_pImgBase) {
        delete s_pImgBase;
        s_pImgBase = 0;
    }
}

/* The probe stays. */
void VLPLiquidPiez::positionChanged(int dx, int dy)
{
    endMoveSelectedPart(-dx, -dy);
}

/* The depth of the probe as mercury, in the scale of the columns. */
void VLPLiquidPiez::calOffset()
{
    m_iOffset = 0;
    if (m_pVessel) {
        int h = m_pVessel->liquidHeight();
        QRect r = m_pVessel->fullLiquidRect();
        int depth = m_rect.top() + m_pntProbe.y() + (h - (r.bottom() + m_pVessel->getRect().top()));
        if (depth > 0 && depth <= h)
            m_iOffset = (int)(depth * LIQUID_DENSITY[m_pVessel->getLiquid()] * 17.465 / 13.6);
    }
}

void VLPLiquidPiez::probeVessel()
{
    m_pVessel = 0;
    for (VLPUtensil* u = g_utensilList.first(); u; u = g_utensilList.next())
        if (tryToLinkSomeUtensil(u))
            break;
}

/* Without the probe. */
QRect VLPLiquidPiez::baseRect()
{
    QRect r(m_pntBase, s_pImgBase->size());
    r.moveBy(m_rect.left(), m_rect.top());
    return r;
}

VLPLiquidPiez::~VLPLiquidPiez()
{
    s_iNum--;
    freeOriginImages();
}

void VLPLiquidPiez::resetLinkPointer(long clear)
{
    VLPUtensil::resetLinkPointer(clear);
    if (clear) {
        m_pVessel = 0;
        return;
    }
    m_pVessel = (VLPVessel*)findUtensil((long)m_pVessel);
}

/* The tube to the probe, and the probe from its side, above or below. */
void VLPLiquidPiez::drawProbe(QPainter& p)
{
    int x1 = m_pntBase.x() + s_pntTube.x();
    int y1 = m_pntBase.y() + s_pntTube.y();
    int x2 = m_pntProbe.x();
    int y2;
    if (m_direction == PD_DOWN)
        y2 = m_pntProbe.y();
    else
        y2 = m_pntProbe.y() - PROBE_RADIUS;
    int xa, xb;
    if (x1 < x2) {
        xa = x1 + 5;
        xb = x2 - 5;
    } else {
        xa = x1 - 5;
        xb = x2 + 5;
    }
    p.setPen(QPen(s_colorTube, 3));
    p.setBrush(Qt::NoBrush);
    p.drawLine(x1, y1, xa, y1 - 4);
    p.drawLine(xa, y1 - 4, xb, y1 - 4);
    p.drawLine(xb, y1 - 4, x2, y1);
    p.drawLine(x2, y1, x2, y2);
    p.setPen(QPen(s_colorProbe));
    p.drawLine(m_pntProbe.x() - PROBE_RADIUS, m_pntProbe.y(), m_pntProbe.x() + PROBE_RADIUS, m_pntProbe.y());
    if (m_direction == PD_DOWN)
        p.drawArc(probeRect(), 0, -180 * 16);
    else if (m_direction == PD_UP)
        p.drawArc(probeRect(), 0, 180 * 16);
    else
        p.drawEllipse(probeRect());
}

QRect VLPLiquidPiez::tryToMoveSelectedPart(int dx, int dy)
{
    QRect r = probeRect();
    r.moveBy(dx, dy);
    return r;
}

QRect VLPLiquidPiez::selectedPartRect()
{
    if (!m_bSelected)
        return QRect();
    return probeRect();
}

long VLPLiquidPiez::selectPart(int x, int y)
{
    QRect r = probeRect();
    m_bSelected = x >= r.left() && x <= r.right() && y >= r.top() && y <= r.bottom();
    return m_bSelected;
}

long VLPLiquidPiez::containsPoint(int x, int y)
{
    QRect r = baseRect();
    if (x >= r.left() && x <= r.right() && y >= r.top() && y <= r.bottom())
        return 1;
    QRect probe = probeRect();
    probe.moveBy(m_rect.left(), m_rect.top());
    return x >= probe.left() && x <= probe.right() && y >= probe.top() && y <= probe.bottom();
}

/* Places the picture around the gauge and the probe (on the bench), with room
 * for the tube and the message. */
void VLPLiquidPiez::calRect(const QPoint& base, const QPoint& probe)
{
    QRect r(base, s_pImgBase->size());
    QRect rp(0, 0, 2 * PROBE_RADIUS, 2 * PROBE_RADIUS);
    rp.moveCenter(probe);
    int left = r.left();
    int top = r.top();
    int w, h;
    if (rp.left() < r.left()) {
        w = r.right() - rp.left() + 1;
        left = rp.left();
    } else if (rp.right() > r.right())
        w = rp.right() - r.left() + 1;
    else
        w = r.width();
    if (rp.top() < r.top()) {
        h = r.bottom() - rp.top() + 1;
        top = rp.top();
    } else if (rp.bottom() > r.bottom())
        h = rp.bottom() - r.top() + 1;
    else
        h = r.height();
    int x = left - 3;
    int y = top - 7;
    m_pntBase = QPoint(base.x() - x, base.y() - y);
    m_pntProbe = QPoint(probe.x() - x, probe.y() - y);
    w += 3;
    h += 7;
    int right = m_pntBase.x() + s_pImgBase->width() + 1
                + QFontMetrics(m_font).width(QObject::tr("\xb3\xac\xb3\xf6\xb2\xe2\xc1\xbf\xb7\xb6\xce\xa7"  /* 超出测量范围 */));
    if (w < right)
        w = right;
    m_rect.setRect(x, y, w, h);
}

void VLPLiquidPiez::drawPiezColumn(QPainter& p)
{
    int full = s_iColumnHeight;
    int left = (full - m_iOffset) / 2;
    int right = (full + m_iOffset) / 2;
    QRect rl = s_rectLeft;
    QRect rr = s_rectRight;
    rl.moveBy(m_pntBase.x(), m_pntBase.y());
    rr.moveBy(m_pntBase.x(), m_pntBase.y());
    p.setPen(Qt::red);
    p.setBrush(Qt::red);
    if (left < 0) {
        left = 0;
        if (right > full + 4)
            right = full + 4;
        int x = m_pntBase.x() + s_pImgBase->width();
        int y = m_pntBase.y() + QFontMetrics(m_font).height();
        p.setFont(m_font);
        p.drawText(x, y, QObject::tr("\xb3\xac\xb3\xf6\xb2\xe2\xc1\xbf\xb7\xb6\xce\xa7"  /* 超出测量范围 */));
    }
    rl.setTop(rl.bottom() - left);
    rr.setTop(rr.bottom() - right);
    p.drawRect(rl);
    p.drawRect(rr);
}

void VLPLiquidPiez::redraw()
{
    calOffset();
    QPixmap pix(m_rect.size());
    QPainter p(&pix);
    drawPiezColumn(p);
    drawProbe(p);
    p.end();
    *m_pImage = pix;
    paintTransImage(*s_pImgBase, *m_pImage, 0, m_pntBase.x(), m_pntBase.y(), -1, -1);
}

void VLPLiquidPiez::readDataOK()
{
    redraw();
}

void VLPLiquidPiez::vesselLiquidChanged(VLPVessel* v)
{
    if (v && v == m_pVessel)
        redraw();
}

/* An upright vessel, if the probe is in it. */
long VLPLiquidPiez::tryToLinkSomeUtensil(VLPUtensil* u)
{
    if (!isVessel(u))
        return 0;
    VLPVessel* old = m_pVessel;
    if (old && u != old)
        return 0;
    VLPVessel* v = (VLPVessel*)u;
    m_pVessel = 0;
    if (v->getStatus() == VLPVessel::VS_UPRIGHT) {
        QPoint pos(m_rect.left() + m_pntProbe.x(), m_rect.top() + m_pntProbe.y());
        QRect r = v->fullLiquidRect();
        r.moveBy(v->getRect().left(), v->getRect().top());
        if (r.contains(pos)) {
            m_pVessel = v;
            redraw();
            return 1;
        }
    }
    if (old)
        redraw();
    return 0;
}

void VLPLiquidPiez::someUtensilWillBeRemoved(VLPUtensil* u)
{
    if (u && u == m_pVessel) {
        m_pVessel = 0;
        redraw();
    }
}

void VLPLiquidPiez::endMoveSelectedPart(int dx, int dy)
{
    calRect(QPoint(m_rect.left() + m_pntBase.x(), m_rect.top() + m_pntBase.y()),
            QPoint(m_rect.left() + m_pntProbe.x() + dx, m_rect.top() + m_pntProbe.y() + dy));
    probeVessel();
    redraw();
}

void VLPLiquidPiez::setProbeDirection(PROBE_DIRECTION direction)
{
    m_direction = direction;
    redraw();
}

void VLPLiquidPiez::loadOriginImages()
{
    if (!s_pImgBase) {
        s_pImgBase = new QImage;
        loadResImg(*s_pImgBase, "liantq", 1);
    }
}

VLPLiquidPiez::VLPLiquidPiez(int x, int y)
    : VLPUtensil(UT_LIQUID_PIEZ, x, y)
{
    s_iNum++;
    loadOriginImages();
    m_iOffset = 0;
    m_font = QFont("noah", 12);
    m_bSelected = 0;
    m_pVessel = 0;
    m_direction = PD_SIDE;
    QPoint base(x - s_pImgBase->width() / 2, y - s_pImgBase->height() / 2);
    QPoint probe(base.x() - 15, y);
    calRect(base, probe);
    redraw();
}

void VLPLiquidPiez::saveDataToStringList(QStringList& list)
{
    VLPUtensil::saveDataToStringList(list);
    list.append(QString::number(m_pntBase.x()));
    list.append(QString::number(m_pntBase.y()));
    list.append(QString::number(m_pntProbe.x()));
    list.append(QString::number(m_pntProbe.y()));
    list.append(QString::number(m_direction));
    addUtensilToStringList(list, m_pVessel);
}

void VLPLiquidPiez::readDataFromStringList(QStringList& list, int& n)
{
    VLPUtensil::readDataFromStringList(list, n);
    m_pntBase.rx() = list[n++].toInt();
    m_pntBase.ry() = list[n++].toInt();
    m_pntProbe.rx() = list[n++].toInt();
    m_pntProbe.ry() = list[n++].toInt();
    m_direction = (PROBE_DIRECTION)list[n++].toInt();
    m_pVessel = (VLPVessel*)(long)list[n++].toInt();
}
