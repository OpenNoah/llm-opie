#ifndef DMSDIAMETERCIRCLE_H
#define DMSDIAMETERCIRCLE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmscircle.h"
#include <qlist.h>

class DMSPoint;
class QCanvas;
class QDataStream;

class DMSDiameterCircle : public DMSCircle
{
public:
    DMSDiameterCircle(QCanvas *);
    virtual ~DMSDiameterCircle();
    virtual int rtti() const { return 1043; }
    virtual void ComputePoint();
    virtual void setCircleName();
    virtual void getHandlePoint(QList<DMSPoint> &);
    virtual void save(QDataStream &);
    virtual void setXYRadius();
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    void setSecondPoint(DMSPoint *);
    void setFirstPoint(DMSPoint *);

public:
    DMSPoint *              m_448;
    DMSPoint *              m_452;
};

#endif
