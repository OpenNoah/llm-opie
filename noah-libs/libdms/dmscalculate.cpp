// The value an object is made with (ratio, radius, length, angle), shown as a variable.

#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmscolors.h"
#include "dmscalculate.h"
#include "dmsconstradiuscircle.h"
#include "dmsellipse.h"
#include "dmsglobals.h"
#include "dmshyperbola.h"
#include "dmslengthsegment.h"
#include "dmsmpoint.h"
#include "dmsobjectlist.h"
#include "dmsthreepointangle.h"

DMSCalculate::DMSCalculate(QCanvas *canvas)
    : DMSVariables(canvas)
{
    m_456 = 0;
}

DMSCalculate::~DMSCalculate()
{
}

void DMSCalculate::ComputePoint()
{
    QString text = "";      // not used in the end
    if (m_456) {
        switch (m_456->rtti()) {
        case 0x304: {
            DMSMPoint *item = (DMSMPoint *)m_456;
            setvariablename(item->m_496->dmsName() + item->dmsName() + ":" + item->dmsName() + item->m_500->dmsName());
            break;
        }
        case 0x440: {
            DMSConstRadiusCircle *item = (DMSConstRadiusCircle *)m_456;
            setvariablename("圆" + item->dmsName() + "半径");
            break;
        }
        case 0x540: {
            DMSLengthSegment *item = (DMSLengthSegment *)m_456;
            setvariablename("线段" + item->dmsName() + "长度");
            break;
        }
        case 0x822: {
            DMSLineConstAngle *item = (DMSLineConstAngle *)m_456;
            setvariablename(item->dmsName());
            break;
        }
        case 0x821: {
            DMSTwoPointConstAngle *item = (DMSTwoPointConstAngle *)m_456;
            setvariablename(item->dmsName());
            if (item->m_400 && item->m_404 && item->m_416)
                text = "∠" + item->m_400->dmsName() + item->m_404->dmsName() + item->m_416->dmsName() + "=";
            break;
        }
        case 0x621: {
            DMSEllipseFocusLenght *item = (DMSEllipseFocusLenght *)m_456;
            setvariablename(item->dmsName());
            break;
        }
        case 0x632: {
            DMSHyperbolaFocusLenght *item = (DMSHyperbolaFocusLenght *)m_456;
            setvariablename(item->dmsName());
            break;
        }
        }
    }
    DMSVariables::ComputePoint();
}

void DMSCalculate::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 1) {
        int id = 0;
        s >> id;
        if (id < 100000) {
            DMSBaseAttribute *item = m_pDMSObjectList->find(id);
            if (!item) {
                bLoadSuccess = false;
                qWarning("load DMSPerBisector Point!!!");       // the vendor's text
                return;
            }
            QCanvasItem *object = 0;
            switch (item->getRTTI()) {
            case 0x304:
                object = (DMSMPoint *)item;
                break;
            case 0x440:
                object = (DMSConstRadiusCircle *)item;
                break;
            case 0x540:
                object = (DMSLengthSegment *)item;
                break;
            case 0x821:
                object = (DMSTwoPointConstAngle *)item;
                break;
            case 0x822:
                object = (DMSLineConstAngle *)item;
                break;
            case 0x621:
                object = (DMSEllipseFocusLenght *)item;
                break;
            case 0x632:
                object = (DMSHyperbolaFocusLenght *)item;
                break;
            }
            setQitem(object);
        } else {
            m_456 = 0;
        }
    } else {
        m_456 = 0;
    }
    DMSVariables::load(s);
    showCalculate();
    setDmsHideName(false);
    if (m_376 == "")
        variablelist.remove(this);
}

void DMSCalculate::setQitem(QCanvasItem *item)
{
#ifndef __mips__
    if (!item)          // another kind of object in a file, the vendor uses address 0
        return;
#endif
    m_456 = item;
    switch (m_456->rtti()) {
    case 0x304:
        ((DMSMPoint *)m_456)->AddToList(this);
        break;
    case 0x440:
        ((DMSConstRadiusCircle *)m_456)->getCenter()->AddToList(this);
        break;
    case 0x540:
        ((DMSLengthSegment *)m_456)->AddToRel(this);
        break;
    case 0x821:
        ((DMSTwoPointConstAngle *)m_456)->AddToRel(this);
        break;
    case 0x822:
        ((DMSLineConstAngle *)m_456)->AddToRel(this);
        break;
    case 0x621:
        ((DMSEllipseFocusLenght *)m_456)->AddToRel(this);
        break;
    case 0x632:
        ((DMSHyperbolaFocusLenght *)m_456)->AddToRel(this);
        break;
    }
}

void DMSCalculate::setXY(double x, double y)
{
    setX(x);
    setY(y);
}

void DMSCalculate::save(QDataStream &s)
{
    s << 2;             // version
    if (m_456) {
        DMSBaseAttribute *item = 0;
        switch (m_456->rtti()) {
        case 0x304:
            item = (DMSMPoint *)m_456;
            break;
        case 0x440:
            item = (DMSConstRadiusCircle *)m_456;
            break;
        case 0x540:
            item = (DMSLengthSegment *)m_456;
            break;
        case 0x821:
            item = (DMSTwoPointConstAngle *)m_456;
            break;
        case 0x822:
            item = (DMSLineConstAngle *)m_456;
            break;
        case 0x621:
            item = (DMSEllipseFocusLenght *)m_456;
            break;
        case 0x632:
            item = (DMSHyperbolaFocusLenght *)m_456;
            break;
        }
#ifndef __mips__
        if (!item)      // vendor: reads address 0
            s << 100000;
        else
#endif
        s << item->m_76;
    } else {
        s << 100000;
    }
    DMSVariables::save(s);
}

void DMSCalculate::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSVariables::saveBaseAttr(s);
}

void DMSCalculate::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSVariables::loadBaseAttr(s);
}

void DMSCalculate::showCalculate()
{
    ComputePoint();
}

int DMSCalculate::rtti() const
{
    return 0xa02;
}
