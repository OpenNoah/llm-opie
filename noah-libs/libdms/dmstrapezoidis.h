#ifndef DMSTRAPEZOIDIS_H
#define DMSTRAPEZOIDIS_H

#include "dms4p.h"

class QCanvas;
class QDataStream;

class DMSTrapezoidIS : public DMS4P
{
public:
    DMSTrapezoidIS(QCanvas *);
    virtual ~DMSTrapezoidIS();
    virtual int rtti() const { return 1846; }
    virtual void ComputePoint();
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
};

#endif
