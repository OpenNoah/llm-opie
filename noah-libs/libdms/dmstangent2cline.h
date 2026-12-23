#ifndef DMSTANGENT2CLINE_H
#define DMSTANGENT2CLINE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmstangentlinebase.h"

class DMSCircle;
class DMSTangentTwoCricleLine;
class QCanvas;
class QDataStream;

class DMSTangent2CLine : public DMSTangentLineBase
{
public:
    DMSTangent2CLine(QCanvas *);
    virtual ~DMSTangent2CLine();
    virtual int rtti() const { return 1303; }
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    DMSCircle *getTangentItem2();
    DMSCircle *getTangentItem1();

public:
    DMSTangentTwoCricleLine *m_492;
};

#endif
