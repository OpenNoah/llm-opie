#ifndef DMSRADIUSCIRCLE_H
#define DMSRADIUSCIRCLE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmscircle.h"
#include <qlist.h>

class DMSPoint;
class QCanvas;
class QDataStream;

class DMSRadiusCircle : public DMSCircle
{
public:
    DMSRadiusCircle(QCanvas *);
    virtual ~DMSRadiusCircle();
    virtual int rtti() const { return 1042; }
    virtual void setCircleName();
    virtual void getHandlePoint(QList<DMSPoint> &);
    virtual void ComputePoint();
    virtual void save(QDataStream &);
    virtual void setXYRadius();
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    void setCirclePoint(DMSPoint *);

public:
    bool                    m_445;
    DMSPoint *              m_448;
    int                     m_452;    // not seen in use
};

#endif
