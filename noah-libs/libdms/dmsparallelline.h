#ifndef DMSPARALLELLINE_H
#define DMSPARALLELLINE_H

#include "dmstwoline.h"

class QCanvas;
class QDataStream;

class DMSParallelLine : public DMSTwoLine
{
public:
    DMSParallelLine(QCanvas *);
    virtual ~DMSParallelLine();
    virtual void ComputePoint();
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual int rtti() const;
};

#endif
