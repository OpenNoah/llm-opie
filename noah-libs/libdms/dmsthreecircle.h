#ifndef DMSTHREECIRCLE_H
#define DMSTHREECIRCLE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmscircle.h"
#include <qlist.h>

class DMSPoint;
class QCanvas;
class QDataStream;
class QPainter;

class DMSThreeCircle : public DMSCircle
{
public:
    DMSThreeCircle(QCanvas *);
    virtual ~DMSThreeCircle();
    virtual void draw(QPainter &);
    virtual int rtti() const { return 1044; }
    virtual void setCircleName();
    virtual void ComputePoint();
    virtual void compute();
    virtual void drawShape(QPainter &);
    virtual void getHandlePoint(QList<DMSPoint> &);
    virtual void save(QDataStream &);
    virtual void setXYRadius();
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    void setThirdPoint(DMSPoint *);
    void setSecondPoint(DMSPoint *);
    void setFirstPoint(DMSPoint *);

public:
    DMSPoint *              m_448;
    DMSPoint *              m_452;
    DMSPoint *              m_456;
    int                     m_460;    // not seen in use
    int                     m_464;
    int                     m_468;
    int                     m_472;
    int                     m_476;
    int                     m_480;
    int                     m_484;
    int                     m_488;
    int                     m_492;
    bool                    m_496;
    int                     m_500;    // not seen in use
};

#endif
