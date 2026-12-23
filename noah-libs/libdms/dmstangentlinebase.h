#ifndef DMSTANGENTLINEBASE_H
#define DMSTANGENTLINEBASE_H

#include "dmszline.h"

class QCanvas;
class QDataStream;

class DMSTangentLineBase : public DMSZLine
{
public:
    DMSTangentLineBase(QCanvas *);
    virtual ~DMSTangentLineBase();
    virtual void setStartPoint(double, double);
    virtual void setEndPoint(double, double);
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual bool AdjustExist();
};

#endif
