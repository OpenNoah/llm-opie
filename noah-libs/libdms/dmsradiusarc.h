#ifndef DMSRADIUSARC_H
#define DMSRADIUSARC_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsarc.h"
#include <qlist.h>
#include "dmsgeotypes.h"

class DMSPoint;
class QCanvas;
class QDataStream;
class QPainter;

class DMSRadiusArc : public DMSArc
{
public:
    DMSRadiusArc(QCanvas *);
    virtual ~DMSRadiusArc();
    virtual int getDmsArcStyle() { return m_376; }
    virtual void setDmsArcStyle(int value) { m_376 = value; }
    virtual int rtti() const { return 1058; }
    virtual void setArcName();
    virtual void getHandlePoint(QList<DMSPoint> &);
    virtual void ComputePoint();
    virtual void save(QDataStream &);
    virtual void setXYRadius();
    virtual void setXYArc();
    virtual void drawShape(QPainter &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void setXYCircle();

public:
    int                     m_460;    // number of points
    tag_CDMSPOINT *         m_464;    // points on the arc
    bool                    m_468;    // points are valid
};

#endif
