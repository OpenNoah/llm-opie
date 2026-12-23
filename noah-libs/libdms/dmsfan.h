#ifndef DMSFAN_H
#define DMSFAN_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmscircle.h"
#include <qlist.h>

class DMSPoint;
class QCanvas;
class QDataStream;
class QPainter;
class QTimerEvent;

class DMSFan : public DMSCircle
{
public:
    DMSFan(QCanvas *);
    virtual ~DMSFan();
    virtual DMSFan *getCopy();
    virtual int rtti() const { return 1072; }
    virtual void timerEvent(QTimerEvent *);
    virtual void AnimateFocus(int, int);
    virtual void getHandlePoint(QList<DMSPoint> &);
    virtual void ComputePoint();
    virtual void compute();
    virtual void drawShape(QPainter &);
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);

public:
    int                     m_448;    // start angle, degrees
    int                     m_452;    // extent, degrees
    double                  m_456;
};

#endif
