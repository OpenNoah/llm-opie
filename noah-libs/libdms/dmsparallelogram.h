#ifndef DMSPARALLELOGRAM_H
#define DMSPARALLELOGRAM_H

#include "dms4p.h"

class QCanvas;
class QDataStream;

class DMSParallelogram : public DMS4P
{
public:
    DMSParallelogram(QCanvas *);
    virtual ~DMSParallelogram();
    virtual int rtti() const { return 1843; }
    virtual void ComputePoint();
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
};

#endif
