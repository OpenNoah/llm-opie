// A value measured at one object (coordinate, slope, length, radius, angle, perimeter, area), shown as a variable.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <qobject.h>
#include <qtextcodec.h>

#include "dmsarc.h"
#include "dmscircle.h"
#include "dmsfan.h"
#include "dmsglobals.h"
#include "dmsline.h"
#include "dmsmeasureitem.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmsradiusarc.h"
#include "dmsregion.h"
#include "dmsthreearc.h"
#include "dmsthreefan.h"
#include "dmsthreepointsbow.h"

// the name of an object, which is held as Latin-1 with the bytes of GBK
#define GBK_NAME(item) QTextCodec::codecForName("GBK")->toUnicode((item)->dmsName().latin1())

void DMSMeasureItem::ComputePoint()
{
    int kind = m_440->rtti();
    switch (kind) {
    case 0x301:
    case 0x302:
    case 0x304:
    case 0x305:
    case 0x306: {
        DMSPoint *item = (DMSPoint *)m_440;
        if (m_464 == 0x108) {
            if (item->dmsExist()) {
                m_384 = item->m_392;
                setText(GBK_NAME(item) + ".x=" + PointSavePos(m_384));
                m_412 = 0;
            } else {
                m_384 = 1e100;
                setText(GBK_NAME(item) + ".x=" + DMSBaseAttribute::tr("不存在"));
                m_412 = 2;
            }
            m_376 = item->dmsName() + ".x";
        } else if (m_464 == 0x109) {
            if (item->dmsExist()) {
                m_384 = item->m_384;
                setText(GBK_NAME(item) + ".y=" + PointSavePos(m_384));
                m_412 = 0;
            } else {
                m_384 = 1e100;
                setText(GBK_NAME(item) + ".y=" + DMSBaseAttribute::tr("不存在"));
                m_412 = 2;
            }
            m_376 = item->dmsName() + ".y";
        }
        break;
    }
    case 0x411:
    case 0x412:
    case 0x413:
    case 0x414:
    case 0x416:
    case 0x440: {
        DMSCircle *item = (DMSCircle *)m_440;
        setModified(true);
        if (m_464 == 0x716) {
            if (item->dmsExist()) {
                item->setXYCircle();
                m_384 = item->m_424;
                setText(QObject::tr("圆周长") + GBK_NAME(item) + "=" + PointSavePos(m_384));
                m_412 = 0;
            } else {
                m_384 = 1e100;
                setText(QObject::tr("圆周长") + GBK_NAME(item) + "=" + QObject::tr("不存在"));
                m_412 = 2;
            }
            m_376 = "圆周长" + item->dmsName();
        } else if (m_464 == 0x715) {
            if (item->dmsExist()) {
                item->setXYArea();
                m_384 = item->m_416;
                setText(QObject::tr("面积") + GBK_NAME(item) + "=" + PointSavePos(m_384));
                m_412 = 0;
            } else {
                m_384 = 1e100;
                setText(QObject::tr("面积") + GBK_NAME(item) + "=" + QObject::tr("不存在"));
                m_412 = 2;
            }
            m_376 = "面积" + item->dmsName();
        } else if (m_464 == 0x717) {
            if (item->dmsExist()) {
                item->setXYRadius();
                m_384 = item->m_392;
                setText(QObject::tr("半径") + GBK_NAME(item) + "=" + PointSavePos(m_384));
                m_412 = 0;
            } else {
                m_384 = 1e100;
                setText(QObject::tr("半径") + GBK_NAME(item) + "=" + QObject::tr("不存在"));
                m_412 = 2;
            }
            m_376 = "半径" + item->dmsName();
        }
        break;
    }
    case 0x530:
    case 0x532:
    case 0x533:
    case 0x540: {
        DMSLine *item = (DMSLine *)m_440;
        if (m_464 == 0x217) {
            double k;
            if (item->dmsExist()) {
                k = item->getLinek();
                if (k == 1e100) {
                    setText(QObject::tr("斜率") + GBK_NAME(item) + QObject::tr("不存在"));
                    m_412 = 2;
                } else {
                    setText(QObject::tr("斜率") + GBK_NAME(item) + "=" + PointSavePos(k));
                    m_412 = 0;
                }
            } else {
                setText(QObject::tr("斜率") + GBK_NAME(item) + "=" + QObject::tr("不存在"));
                k = 1e100;
                m_412 = 2;
            }
            m_384 = k;
            m_376 = "斜率" + item->dmsName();
            m_392 = QString::number(m_384, 'g', 8);
        } else if (m_464 == 0x218) {
            if (item->dmsExist()) {
                m_384 = item->getLength();
                setText(QObject::tr("长度") + GBK_NAME(item) + "=" + PointSavePos(m_384));
                m_412 = 0;
            } else {
                m_384 = 1e100;
                setText(QObject::tr("长度") + GBK_NAME(item) + "=" + QObject::tr("不存在"));
                m_412 = 2;
            }
            m_376 = "长度" + item->dmsName();
        }
        break;
    }
    case 0x511:
    case 0x512:
    case 0x513:
    case 0x514:
    case 0x516:
    case 0x517:
    case 0x550: {
        DMSLine *item = (DMSLine *)m_440;
        setModified(true);
        if (m_464 == 0x217) {
            double k;
            if (item->dmsExist()) {
                k = item->getLinek();
                if (k == 1e100) {
                    setText(QObject::tr("斜率") + GBK_NAME(item) + QObject::tr("不存在"));
                    m_412 = 2;
                } else {
                    setText(QObject::tr("斜率") + GBK_NAME(item) + "=" + PointSavePos(k));
                    m_412 = 0;
                }
            } else {
                setText(QObject::tr("斜率") + GBK_NAME(item) + "=" + QObject::tr("不存在"));
                k = 0;
                m_412 = 2;
            }
            m_384 = k;
            m_376 = "斜率" + item->dmsName();
        }
        break;
    }
    case 0x422:
    case 0x423:
    case 0x424: {
        DMSArc *item = (DMSArc *)m_440;
        item->setArcName();
        item->setDmsHideName(false);
        if (m_464 == 0x405) {
            if (item->dmsExist()) {
                item->setXYArc();
                m_384 = item->m_448;
                setText(QObject::tr("弧角度") + GBK_NAME(item) + "=" + PointSavePos(m_384));
                m_412 = 0;
            } else {
                m_384 = 1e100;
                setText(QObject::tr("弧角度") + GBK_NAME(item) + "=" + QObject::tr("不存在"));
                m_412 = 2;
            }
            m_376 = "弧角度" + item->dmsName();
        } else if (m_464 == 0x716) {
            if (item->dmsExist()) {
                item->setXYCircle();
                m_384 = item->m_432;
                setText(QObject::tr("弧周长") + GBK_NAME(item) + "=" + PointSavePos(m_384));
                m_412 = 0;
            } else {
                m_384 = 1e100;
                setText(QObject::tr("弧周长") + GBK_NAME(item) + "=" + QObject::tr("不存在"));
                m_412 = 2;
            }
            m_376 = "弧周长" + item->dmsName();
        } else if (m_464 == 0x717) {
            if (item->dmsExist()) {
                item->setXYRadius();
                m_384 = item->m_440;
                setText(QObject::tr("半径") + GBK_NAME(item) + "=" + PointSavePos(m_384));
                m_412 = 0;
            } else {
                m_384 = 1e100;
                setText(QObject::tr("半径") + GBK_NAME(item) + "=" + QObject::tr("不存在"));
                m_412 = 2;
            }
            m_376 = "半径" + item->dmsName();
        }
        break;
    }
    case 0x432:
    case 0x433: {
        DMSFan *item = (DMSFan *)m_440;
        item->setCircleName();
        item->setDmsHideName(false);
        if (m_464 == 0x405) {
            m_384 = item->m_452;
            setText(QObject::tr("弧角度") + GBK_NAME(item) + "=" + PointSavePos(m_384));
            m_376 = "弧角度" + item->dmsName();
            m_412 = 0;
        } else if (m_464 == 0x716) {
            if (item->dmsExist()) {
                item->setXYCircle();
                m_384 = item->m_424;
                setText(QObject::tr("弧周长") + GBK_NAME(item) + "=" + PointSavePos(m_384));
                m_412 = 0;
            } else {
                m_384 = 1e100;
                setText(QObject::tr("弧周长") + GBK_NAME(item) + "=" + QObject::tr("不存在"));
                m_412 = 2;
            }
            m_376 = "弧周长" + item->dmsName();
        } else if (m_464 == 0x717) {
            if (item->dmsExist()) {
                item->setXYRadius();
                m_384 = item->m_392;
                setText(QObject::tr("半径") + GBK_NAME(item) + "=" + PointSavePos(m_384));
                m_412 = 0;
            } else {
                m_384 = 1e100;
                setText(QObject::tr("半径") + GBK_NAME(item) + "=" + QObject::tr("不存在"));
                m_412 = 2;
            }
            m_376 = "半径" + item->dmsName();
        } else if (m_464 == 0x715) {
            if (item->dmsExist()) {
                item->setXYArea();
                m_384 = item->m_416;
                setText(QObject::tr("面积") + GBK_NAME(item) + "=" + PointSavePos(m_384));
                m_412 = 0;
            } else {
                m_384 = 1e100;
                setText(QObject::tr("面积") + GBK_NAME(item) + "=" + QObject::tr("不存在"));
                m_412 = 2;
            }
            m_376 = "面积" + item->dmsName();
        }
        break;
    }
    case 0x740: {
        DMSRegion *item = (DMSRegion *)m_440;
        item->setRegionName();
        item->setDmsHideName(false);
        setModified(true);
        if (m_464 == 0x716) {
            if (item->dmsExist()) {
                item->setRegionCircle();
                m_384 = item->m_404;
                setText(QObject::tr("周长") + GBK_NAME(item) + "=" + PointSavePos(m_384));
                m_412 = 0;
            } else {
                m_384 = 1e100;
                setText(QObject::tr("周长") + GBK_NAME(item) + "=" + QObject::tr("不存在"));
                m_412 = 2;
            }
            m_376 = "周长" + item->dmsName();
        } else if (m_464 == 0x715) {
            if (item->dmsExist()) {
                item->setRegionArea();
                m_384 = item->m_408;
                setText(QObject::tr("面积") + GBK_NAME(item) + "=" + PointSavePos(m_384));
                m_412 = 0;
            } else {
                m_384 = 1e100;
                setText(QObject::tr("面积") + GBK_NAME(item) + "=" + QObject::tr("不存在"));
                m_412 = 2;
            }
            m_376 = "面积" + item->dmsName();
        }
        break;
    }
    case 0xc95: {
        m_384 = ((DMSThreePointsBow *)m_440)->m_392;
        if (m_384 < 0)
            setText(QObject::tr("面积") + ((DMSThreePointsBow *)m_440)->dmsName() + QObject::tr("=不存在"));
        else
            setText(QObject::tr("面积") + ((DMSThreePointsBow *)m_440)->dmsName() + "=" + PointSavePos(m_384));
        m_376 = "面积" + ((DMSThreePointsBow *)m_440)->dmsName();
        break;
    }
    }
}

void DMSMeasureItem::load(QDataStream &s)
{
    int version;
    s >> version;
    int id;
    if (version > 0) {
        s >> m_464;
        settype(m_464);
        s >> id;
        DMSBaseAttribute *item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load  m_pQitem Point!!!,,,id=%d", id);
            return;
        }
        switch (item->getThisPointer()->rtti()) {
        case 0x301:
        case 0x302:
        case 0x304:
        case 0x305:
        case 0x306:
            item = (DMSBaseAttribute *)(QCanvasItem *)(DMSPoint *)item;
            break;
        case 0x411:
        case 0x412:
        case 0x413:
        case 0x414:
        case 0x416:
        case 0x432:
        case 0x433:
        case 0x440:
            item = (DMSBaseAttribute *)(QCanvasItem *)(DMSCircle *)item;
            break;
        case 0x422:
        case 0x423:
        case 0x424:
            item = (DMSBaseAttribute *)(QCanvasItem *)(DMSArc *)item;
            break;
        case 0x511:
        case 0x512:
        case 0x513:
        case 0x514:
        case 0x516:
        case 0x517:
        case 0x530:
        case 0x532:
        case 0x533:
        case 0x540:
        case 0x550:
            item = (DMSBaseAttribute *)(QCanvasItem *)(DMSLine *)item;
            break;
        case 0x740:
            item = (DMSBaseAttribute *)(QCanvasItem *)(DMSRegion *)item;
            break;
#ifndef __mips__
        // Forgotten by the vendor, but not reached there: save() has written a wrong number.
        case 0xc95:
            item = (DMSBaseAttribute *)(QCanvasItem *)(DMSThreePointsBow *)item;
            break;
#endif
        }
        setQitem((QCanvasItem *)item);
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
    if (dmsShown())
        show();
    variablelist.append(this);
    setDmsHideName(false);
}

DMSMeasureItem::~DMSMeasureItem()
{
    if (!m_440)
        return;
    switch (m_440->rtti()) {
    case 0x301:
    case 0x302:
    case 0x304:
    case 0x305:
    case 0x306:
        ((DMSPoint *)m_440)->RemovefromList(this);
        break;
    case 0x411:
        ((DMSCircle *)m_440)->RemoveFromRel(this);
        break;
    case 0x412:
        ((DMSCircle *)m_440)->RemoveFromRel(this);
        break;
    case 0x413:
        ((DMSCircle *)m_440)->RemoveFromRel(this);
        break;
    case 0x414:
        ((DMSCircle *)m_440)->RemoveFromRel(this);
        break;
    case 0x416:
        ((DMSCircle *)m_440)->RemoveFromRel(this);
        break;
    case 0x432:
        ((DMSCircle *)m_440)->RemoveFromRel(this);
        break;
    case 0x440:
        ((DMSCircle *)m_440)->RemoveFromRel(this);
        break;
    case 0x422:
        ((DMSArc *)m_440)->RemoveFromRel(this);
        break;
    case 0x424: {
        DMSThreeArc *item = (DMSThreeArc *)m_440;
        item->m_412->RemovefromList(this);
        item->m_416->RemovefromList(this);
        item->m_460->RemovefromList(this);
        break;
    }
    case 0x423: {
        DMSRadiusArc *item = (DMSRadiusArc *)m_440;
        item->m_412->RemovefromList(this);
        item->m_416->RemovefromList(this);
        break;
    }
    case 0x433: {
        DMSThreeFan *item = (DMSThreeFan *)m_440;
        item->m_464->RemovefromList(this);
        item->m_468->RemovefromList(this);
        item->m_472->RemovefromList(this);
        break;
    }
    case 0x511:
    case 0x512:
    case 0x513:
    case 0x514:
    case 0x516:
    case 0x517:
    case 0x530:
    case 0x532:
    case 0x533:
    case 0x540:
    case 0x550:
        ((DMSLine *)m_440)->RemoveFromRel(this);
        break;
    case 0x740:
        ((DMSRegion *)m_440)->RemoveFromRel(this);
        break;
    }
}

void DMSMeasureItem::setQitem(QCanvasItem *item)
{
    m_440 = item;
    switch (m_440->rtti()) {
    case 0x301:
    case 0x302:
    case 0x304:
    case 0x305:
    case 0x306:
        ((DMSPoint *)m_440)->AddToList(this);
        break;
    case 0x411:
        ((DMSCircle *)m_440)->AddToRel(this);
        break;
    case 0x413:
        ((DMSCircle *)m_440)->AddToRel(this);
        break;
    case 0x412:
        ((DMSCircle *)m_440)->AddToRel(this);
        break;
    case 0x414:
        ((DMSCircle *)m_440)->AddToRel(this);
        break;
    case 0x416:
        ((DMSCircle *)m_440)->AddToRel(this);
        break;
    case 0x432:
        ((DMSCircle *)m_440)->AddToRel(this);
        break;
    case 0x440:
        ((DMSCircle *)m_440)->AddToRel(this);
        break;
    case 0x424: {
        DMSThreeArc *item = (DMSThreeArc *)m_440;
        item->m_412->AddToList(this);
        item->m_416->AddToList(this);
        item->m_460->AddToList(this);
        break;
    }
    case 0x423: {
        DMSRadiusArc *item = (DMSRadiusArc *)m_440;
        item->m_412->AddToList(this);
        item->m_416->AddToList(this);
        break;
    }
    case 0x433: {
        DMSThreeFan *item = (DMSThreeFan *)m_440;
        item->m_464->AddToList(this);
        item->m_468->AddToList(this);
        item->m_472->AddToList(this);
        break;
    }
    case 0x511:
    case 0x512:
    case 0x513:
    case 0x514:
    case 0x516:
    case 0x517:
    case 0x530:
    case 0x532:
    case 0x533:
    case 0x540:
    case 0x550:
        ((DMSLine *)m_440)->AddToRel(this);
        break;
    case 0x740:
        ((DMSRegion *)m_440)->AddToRel(this);
        break;
    case 0xc95:
        ((DMSThreePointsBow *)m_440)->AddToRel(this);
        break;
    case 0x422:
        ((DMSArc *)m_440)->AddToRel(this);
        break;
    }
}

DMSMeasureItem::DMSMeasureItem(QCanvas *canvas)
    : DMSVariables(canvas)
{
    m_440 = 0;
    m_408 = true;
}

void DMSMeasureItem::setXY(double x, double y)
{
    setX(x);
    setY(y);
}

void DMSMeasureItem::save(QDataStream &s)
{
    s << 4;             // version
    s << m_464;
    DMSBaseAttribute *item;
    switch (m_440->rtti()) {
    case 0x301:
    case 0x302:
    case 0x304:
    case 0x305:
    case 0x306:
        item = (DMSPoint *)m_440;
        break;
    case 0x411:
    case 0x412:
    case 0x413:
    case 0x414:
    case 0x416:
    case 0x432:
    case 0x433:
    case 0x440:
        item = (DMSCircle *)m_440;
        break;
    case 0x422:
    case 0x423:
    case 0x424:
        item = (DMSArc *)m_440;
        break;
    case 0x511:
    case 0x512:
    case 0x513:
    case 0x514:
    case 0x516:
    case 0x517:
    case 0x530:
    case 0x532:
    case 0x533:
    case 0x540:
    case 0x550:
        item = (DMSLine *)m_440;
        break;
    case 0x740:
        item = (DMSRegion *)m_440;
        break;
#ifndef __mips__
    // Forgotten by the vendor: item is not set, the number written is read from the code of this function, and the
    // file cannot be loaded.
    case 0xc95:
        item = (DMSThreePointsBow *)m_440;
        break;
#endif
    }
    s << item->m_76;
    s << (int)m_416;
    s << (int)m_417;
    s << (int)m_432;
    DMSBaseAttribute::save(s);
}

void DMSMeasureItem::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    s << m_464;
    DMSBaseAttribute::saveBaseAttr(s);
}

void DMSMeasureItem::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0)
        s >> m_464;
    DMSBaseAttribute::loadBaseAttr(s);
}

int DMSMeasureItem::rtti() const
{
    return 0xa03;
}

void DMSMeasureItem::settype(int type)
{
    m_464 = type;
}

void DMSMeasureItem::showMeasurement()
{
    ComputePoint();
}
