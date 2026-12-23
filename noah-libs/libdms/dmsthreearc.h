#ifndef DMSTHREEARC_H
#define DMSTHREEARC_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsarc.h"
#include <qlist.h>
#include "dmsgeotypes.h"

class DMSPoint;
class QCanvas;
class QDataStream;
class QPainter;

class DMSThreeArc : public DMSArc
{
public:
    DMSThreeArc(QCanvas *);
    virtual ~DMSThreeArc();
    virtual int rtti() const { return 1060; }
    virtual void setArcName();
    virtual void getHandlePoint(QList<DMSPoint> &);
    virtual void save(QDataStream &);
    virtual void ComputePoint();
    virtual void setXYRadius();
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void draw(QPainter &);
    virtual void drawShape(QPainter &);
    virtual void setXYCircle();
    DMSPoint *getCenter();
    void setMiddlePoint(DMSPoint *);

public:
    DMSPoint *              m_460;
    int                     m_464;    // number of points
    tag_CDMSPOINT *         m_468;    // points on the arc
};

#endif
