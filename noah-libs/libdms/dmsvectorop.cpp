// Calculation with one or two vectors that start at the origin, read as complex numbers.

#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmscolors.h"

#include <math.h>

#include <qpainter.h>

#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmstracepixmap.h"
#include "dmsvectorop.h"

#include "dmshostinit.h"

// Vendor: not used.
static QColor s_colorSelected(Qt::blue);
static QColor s_colorNormal(Qt::red);

DMSVectorOP::DMSVectorOP(QCanvas *canvas)
    : DMSVector(canvas)
{
    m_500 = 0;
    m_504 = 0;
    m_508 = 0;
    m_512 = 0;
    m_536 = 0;
    m_540 = 0;
    m_516 = 0;
    m_520 = 0;
    setPen(QPen(Qt::red, 2));
    setBrush(QBrush(Qt::red));
    m_536 = 0;
    m_540 = 0;
    setDmsHideName(true);
    setDms80(0);
    m_524 = true;
    m_496 = 1;
}

DMSVectorOP::~DMSVectorOP()
{
#ifndef __mips__
    // The first point can belong to the drawing or to a second operation; the vendor deletes it twice.
    if (m_500 && !exists(m_500))
        m_500 = 0;
    if (m_512 && !exists(m_512))
        m_512 = 0;
    if (m_516 && !exists(m_516))
        m_516 = 0;
    if (m_520 && !exists(m_520))
        m_520 = 0;
#endif
    if (m_512) {
        delete m_512;
        m_512 = 0;
        setEndPoint(0);
    }
    if (m_516) {
        delete m_516;
        m_516 = 0;
    }
    if (m_520) {
        delete m_520;
        m_520 = 0;
    }
    if (m_536) {
        delete m_536;
        m_536 = 0;
    }
    if (m_540) {
        delete m_540;
        m_540 = 0;
    }
    if (m_500) {
        delete m_500;
        m_500 = 0;
        setStartPoint(0);
    }
}

void DMSVectorOP::ComputePoint()
{
    tag_CDMSPOINT origin, p1, p2;
#ifndef __mips__
    if (!m_504 || !m_508) {     // the vendor's program crashes while the points of 528 and 530 are being chosen
        setExist(false);
        return;
    }
#endif
    p1.x = ScreenXtoX(m_504->m_368);
    p1.y = ScreenYtoY(m_504->m_376);
    p2.x = ScreenXtoX(m_508->m_368);
    p2.y = ScreenYtoY(m_508->m_376);
    Tag_CDMSLine line HOST_ZERO;
    if (!m_500) {
        m_500 = new DMSPoint(canvas());
        m_500->setXY(XtoScreenX(0), YtoScreenY(0), true);
        m_500->setDmsNameStr("O");
        m_500->m_416 = true;
        m_500->m_412 = 0;
        m_500->setDmsHide(false);
        m_500->setDmsHideName(false);
    }
    if (!m_512) {
        m_512 = new DMSPoint(canvas());
        m_512->m_412 = 0;
        m_512->setDmsHide(false);
        if (m_528 != 0x213) {
            m_512->setDmsHide(true);
            m_512->setDmsNameStr(allotName(NamePoint));
        }
    }
    // The vendor computes nothing for 0x210 and 0x212.
    switch (m_528) {
    case 0x211:
        origin.x = 0;
        origin.y = 0;
        line = VectorSumFromSamePoint(origin, p1, p2);
        m_512->setXY(XtoScreenX(line.x2), YtoScreenY(line.y2), true);
        setStartPoint(m_500);
        setEndPoint(m_512);
        break;
    case 0x213:
        line = VectorMinus(p2, p1);
        setStartPoint(m_508);
        setEndPoint(m_504);
        m_512->setXY(XtoScreenX(line.x2), YtoScreenY(line.y2), true);
        break;
    case 0x214:
        line = VectorMultiply(p1, p2);
        m_512->setXY(XtoScreenX(line.x2), YtoScreenY(line.y2), true);
        setStartPoint(m_500);
        setEndPoint(m_512);
        break;
    case 0x215: {
        int ok;
        line = VectorDivision(p1, p2, &ok);
        if (ok == 0) {
            setExist(false);
            if (m_512)
                m_512->setExist(false);
            m_512->setXY(XtoScreenX(0), YtoScreenY(0), true);
        } else {
            m_512->setXY(XtoScreenX(line.x2), YtoScreenY(line.y2), true);
        }
        setStartPoint(m_500);
        setEndPoint(m_512);
        break;
    }
    case 0x216:
        line = VectorSquare(p1);
        m_512->setXY(XtoScreenX(line.x2), YtoScreenY(line.y2), true);
        setStartPoint(m_500);
        setEndPoint(m_512);
        break;
    case 0x221:         // conjugate
        m_512->setXY(m_504->m_368, m_504->m_376 - 2 * (m_504->m_376 - DmsHeigth / 2), true);
        setStartPoint(m_500);
        setEndPoint(m_512);
        break;
    }
    if (dmsNameShown()) {
        setDmsNameStr(FormExpession(PointSavePos(ScreenXtoX(m_512->m_368)), PointSavePos(ScreenYtoY(m_512->m_376))));
        setDmsHideName(true);
    }
    setVectors();
    if (m_528 == 0x210) {
        if (!m_536) {
            m_536 = new QCanvasLine(canvas());
            m_536->setPen(QPen(Qt::darkYellow));
            m_536->setPen(QPen(Qt::DashDotDotLine));
        }
        m_536->setPoints(dmsPix(m_504->m_368), dmsPix(m_504->m_376), dmsPix(m_512->m_368), dmsPix(m_512->m_376));
        m_536->setVisible(true);
        if (!m_540) {
            m_540 = new QCanvasLine(canvas());
            m_540->setPen(QPen(Qt::darkYellow));
            m_540->setPen(QPen(Qt::DashDotDotLine));
        }
        m_540->setPoints(dmsPix(m_508->m_368), dmsPix(m_508->m_376), dmsPix(m_512->m_368), dmsPix(m_512->m_376));
        m_540->setVisible(true);
    }
    if (m_368) {
        m_416 = m_368->m_368;
        m_424 = m_368->m_376;
    }
    if (m_372) {
        m_432 = m_372->m_368;
        m_440 = m_372->m_376;
    }
    line.x1 = m_416;
    line.y1 = m_424;
    line.x2 = m_432;
    line.y2 = m_440;
    tag_CDMSPOINT *a = new tag_CDMSPOINT;
    if (!a)
        return;
    a->x = 0;
    a->y = 0;
    tag_CDMSPOINT *b = new tag_CDMSPOINT;
    if (!b) {
        delete a;
        return;
    }
    b->x = 0;
    b->y = 0;
    Linevector(line, a, b);
    m_480 = dmsPix(a->x);
    m_484 = dmsPix(a->y);
    m_488 = dmsPix(b->x);
    m_492 = dmsPix(b->y);
    delete a;
    delete b;
    if (m_528 == 0x216 || m_528 == 0x221) {
        if (m_504->dmsExist()) {
            setExist(true);
            m_512->setExist(true);
            m_516->setExist(true);
            m_500->setExist(true);
        } else {
            setExist(false);
            m_512->setExist(false);
            m_516->setExist(false);
            m_500->setExist(false);
        }
    } else {
        if (m_504->dmsExist() && m_508->dmsExist()) {
            setExist(true);
            m_516->setExist(true);
            m_520->setExist(true);
            if (m_528 != 0x213)
                m_512->setExist(true);
            m_500->setExist(true);
        } else {
            setExist(false);
            m_516->setExist(false);
            m_520->setExist(false);
            m_512->setExist(false);
            m_500->setExist(false);
        }
    }
}

// The vectors of the operands
void DMSVectorOP::setVectors()
{
    if (!m_516) {
        m_516 = new DMSVector(canvas());
        m_516->setDmsHide(true);
        m_516->setDms80(0);
        m_516->m_496 = 1;
        m_516->setDmsColor(s_colorVectorOP);
        m_516->setDmsHideName(true);
    }
    m_516->setStartPoint(m_500);
    m_516->setEndPoint(m_504);
    bool shown = m_516->dmsNameShown();
    m_516->setDmsNameStr(FormExpession(PointSavePos(ScreenXtoX(m_516->m_372->m_368 + 0.0)), PointSavePos(ScreenYtoY(m_516->m_372->m_376) + 0.0)));
    m_516->setDmsHideName(shown);
    if (m_528 == 0x216 || m_528 == 0x221)
        return;
    if (!m_520) {
        m_520 = new DMSVector(canvas());
        m_520->setDmsHide(true);
        m_520->setDms80(0);
        m_520->m_496 = 1;
        m_520->setDmsColor(s_colorVectorOP2);
        m_520->setDmsHideName(true);
    }
    m_520->setStartPoint(m_500);
    m_520->setEndPoint(m_508);
    shown = m_520->dmsNameShown();
    m_520->setDmsNameStr(FormExpession(PointSavePos(ScreenXtoX(m_520->m_372->m_368)), PointSavePos(ScreenYtoY(m_520->m_372->m_376))));
    m_520->setDmsHideName(shown);
}

// x + yi without the parts that are 0
QString DMSVectorOP::FormExpession(QString x, QString y)
{
    QString exp("");
    if (fabs(x.toDouble()) > 0.00001)
        exp += x;
    if (fabs(y.toDouble()) > 0.00001) {
        if (exp != "" && y.toDouble() > 0)
            exp += QString("+");
        exp += y;
        exp += QString("i");
    }
    return exp;
}

void DMSVectorOP::draw(QPainter &p)
{
    p.setPen(dmsPen());
    p.setBrush(dmsBrush());
    p.drawLine(m_480, m_484, dmsPix(m_432), dmsPix(m_440));
    p.drawLine(m_488, m_492, dmsPix(m_432), dmsPix(m_440));
    p.drawLine(dmsPix(m_416), dmsPix(m_424), dmsPix(m_432), dmsPix(m_440));
    if (dmsTrace() && m_pTracePixmap) {
        QPainter painter;
        painter.begin(m_pTracePixmap->getTracePainter());
        QPen pen(dmsPen());
        pen.setColor(pen.color().light(150));
        pen.setWidth(1);
        painter.setPen(pen);
        painter.drawLine(m_480, m_484, dmsPix(m_432), dmsPix(m_440));
        painter.drawLine(m_488, m_492, dmsPix(m_432), dmsPix(m_440));
        painter.end();
    }
}

void DMSVectorOP::save(QDataStream &s)
{
    s << 2;             // version
    s << m_528;
    s << (int)m_532;
    if (m_528 == 0x210 || m_528 == 0x212)
        s << m_500->m_76;
    s << m_504->m_76;
    s << m_508->m_76;
    s << (int)m_524;
    DMSBaseAttribute::save(s);
    if (m_528 == 0x210 || m_528 == 0x212) {
        m_516->saveBaseAttr(s);
        m_520->saveBaseAttr(s);
    } else {
        m_500->saveBaseAttr(s);
        m_512->saveBaseAttr(s);
    }
    m_516->saveBaseAttr(s);
    if (m_520)
        m_520->saveBaseAttr(s);
}

void DMSVectorOP::load(QDataStream &s)
{
    int version;
    s >> version;
    int on;
    int id;
    if (version > 0) {
        s >> m_528;
        on = 0;
        s >> on;
        m_532 = on == 1;
        DMSBaseAttribute *item;
        if (m_528 == 0x210 || m_528 == 0x212) {
            s >> id;
            item = m_pDMSObjectList->find(id);
            if (!item) {
                bLoadSuccess = false;
                qWarning("load DMSVectorOP first Line !!!");
                return;
            }
            setFirstPoint((DMSPoint *)item);
        }
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSVectorOP Second Line!!!");
            return;
        }
        setSecondPoint((DMSPoint *)item);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSVectorOP thrid Line !!!");
            return;
        }
        setThirdPoint((DMSPoint *)item);
    }
    if (version > 1) {
        id = 0;
        s >> id;
        m_524 = id == 1;
    }
    DMSBaseAttribute::load(s);
    ComputePoint();
    if (dmsShown())
        show();
    if (version > 0) {
        if (m_528 == 0x210 || m_528 == 0x212) {
            if (!m_516 || !m_520) {
                bLoadSuccess = false;
                qWarning("load DMSVectorOP first Line !!!");
                return;
            }
            m_516->loadBaseAttr(s);
            m_520->loadBaseAttr(s);
        } else {
            if (!m_500 || !m_512) {
                bLoadSuccess = false;
                qWarning("load DMSVectorOP first Line !!!");
                return;
            }
            m_500->loadBaseAttr(s);
            m_512->loadBaseAttr(s);
        }
        if (!m_516) {
            bLoadSuccess = false;
            qWarning("load DMSVectorOP first Line !!!");
            return;
        }
        m_516->loadBaseAttr(s);
        if (m_520) {
            m_520->loadBaseAttr(s);
        } else {
            // files of older versions have the vector although it is not used
            QIODevice *device = s.device();
            int pos = device->at();
            id = 0;
            s >> id;
            device->at(pos);
            if (id == 1)
                m_516->loadBaseAttr(s);
        }
    }
}

void DMSVectorOP::setSecondPoint(DMSPoint *point)
{
    m_504 = point;
    m_504->AddToList(this);
}

void DMSVectorOP::setThirdPoint(DMSPoint *point)
{
    m_508 = point;
    m_508->AddToList(this);
    setModified(true);
}

void DMSVectorOP::SetFocus(bool)
{
    updateItem();
}

void DMSVectorOP::updateItem()
{
    if (visible())
        show();
    else
        hide();
}

void DMSVectorOP::saveBaseAttr(QDataStream &s)
{
    s << 2;             // version
    s << m_528;
    s << (int)m_532;
    s << (int)m_524;
    DMSVector::saveBaseAttr(s);
    if (m_528 == 0x210 || m_528 == 0x212) {
        m_516->saveBaseAttr(s);
        m_520->saveBaseAttr(s);
    } else {
        m_500->saveBaseAttr(s);
        m_512->saveBaseAttr(s);
    }
    m_516->saveBaseAttr(s);
    m_520->saveBaseAttr(s);
}

void DMSVectorOP::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    int on;
    if (version > 0) {
        s >> m_528;
        on = 0;
        s >> on;
        m_532 = on == 1;
    }
    if (version > 1) {
        on = 0;
        s >> on;
        m_524 = on == 1;
    }
    DMSVector::loadBaseAttr(s);
    if (version > 0) {
        if (m_528 == 0x210 || m_528 == 0x212) {
            m_516->loadBaseAttr(s);
            m_520->loadBaseAttr(s);
        } else {
            m_500->loadBaseAttr(s);
            m_512->loadBaseAttr(s);
        }
        m_516->loadBaseAttr(s);
        m_520->loadBaseAttr(s);
    }
}

void DMSVectorOP::setDmsRelHide(bool on)
{
    if (m_512)
        m_512->setDmsHide(on);
    if (m_516)
        m_516->setDmsHide(on);
    if (m_520)
        m_520->setDmsHide(on);
}

void DMSVectorOP::setFirstPoint(DMSPoint *point)
{
    m_500 = point;
}

void DMSVectorOP::drawvectors()
{
}

void DMSVectorOP::drawtvectorswithassist()
{
}

int DMSVectorOP::rtti() const
{
    return 0x523;
}

void DMSVectorOP::settype(int type)
{
    m_528 = type;
}
