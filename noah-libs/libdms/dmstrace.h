#ifndef DMSTRACE_H
#define DMSTRACE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include "dmshostcanvas.h"
#include <qpointarray.h>
#include <qcanvas.h>
#include <qpoint.h>

class DMSONPoint;
class DMSPoint;
class QCanvasItem;
class QCanvasPolygon;
class QDataStream;
class QPainter;

class DMSTrace : public QCanvasPolygon, public DMSBaseAttribute
{
public:
    DMSTrace(QCanvas *);
    virtual ~DMSTrace();
    virtual int getRTTI() { return rtti(); }
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void ComputePoint();
    virtual int rtti() const { return 257; }
    virtual void draw(QPainter &);
    void setRelatePoint(DMSONPoint *, DMSPoint *);

public:
    DMSONPoint *            m_360;
    DMSPoint *              m_364;
    QPointArray             m_368;
};

#endif
