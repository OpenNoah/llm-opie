#ifndef DMSTHREEPOINTSBOW_H
#define DMSTHREEPOINTSBOW_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include <qpointarray.h>
#include <qcanvas.h>
#include <qpoint.h>
#include "dmsgeotypes.h"
#include "dmshostcanvas.h"

class DMSPoint;
class QCanvasItem;
class QCanvasPolygon;
class QDataStream;
class QPainter;

class DMSThreePointsBow : public QCanvasPolygon, public DMSBaseAttribute
{
public:
    DMSThreePointsBow(QCanvas *);
    virtual ~DMSThreePointsBow();
    virtual int getRTTI() { return rtti(); }
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void ComputePoint();
    virtual int rtti() const { return 3221; }
    virtual void draw(QPainter &);
    virtual void drawShape(QPainter &);
    void setBowName();
    void setFirstPoint(DMSPoint *);
    void setSecondPoint(DMSPoint *);
    void setThirdPoint(DMSPoint *);
    void drawBow();

public:
    int                     m_360;    // number of points
    QPointArray             m_364;
    tag_CDMSPOINT *         m_372;    // points on the arc
    QCanvas *               m_376;
    DMSPoint *              m_380;
    DMSPoint *              m_384;
    DMSPoint *              m_388;
    double                  m_392;    // area, -1 if there is none
};

#endif
