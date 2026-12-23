#ifndef DMSRADIUSFAN_H
#define DMSRADIUSFAN_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsfan.h"
#include <qlist.h>
#include "dmsgeotypes.h"

class DMSPoint;
class QCanvas;
class QDataStream;
class QPainter;

class DMSRadiusFan : public DMSFan
{
public:
    DMSRadiusFan(QCanvas *);
    virtual ~DMSRadiusFan();
    virtual int rtti() const { return 1074; }
    virtual void setCircleName();
    virtual void getHandlePoint(QList<DMSPoint> &);
    virtual void ComputePoint();
    virtual void save(QDataStream &);
    virtual void setXYRadius();
    virtual DMSFan *getCopy();
    virtual void load(QDataStream &);
    virtual void drawShape(QPainter &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void setXYArea();
    virtual void setXYCircle();
    void getMirrorLineArc(double &, double &);
    void setStartArc(DMSPoint *);
    void setEndArc(DMSPoint *);
    void SwapStartAndEndPoints();
    void setEndArc(double, double);
    void setStartArc(double, double);

public:
    int                     m_464;    // number of points
    tag_CDMSPOINT *         m_468;    // points on the arc
    DMSPoint *              m_472;
    DMSPoint *              m_476;
};

#endif
