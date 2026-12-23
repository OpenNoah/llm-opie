#ifndef DMSTANGENT1CLINE_H
#define DMSTANGENT1CLINE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmstangentlinebase.h"

class DMSFiveConic;
class DMSTangentLine;
class QCanvas;
class QDataStream;

class DMSTangent1CLine : public DMSTangentLineBase
{
public:
    DMSTangent1CLine(QCanvas *);
    virtual ~DMSTangent1CLine();
    virtual int rtti() const { return 1302; }
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    DMSFiveConic *getTangentItem();

public:
    DMSTangentLine *        m_492;
};

#endif
