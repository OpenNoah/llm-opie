#ifndef DMSUNMOVEPOINT_H
#define DMSUNMOVEPOINT_H

#include "dmspoint.h"

class QCanvas;
class QDataStream;

class DMSUnMovePoint : public DMSPoint
{
public:
    DMSUnMovePoint(QCanvas *);
    virtual ~DMSUnMovePoint();
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual int rtti() const;
};

#endif
