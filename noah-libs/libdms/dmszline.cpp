// The straight line through two points, up to the border of the screen. One of the two sides can be filled.

#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmscolors.h"

#include <math.h>
#include <string.h>

#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmspoint.h"
#include "dmszline.h"

#include "dmshostinit.h"

DMSZLine::DMSZLine(QCanvas *canvas)
    : DMSLine(canvas), m_478(0), m_488(0)
{
    m_488 = new QCanvasPolygon(canvas);
    m_488->setPen(QPen(NoPen));
    m_488->setVisible(false);
    DMSBaseAttribute::setDmsColor(s_colorZLine);
}

DMSZLine::~DMSZLine()
{
    if (m_488) {
        delete m_488;
        m_488 = 0;
    }
}

// Vendor bug: with an end point missing the vendor uses values never set; here they are 0.
void DMSZLine::ComputePoint()
{
    if (!AdjustExist())
        return;
#ifdef __mips__
    double x1, y1, x2, y2;
#else
    double x1 = 0, y1 = 0, x2 = 0, y2 = 0;
#endif
    if (m_368) {
        x1 = m_368->m_368;
        y1 = m_368->m_376;
    }
    if (m_372) {
        x2 = m_372->m_368;
        y2 = m_372->m_376;
    }
    if (sqrt(pow(x1 - x2, 2) + pow(y1 - y2, 2)) <= 1e-5)
        return;
    Tag_CDMSLine line HOST_ZERO;
    tag_CDMSPOINT p1, p2;
    line.x1 = x1;
    line.y1 = y1;
    line.x2 = x2;
    line.y2 = y2;
    p1.x = 0;
    p1.y = 0;
    p2.x = 0;
    p2.y = 0;
    Line_two(line, &p1, &p2);
    m_416 = p1.x;
    m_424 = p1.y;
    m_432 = p2.x;
    m_440 = p2.y;
}

// The filled side: the corners of the screen on that side, in the order of their angle at the middle
// of the line, between the two ends of the line.
void DMSZLine::compute()
{
    DMSLine::compute();
    if (!m_478)
        return;
    if ((rtti() & 0xfff0) != 0x510)
        return;
    getcoef();
    tag_doublePoint corners[4];
    memset(corners, 0, sizeof(corners));
    corners[0].x = ScreenXtoX(0);
    corners[0].y = ScreenYtoY(0);
    corners[1].x = ScreenXtoX(DmsWidth);
    corners[1].y = ScreenYtoY(0);
    corners[2].x = ScreenXtoX(DmsWidth);
    corners[2].y = ScreenYtoY(DmsHeigth);
    corners[3].x = ScreenXtoX(0);
    corners[3].y = ScreenYtoY(DmsHeigth);
    double x1 = ScreenXtoX(m_416);
    double y1 = ScreenYtoY(m_424);
    double x2 = ScreenXtoX(m_432);
    double y2 = ScreenYtoY(m_440);
    QList<tag_doublePoint> above, below;
    double a = m_376;
    double b = m_384;
    double c = m_392;
    if (fabs(b) < 1e-8 ? a < 0 : b < 0) {
        a = -a;
        b = -b;
        c = -c;
    }
    for (int i = 0; i < 4; i++) {
        if (a * corners[i].x + b * corners[i].y + c >= 0)
            above.append(&corners[i]);
        else
            below.append(&corners[i]);
    }
    QList<tag_doublePoint> list;
    if (m_478 == 1)
        list = above;
    else
        list = below;
    if (list.count() > 0 && list.count() < 4) {
        double x = (x1 + x2) / 2;
        double y = (y1 + y2) / 2;
        double r = sqrt(pow(x1 - x, 2) + pow(y1 - y, 2));
        for (int i = 0; i < (int)list.count(); i++) {
            double d1 = sqrt(pow(list.at(i)->x - x, 2) + pow(list.at(i)->y - y, 2));
            double d2 = sqrt(pow(list.at(i)->x - x1, 2) + pow(list.at(i)->y - y1, 2));
            list.at(i)->angle = acos((d1 * d1 + r * r - d2 * d2) / 2 / d1 / r);
        }
        for (int i = 0; i < (int)list.count() - 1; i++) {
            int k = i;
            for (int j = i + 1; j < (int)list.count(); j++) {
                if (list.at(k)->angle < list.at(j)->angle)
                    k = j;
            }
            if (k != i) {
                tag_doublePoint t = *list.at(k);
                list.at(k)->x = list.at(i)->x;
                list.at(k)->y = list.at(i)->y;
                list.at(k)->angle = list.at(i)->angle;
                list.at(i)->x = t.x;
                list.at(i)->y = t.y;
                list.at(i)->angle = t.angle;
            }
        }
        m_480.resize(list.count() + 2);
        for (int i = 0; i < (int)list.count(); i++)
            m_480.setPoint(i + 1, dmsPix(XtoScreenX(list.at(i)->x)), dmsPix(YtoScreenY(list.at(i)->y)));
        m_480.setPoint(list.count() + 1, dmsPix(m_416), dmsPix(m_424));
        m_480.setPoint(0, dmsPix(m_432), dmsPix(m_440));
    } else if (list.count() == 4) {
        m_480.resize(4);
        for (int i = 0; i < (int)list.count(); i++)
            m_480.setPoint(i, dmsPix(XtoScreenX(list.at(i)->x)), dmsPix(YtoScreenY(list.at(i)->y)));
    } else {
        m_480.resize(0);
    }
    m_488->setBrush(QBrush(dmsColor(), Dense7Pattern));
    m_488->setPoints(m_480);
}

bool DMSZLine::AdjustExist()
{
    if (DMSLine::AdjustExist())
        return true;
    return false;
}

void DMSZLine::setDmsHide(bool on)
{
    DMSBaseAttribute::setDmsHide(on);
    m_488->setVisible(on);
}

// 0 no filling, 1 the side above the line, 2 below
void DMSZLine::setLineFillType(char type)
{
    m_478 = type;
    m_488->setVisible(type != 0);
}

int DMSZLine::getLineFillType()
{
    return m_478;
}

void DMSZLine::save(QDataStream &s)
{
    s << 2;             // version
    s << (Q_INT8)m_478;
    DMSLine::save(s);
}

void DMSZLine::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 1) {
        Q_INT8 type = 0;
        s >> type;
        setLineFillType(type);
    }
    DMSLine::load(s);
}

void DMSZLine::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSLine::saveBaseAttr(s);
}

void DMSZLine::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSLine::loadBaseAttr(s);
}

int DMSZLine::rtti() const
{
    return 0x511;
}
