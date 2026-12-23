#ifndef DMSTRAPEZOID_H
#define DMSTRAPEZOID_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dms4p.h"

class QCanvas;
class QDataStream;

class DMSTrapezoid : public DMS4P
{
public:
    DMSTrapezoid(QCanvas *);
    virtual ~DMSTrapezoid();
    virtual int rtti() const { return 1845; }
    virtual void ComputePoint();
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);

public:
    double                  m_472;
};

#endif
