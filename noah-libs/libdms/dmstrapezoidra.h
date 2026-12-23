#ifndef DMSTRAPEZOIDRA_H
#define DMSTRAPEZOIDRA_H

#include "dms4p.h"

class QCanvas;
class QDataStream;

class DMSTrapezoidRA : public DMS4P
{
public:
    DMSTrapezoidRA(QCanvas *);
    virtual ~DMSTrapezoidRA();
    virtual int rtti() const { return 1847; }
    virtual void ComputePoint();
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
};

#endif
