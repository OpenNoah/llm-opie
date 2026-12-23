#ifndef DMSDIAMETERARC_H
#define DMSDIAMETERARC_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsarc.h"
#include <qlist.h>

class DMSPoint;
class QCanvas;
class QDataStream;

class DMSDiameterArc : public DMSArc
{
public:
    DMSDiameterArc(QCanvas *);
    virtual ~DMSDiameterArc();
    virtual int rtti() const { return 1059; }
    virtual void setArcName();
    virtual void ComputePoint();
    virtual void getHandlePoint(QList<DMSPoint> &);
    virtual void save(QDataStream &);
    virtual void setXYRadius();
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void setXYCircle();

public:
    int                     m_460;    // not seen in use
};

#endif
