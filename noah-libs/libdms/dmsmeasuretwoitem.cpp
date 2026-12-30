// A value measured between two objects (distance, ratio of lengths, angle), shown as a variable.

#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmscolors.h"

#include <math.h>

#include <qfont.h>
#include <qobject.h>
#include <qtextcodec.h>

#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsline.h"
#include "dmsmeasuretwoitem.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"

#include "dmshostinit.h"

// the name of an object, which is held as Latin-1 with the bytes of GBK
#define GBK_NAME(item) QTextCodec::codecForName("GBK")->toUnicode((item)->dmsName().latin1())

DMSMeasureTwoItem::DMSMeasureTwoItem(QCanvas *canvas)
    : DMSVariables(canvas)
{
    m_440 = 0;
    m_444 = 0;
    m_468 = false;
    m_469 = false;
    setFont(QFont("宋体", 14, 75));
}

DMSMeasureTwoItem::~DMSMeasureTwoItem()
{
}

void DMSMeasureTwoItem::setFirstitem(QCanvasItem *item)
{
    if ((item->rtti() & 0xff00) == 0x500) {
        ((DMSLine *)item)->AddToRel(this);
        m_468 = true;
    } else if ((item->rtti() & 0xff00) == 0x300) {
        ((DMSPoint *)item)->AddToList(this);
        m_469 = true;
    }
    m_440 = item;
}

void DMSMeasureTwoItem::setSeconditem(QCanvasItem *item)
{
    if ((item->rtti() & 0xff00) == 0x500) {
        ((DMSLine *)item)->AddToRel(this);
        m_468 = true;
    } else if ((item->rtti() & 0xff00) == 0x300) {
        ((DMSPoint *)item)->AddToList(this);
        m_469 = true;
    }
    m_444 = item;
}

void DMSMeasureTwoItem::ComputePoint()
{
    switch (m_464) {
    case 0x219: {       // distance
        double distance;
        if ((m_440->rtti() & 0xff00) == 0x300 && (m_444->rtti() & 0xff00) == 0x300) {
            DMSPoint *point1 = (DMSPoint *)m_440;
            double x1 = ScreenXtoX(point1->m_368);
            double y1 = ScreenYtoY(point1->m_376);
            QString name = point1->dmsName();
            DMSPoint *point2 = (DMSPoint *)m_444;
            double x2 = ScreenXtoX(point2->m_368);
            double y2 = ScreenYtoY(point2->m_376);
            if (point1->dmsExist() && point2->dmsExist()) {
                distance = sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
                setText(QTextCodec::codecForName("GBK")->toUnicode(name.latin1()) + GBK_NAME(point2) + "=" + PointSavePos(distance));
            } else {
                setText(QTextCodec::codecForName("GBK")->toUnicode(name.latin1()) + GBK_NAME(point2) + "=" + DMSBaseAttribute::tr("不存在"));
                distance = 1e100;
            }
            m_376 = name + point2->dmsName();
        } else {
            DMSPoint *point;
            DMSLine *line;
            if ((m_440->rtti() & 0xff00) == 0x300 && (m_444->rtti() & 0xff00) == 0x500) {
                line = (DMSLine *)m_444;
                point = (DMSPoint *)m_440;
            } else if ((m_440->rtti() & 0xff00) == 0x500 && (m_444->rtti() & 0xff00) == 0x300) {
                line = (DMSLine *)m_440;
                point = (DMSPoint *)m_444;
            }
#ifndef __mips__
            else {
                return;         // two lines: the vendor uses pointers that are not set
            }
#endif
            if (line->dmsExist() && point->dmsExist()) {
                tag_CDMSPOINT p;
                Tag_CDMSLine l;
                l.x1 = ScreenXtoX(line->m_368->m_368);
                l.y1 = ScreenYtoY(line->m_368->m_376);
                l.x2 = ScreenXtoX(line->m_372->m_368);
                l.y2 = ScreenYtoY(line->m_372->m_376);
                p.x = ScreenXtoX(point->m_368);
                p.y = ScreenYtoY(point->m_376);
                distance = LinePointdistance(l, p);
                setText(QObject::tr("点") + GBK_NAME(point) + QObject::tr("到") + GBK_NAME(line) + QObject::tr("的距离=") + PointSavePos(distance));
            } else {
                setText(QObject::tr("点") + GBK_NAME(point) + QObject::tr("到") + GBK_NAME(line) + QObject::tr("的距离=不存在"));
                distance = 1e100;
            }
            m_376 = "点" + point->dmsName() + "到" + line->dmsName() + "的距离";
#ifdef __mips__
            qDebug(("name:" + m_376).latin1());
#else
            qDebug("%s", ("name:" + m_376).latin1());       // vendor: the name is the format
#endif
        }
        m_384 = distance;
        break;
    }
    case 0x21a: {       // ratio of two lengths
        DMSLine *line1 = (DMSLine *)m_440;
        DMSLine *line2 = (DMSLine *)m_444;
        if (line2->getLength() < 0.001) {
            setText("m(" + GBK_NAME(line1) + "):m(" + GBK_NAME(line2) + ")= infinity");
            m_376 = "m(" + line1->dmsName() + "):m(" + line2->dmsName() + ")";
            m_384 = 1e100;
        } else {
            double ratio = line1->getLength() / line2->getLength();
            setText("m(" + GBK_NAME(line1) + "):m(" + GBK_NAME(line2) + ")=" + PointSavePos(ratio));
            m_376 = "m(" + line1->dmsName() + "):m(" + line2->dmsName() + ")";
            m_384 = ratio;
        }
        break;
    }
    case 0x909: {       // angle between two lines
        DMSLine *line1 = (DMSLine *)m_440;
        DMSLine *line2 = (DMSLine *)m_444;
        double angle;
        if (line1->dmsExist() && line2->dmsExist()) {
            Tag_CDMSLine l1, l2;
            l1.x1 = ScreenXtoX(line1->m_368->m_368);
            l1.y1 = ScreenYtoY(line1->m_368->m_376);
            l1.x2 = ScreenXtoX(line1->m_372->m_368);
            l1.y2 = ScreenYtoY(line1->m_372->m_376);
            l2.x1 = ScreenXtoX(line2->m_368->m_368);
            l2.y1 = ScreenYtoY(line2->m_368->m_376);
            l2.x2 = ScreenXtoX(line2->m_372->m_368);
            l2.y2 = ScreenYtoY(line2->m_372->m_376);
            l2.type = 0;
            tag_CDMSANGLEVALUE value;
            TwoLineAngle(l1, l2, &value);
            angle = ArcToAngle(value.angle);
            setText(QObject::tr("线") + GBK_NAME(line1) + QObject::tr("与线") + DMSBaseAttribute::tr(line2->dmsName().latin1())
                    + QObject::tr("的夹角=") + PointSavePos(angle));
            m_376 = "线" + line1->dmsName() + "与线" + line2->dmsName() + "的夹角";
        } else {
            setText(QObject::tr("线") + GBK_NAME(line1) + QObject::tr("与线") + GBK_NAME(line2) + QObject::tr("的夹角=不存在"));
            m_376 = "线" + line1->dmsName() + "与线" + line2->dmsName() + "的夹角";
            angle = 1e100;
        }
        m_384 = angle;
        break;
    }
    }
}

void DMSMeasureTwoItem::load(QDataStream &s)
{
    int version;
    s >> version;
    int id;
    if (version > 0) {
        s >> m_464;
        settype(m_464);
        // Vendor: not set for an object that is neither a point nor a line.
        QCanvasItem *object HOST_ZERO;
        s >> id;
        DMSBaseAttribute *item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load First m_pQitem Point!!!");
            return;
        }
        int kind = item->getThisPointer()->rtti() & 0xff00;
        if (kind == 0x300)
            object = (DMSPoint *)item;
        else if (kind == 0x500)
            object = (DMSLine *)item;
#ifndef __mips__
        if (!object) {
            bLoadSuccess = false;
            return;
        }
#endif
        setFirstitem(object);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load Second m_pQitem Point!!!");
            return;
        }
        kind = item->getThisPointer()->rtti() & 0xff00;
        if (kind == 0x300)
            object = (DMSPoint *)item;
        else if (kind == 0x500)
            object = (DMSLine *)item;
        setSeconditem(object);
    }
    if (version > 1) {
        id = 0;
        s >> id;
        m_416 = (id != 0);
    }
    if (version > 2) {
        id = 0;
        s >> id;
        setKind(id);
    }
    if (version > 3) {
        id = 0;
        s >> id;
        m_432 = (id == 1);
    }
    DMSBaseAttribute::load(s);
    showMeasurement();
    setDmsHideName(false);
    if (dmsShown())
        show();
    variablelist.append(this);
}

void DMSMeasureTwoItem::save(QDataStream &s)
{
    s << 4;             // version
    s << m_464;
    DMSBaseAttribute *item HOST_ZERO;
    switch (m_440->rtti() & 0xff00) {
    case 0x300:
        item = (DMSPoint *)m_440;
        break;
    case 0x500:
        item = (DMSLine *)m_440;
        break;
    }
    s << item->m_76;
    switch (m_444->rtti() & 0xff00) {
    case 0x300:
        item = (DMSPoint *)m_444;
        break;
    case 0x500:
        item = (DMSLine *)m_444;
        break;
    }
    s << item->m_76;
    s << (int)m_416;
    s << (int)m_417;
    s << (int)m_432;
    DMSBaseAttribute::save(s);
}

void DMSMeasureTwoItem::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    s << m_464;
    DMSBaseAttribute::saveBaseAttr(s);
}

void DMSMeasureTwoItem::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0)
        s >> m_464;
    DMSBaseAttribute::loadBaseAttr(s);
}

void DMSMeasureTwoItem::setXY(double x, double y)
{
    setX(x);
    setY(y);
}

void DMSMeasureTwoItem::showMeasurement()
{
    ComputePoint();
}

void DMSMeasureTwoItem::settype(int type)
{
    m_464 = type;
}

int DMSMeasureTwoItem::rtti() const
{
    return 0xa04;
}
