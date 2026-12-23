#ifndef DMSFUNCTIONREAL_H
#define DMSFUNCTIONREAL_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsfunction.h"
#include <qlist.h>

class DMSGiacFunction;
class DMSPoint;
class QCanvas;
class QDataStream;

class DMSFunctionReal : public DMSFunction
{
public:
    DMSFunctionReal(QCanvas *);
    virtual ~DMSFunctionReal();
    virtual void ComputePoint();
    virtual void load(QDataStream &);
    virtual void save(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual int rtti() const;
    void ConstructExpress();
    void AddPoints(QList<DMSPoint>);

public:
    QList<DMSPoint>         m_532;
    int                     m_564;
    DMSGiacFunction *       m_568;
    int                     m_572;
};

#endif
