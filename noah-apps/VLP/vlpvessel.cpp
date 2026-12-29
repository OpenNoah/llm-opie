/* vlpvessel.cpp -- VLPVessel, a piece that holds a liquid (vendor
 * 0x4CFE80..0x4D4350). */

#include "vlpvessel.h"
#include "vlpspringbalance.h"
#include "vlpliquidpiez.h"
#include "vlptools.h"
#include "nk2messagebox.h"
#include <stdlib.h>
#include "nk2pub.h"


const double       LIQUID_VOLUME_PREC = 1e-10;
const int          LIQUID_NUM = 5;
const unsigned int LIQUID_COLOR[LT_COUNT] = { 0x000000, 0xdaebfd, 0xeeeef1, 0xeee9e4, 0xeaebdf, 0xdaebfd };
/* g/cm3, water first */
const double       LIQUID_DENSITY[LT_COUNT] = { 0, 1.0, 0.8, 0.8, 0.71, 1.18 };
const double       LIQUID_BOILING_POINT[LT_COUNT] = { 0, 100, 78, 125, 125, 107 };
const double       LIQUID_MAX_TEMPER[LT_COUNT] = { 0, 100, 78, 125, 125, 107 };
const double       LIQUID_SPECIFIC_VOTUME[LT_COUNT] = { 0, 0.4326, 0.2472, 0.2163, 0.21, 0.3045 };

extern const QString LIQUID_NAME[LIQUID_KINDS] = { "\xcb\xae"  /* 水 */, "\xbe\xc6\xbe\xab"  /* 酒精 */, "\xc3\xba\xd3\xcd"  /* 煤油 */, "\xc6\xfb\xd3\xcd"  /* 汽油 */, "\xd1\xce\xcb\xae"  /* 盐水 */ };

double VLPVessel::temperature()
{
    return m_dbTemperature;
}

void VLPVessel::setTemperature(double t)
{
    if (t < 0)
        t = 0;
    if (m_liquid != LT_NONE && t > LIQUID_MAX_TEMPER[m_liquid])
        t = LIQUID_MAX_TEMPER[m_liquid];
    m_dbTemperature = t;
    liquidChanged();
}

long VLPVessel::isEmpty() const
{
    return m_liquid == LT_NONE || m_dbLiquidVolume < LIQUID_VOLUME_PREC;
}

/* The height of the liquid in pixels. */
int VLPVessel::liquidHeight()
{
    QRect r = fullLiquidRect();
    return (int)(r.height() * m_dbRealVolume / maxVolume());
}

QRect VLPVessel::realLiquidRect()
{
    QRect r = fullLiquidRect();
    int h = liquidHeight();
    r.setTop(r.bottom() - h);
    return r;
}

double VLPVessel::weight()
{
    double w = emptyWeight();
    if (m_pInclusion)
        w += m_pInclusion->weight();
    if (!isEmpty())
        w += LIQUID_DENSITY[m_liquid] * m_dbLiquidVolume;
    return w;
}

/* With no liquid LIQUID_DENSITY is 0 and the result infinite: the body
 * sinks. */
void VLPVessel::calBalanceVolume()
{
    m_dbBalanceVolume = 0;
    if (m_pInclusion)
        m_dbBalanceVolume = m_pInclusion->weight() / LIQUID_DENSITY[m_liquid];
}

/* The highest vessel under the lip receives the liquid. */
void VLPVessel::selectOneDumpTo()
{
    int top = 100000;
    m_pDumpTo = 0;
    for (VLPVessel* v = m_dumpToList.first(); v; v = m_dumpToList.next()) {
        if (v->m_rect.top() < top) {
            m_pDumpTo = v;
            top = v->m_rect.top();
        }
    }
}

/* Whether from's lip is over the mouth of to (which must stand upright). */
long VLPVessel::canDumpLiquid(VLPVessel* from, VLPVessel* to)
{
    if (!from || !to || from == to)
        return 0;
    QPoint p = from->dumpPoint();
    if (p.isNull() || to->m_status != VS_UPRIGHT)
        return 0;
    p += from->getRect().topLeft();
    QRect r = to->fullLiquidRect();
    r.moveBy(to->getRect().left(), to->getRect().top());
    return p.x() > r.left() && p.x() < r.right() && p.y() < r.top();
}

/* Moves the body in the liquid by ms milliseconds of its fall or rise (0:
 * something changed), and works out the level. A body hanging on a spring
 * balance does not move; the balance shows its weight less the buoyancy. */
void VLPVessel::procInclusion(long ms)
{
    if (ms == 0)
        calBalanceVolume();
    double old = m_dbRealVolume;
    double sink = 0;
    m_dbSinkVolume = 0;
    if (m_pInclusion) {
        QRect liq = fullLiquidRect();
        int level = (int)(liq.height() * m_dbRealVolume / maxVolume());
        liq.setTop(liq.bottom() - level);
        liq.moveBy(m_rect.left(), m_rect.top());
        QRect r = m_pInclusion->getRect();
        int h = r.height();
        double part = (double)(r.bottom() - liq.top()) / h;
        if (part < 0)
            part = 0;
        else if (part > 1)
            part = 1;
        sink = part * m_pInclusion->volume();
        double lift = sink * LIQUID_DENSITY[m_liquid] * g_dbGravityAccel / 1000;
        double w = m_pInclusion->weight() * g_dbGravityAccel / 1000;
        if (m_pInclusion->getFirst() && m_pInclusion->getFirst()->getType() == UT_SPRING_BALANCE) {
            ((VLPSpringBalance*)m_pInclusion->getFirst())->setCurrentPull(w - lift);
            m_dbSinkVolume = sink;
        } else {
            if ((w < lift && sink < m_dbBalanceVolume) || (lift < w && sink > m_dbBalanceVolume)
                || lift == w) {
                sink = m_dbBalanceVolume;
                m_dbMove = 0;
                lift = w;
            }
            m_dbSinkVolume = sink;
            m_dbAcceleration = (w - lift) * 1000;
            if (lift < LIQUID_VOLUME_PREC)
                m_dbAcceleration = 50000;
            m_dbMove += m_dbAcceleration * (0.1 / 1000000) * ms;
            if (m_dbMove <= -1 || m_dbMove >= 1) {
                int y = m_pInclusion->getY();
                if (lift < LIQUID_VOLUME_PREC && m_dbMove > 0) {
                    /* Falling through the air: stop at the surface. */
                    if (y + h + (int)(m_dbMove) > liq.top()) {
                        if (y + h > liq.top())
                            y = y + 1;
                        else
                            y = liq.top() - h + 1;
                        m_dbMove = 0;
                    }
                }
                y += (int)(m_dbMove);
                if (y + h > liq.bottom())
                    y = liq.bottom() - h;
                m_pInclusion->setY(y);
                m_dbMove = 0;
            } else {
                static int s_iIdle = 0;
                s_iIdle++;
                if (s_iIdle > 30) {
                    s_iIdle = 0;
                    m_dbMove = 0;
                }
            }
        }
    }
    if (isEmpty()) {
        m_dbRealVolume = 0;
    } else {
        m_dbRealVolume = sink + m_dbLiquidVolume;
        if (m_dbRealVolume > maxVolume()) {     /* it overflows */
            m_dbRealVolume = maxVolume();
            m_dbLiquidVolume = m_dbRealVolume - sink;
            if (m_dbLiquidVolume < LIQUID_VOLUME_PREC)
                m_dbLiquidVolume = 0;
        }
    }
    if (ms == 0 || old != m_dbRealVolume) {
        redraw();
        liquidChanged();
        attrChanged();
    }
}

void VLPVessel::setLiquid(LIQUID_TYPE type, double volume)
{
    LIQUID_TYPE old = m_liquid;
    m_liquid = type;
    double max = maxVolume();
    if (volume < LIQUID_VOLUME_PREC)
        m_dbLiquidVolume = 0;
    else if (volume + m_dbSinkVolume > max)
        m_dbLiquidVolume = max - m_dbSinkVolume;
    else
        m_dbLiquidVolume = volume;
    procInclusion(0);
    if (old != m_liquid)
        liquidChanged();
}

void VLPVessel::removeOneDumpTo(VLPVessel* v)
{
    if (!v || v == this)
        return;
    m_dumpToList.remove(v);
    if (v == m_pDumpTo)
        selectOneDumpTo();
}

void VLPVessel::linkUtensilChanged()
{
    qDebug("[%s:%d]%s", "utensil/vlpvessel.cpp", 342, "linkUtensilChanged");
    procInclusion(0);
}

void VLPVessel::someUtensilWillBeRemoved(VLPUtensil* u)
{
    if (!u || u == this)
        return;
    if (isVessel(u)) {
        removeOneDumpTo((VLPVessel*)u);
    } else if (u == m_pInclusion) {
        m_pInclusion = 0;
        procInclusion(0);
    }
}

/* The U-shaped pressure gauges may have their probe in this vessel. */
void VLPVessel::liquidChanged()
{
    for (VLPUtensil* u = g_utensilList.first(); u; u = g_utensilList.next())
        if (u->getType() == UT_LIQUID_PIEZ)
            ((VLPLiquidPiez*)u)->vesselLiquidChanged(this);
}

/* A tilted vessel pours into the chosen one: 1e-5 a millisecond, down to
 * what stays in the tilted vessel; the temperatures mix. */
void VLPVessel::timeChanged(long ms)
{
    if (m_pInclusion)
        procInclusion(ms);
    if (!m_pDumpTo || isEmpty())
        return;
    if (!m_pDumpTo->isEmpty() && m_pDumpTo->m_liquid != m_liquid)
        return;
    double dump = ms * 1e-5;
    double min = dumpMinVolume();
    double rest;
    if (dump <= m_dbRealVolume) {
        rest = m_dbRealVolume - dump;
    } else {
        rest = 0;
        dump = m_dbRealVolume;
    }
    if (rest < min) {
        rest = min;
        dump = m_dbRealVolume - min;
        if (dump < LIQUID_VOLUME_PREC)
            return;
    }
    setLiquid(m_liquid, rest - m_dbSinkVolume);
    double t0 = m_pDumpTo->temperature();
    double v0 = m_pDumpTo->m_dbLiquidVolume;
    double t1 = temperature();
    m_pDumpTo->setLiquid(m_liquid, dump + v0);
    if (t0 != t1)
        m_pDumpTo->setTemperature((v0 * t0 + dump * t1) / (dump + v0));
}

void VLPVessel::addOneDumpTo(VLPVessel* v)
{
    if (!v || v == this)
        return;
    if (m_dumpToList.find(v) < 0)
        m_dumpToList.append(v);
    if (!m_pDumpTo || v->m_rect.top() < m_pDumpTo->m_rect.top())
        m_pDumpTo = v;
}

void VLPVessel::setLinkDumpTo(VLPVessel* v)
{
    addOneDumpTo(v);
}

long VLPVessel::tryToLinkDump(VLPVessel* v)
{
    if (m_dumpToList.find(v) >= 0) {
        if (canDumpLiquid(this, v))
            selectOneDumpTo();
        else
            removeOneDumpTo(v);
    } else {
        if (canDumpLiquid(v, this))
            v->setLinkDumpTo(this);
        else if (canDumpLiquid(this, v))
            addOneDumpTo(v);
    }
    return 0;
}

/* Takes in a wood, stone or tinsel that is over the mouth or inside. */
long VLPVessel::tryToLinkSomeUtensil(VLPUtensil* u)
{
    if (!u || u == this)
        return 0;
    UTENSIL_TYPE type = u->getType();
    if (isVessel(u))
        return tryToLinkDump((VLPVessel*)u);
    if (type != UT_WOOD && type != UT_STONE && type != UT_TINSEL)
        return 0;
    if (m_status != VS_UPRIGHT)
        return 0;
    VLPUtensil* old = m_pInclusion;
    if (u == m_pInclusion)
        m_pInclusion = 0;
    if (!m_pInclusion) {
        QRect r = u->getRect();
        QRect liq = fullLiquidRect();
        liq.moveBy(m_rect.left(), m_rect.top());
        liq.setTop(liq.top() - r.height());
        QRect room = m_rect;
        room.setTop(liq.top());
        if (r.width() <= liq.width() && room.contains(r)) {
            if (r.left() < liq.left())
                u->setX(liq.left());
            else if (r.right() > liq.right())
                u->setX(liq.right() - (r.right() - r.left()));
            m_pInclusion = u;
            procInclusion(0);
            return 1;
        }
    }
    if (old)
        procInclusion(0);
    return 0;
}

/* The body goes along, unless it hangs on a spring balance: it may then
 * come out of the vessel. */
void VLPVessel::positionChanged(int dx, int dy)
{
    VLPUtensil* u = m_pInclusion;
    if (u) {
        if (!u->getFirst() || u->getFirst()->getType() != UT_SPRING_BALANCE) {
            u->moveBy(dx, dy);
        } else {
            tryToLinkSomeUtensil(u);
            if (u != m_pInclusion)
                u->attrChanged();
        }
    }
    /* Drop the vessels it can no longer pour into. */
    VLPVessel* v;
    do {
        for (v = m_dumpToList.first(); v; v = m_dumpToList.next()) {
            if (!canDumpLiquid(this, v)) {
                m_dumpToList.remove((VLPVessel*)0);     /* the current one */
                break;
            }
        }
    } while (v);
    selectOneDumpTo();
}

void VLPVessel::drawLiquid(QPainter& p)
{
    if (isEmpty())
        return;
    p.setBrush(QBrush(QColor(LIQUID_COLOR[m_liquid], 0xffffffff)));
    p.setPen(Qt::NoPen);
    QRect r = realLiquidRect();
    if (m_status == VS_SLANT) {
        QPointArray a(3);
        a[0] = r.bottomLeft();
        a[1] = r.bottomRight();
        a[2] = r.topRight();
        p.drawPolygon(a);
    } else
        p.drawRect(r);
}

/* The liquid under a 65 % vessel. */
void VLPVessel::redraw()
{
    if (!m_pOriginImage)
        return;
    if (isEmpty()) {
        *m_pImage = m_pOriginImage->copy();
    } else {
        QPixmap pix(m_pOriginImage->size());
        QPainter p(&pix);
        drawLiquid(p);
        drawBuble(p);
        p.end();
        *m_pImage = pix;
        paintTransImage(*m_pOriginImage, *m_pImage, 0.65, 0, 0, -1, -1);
    }
    mainImageChanged();
}

void VLPVessel::readDataFromStringList(QStringList& list, int& n)
{
    VLPUtensil::readDataFromStringList(list, n);
    m_status = (VESSEL_STATUS)list[n++].toInt();
    m_liquid = (LIQUID_TYPE)list[n++].toInt();
    m_dbLiquidVolume = list[n++].toDouble();
    m_dbRealVolume = list[n++].toDouble();
    m_dbTemperature = list[n++].toDouble();
    int count = list[n++].toInt();
    m_dumpToList.clear();
    for (int i = 0; i < count; i++)
        m_dumpToList.append((VLPVessel*)(long)list[n++].toInt());
    m_pDumpTo = (VLPVessel*)(long)list[n++].toInt();
    m_pInclusion = (VLPUtensil*)(long)list[n++].toInt();
}

/* A vessel with a body in it cannot be tilted. */
void VLPVessel::setStatus(VESSEL_STATUS status)
{
    switch (status) {
    case VS_UPRIGHT:
        m_pOriginImage = uprightImage();
        m_pDumpTo = 0;
        m_dumpToList.clear();
        break;
    case VS_SLANT:
        if (m_pInclusion) {
            NK2MessageBox::warning(0, "",
                QObject::tr("\xc8\xdd\xc6\xf7\xd6\xd0\xd3\xd0\xc6\xe4\xcb\xfc\xce\xef\xcc\xe5\xca\xb1\xa3\xac\xb2\xbb\xc4\xdc\xc7\xe3\xb5\xb9\xd2\xba\xcc\xe5\xa3\xa1"  /* 容器中有其它物体时，不能倾倒液体！ */),
                QString::null, QString::null, QString::null);
            return;
        }
        m_pOriginImage = slantImage();
        break;
    default:
        return;
    }
    m_status = status;
    redraw();
}

void VLPVessel::readDataOK()
{
    procInclusion(0);
    setStatus(m_status);
}

void VLPVessel::changeStatus()
{
    if (m_status == VS_SLANT)
        setStatus(VS_UPRIGHT);
    else
        setStatus(VS_SLANT);
}

void VLPVessel::saveDataToStringList(QStringList& list)
{
    VLPUtensil::saveDataToStringList(list);
    list.append(QString::number(m_status));
    list.append(QString::number(m_liquid));
    list.append(QString::number(m_dbLiquidVolume));
    list.append(QString::number(m_dbRealVolume));
    list.append(QString::number(m_dbTemperature));
    list.append(QString::number(m_dumpToList.count()));
    for (VLPVessel* v = m_dumpToList.first(); v; v = m_dumpToList.next())
        list.append(QString::number(v->m_iOnlyId));
    addUtensilToStringList(list, m_pDumpTo);
    addUtensilToStringList(list, m_pInclusion);
}

void VLPVessel::resetLinkPointer(long clear)
{
    VLPUtensil::resetLinkPointer(clear);
    if (clear) {
        m_dumpToList.clear();
        m_pDumpTo = 0;
        m_pInclusion = 0;
        return;
    }
    QList<VLPVessel> l;
    l.clear();
    for (VLPVessel* v = m_dumpToList.first(); v; v = m_dumpToList.next())
        l.append((VLPVessel*)findUtensil((long)v));
    m_dumpToList = l;
    m_pDumpTo = (VLPVessel*)findUtensil((long)m_pDumpTo);
    m_pInclusion = findUtensil((long)m_pInclusion);
}

VLPVessel::VLPVessel(UTENSIL_TYPE type, int x, int y)
    : VLPUtensil(type, x, y)
{
    m_status = VS_UPRIGHT;
    m_liquid = LT_NONE;
    m_dbLiquidVolume = 0;
    m_dbRealVolume = 0;
    m_pDumpTo = 0;
    m_pInclusion = 0;
    m_dumpToList.setAutoDelete(FALSE);
    m_dumpToList.clear();
    m_dbMove = 0;
    m_dbTemperature = g_dbEnvTemperatue;
    m_dbAcceleration = 0;
    m_dbSinkVolume = 0;
    m_dbBalanceVolume = 0;
}

VLPVessel::~VLPVessel()
{
}
