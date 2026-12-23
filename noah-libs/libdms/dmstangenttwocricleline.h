#ifndef DMSTANGENTTWOCRICLELINE_H
#define DMSTANGENTTWOCRICLELINE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include <qcanvas.h>

class DMSCircle;
class DMSTangent2CLine;
class QCanvasItem;
class QCanvasPolygonalItem;
class QDataStream;
class QPainter;

class DMSTangentTwoCricleLine : public QCanvasPolygonalItem, public DMSBaseAttribute
{
public:
    DMSTangentTwoCricleLine(QCanvas *);
    virtual ~DMSTangentTwoCricleLine();
    virtual int getRTTI() { return rtti(); }
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void setDmsHide(bool);
    virtual void ComputePoint();
    virtual QPointArray areaPoints() const { return QPointArray(); }
    virtual int rtti() const { return 17; }
    virtual void drawShape(QPainter &);
    void setDmsNameString();
    void setFirstRelCircle(DMSCircle *);
    void setSecondRelCircle(DMSCircle *);
    void setisInline(int);

public:
    DMSCircle *             m_352;
    DMSCircle *             m_356;
    bool                    m_360;
    int                     m_364;
    DMSTangent2CLine *      m_368;
    DMSTangent2CLine *      m_372;
};

#endif
