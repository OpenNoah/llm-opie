#ifndef DMSANGLEMARK_H
#define DMSANGLEMARK_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsthreepointangle.h"

class DMSPoint;
class QCanvas;
class QDataStream;
class QTimerEvent;

class DMSAngleMark : public DMSAngle
{
public:
    DMSAngleMark(QCanvas *);
    virtual ~DMSAngleMark();
    virtual void AnimateFocus(int, int);
    virtual void timerEvent(QTimerEvent *);
    virtual int rtti() const { return 2336; }
    virtual void ComputePoint();
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    void setAngleArcType(int);

public:
    DMSPoint *              m_400;
    DMSPoint *              m_404;
    DMSPoint *              m_408;
    int                     m_412;
    int                     m_416;
    int                     m_420;    // not seen in use
};

#endif
