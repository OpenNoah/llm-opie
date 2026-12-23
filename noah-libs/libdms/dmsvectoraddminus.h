#ifndef DMSVECTORADDMINUS_H
#define DMSVECTORADDMINUS_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsvector.h"

class DMSPoint;
class QCanvas;
class QDataStream;
class QPainter;

class DMSVectorAddMinus : public DMSVector
{
public:
    DMSVectorAddMinus(QCanvas *);
    virtual ~DMSVectorAddMinus();
    virtual void setDmsRelHide(bool);
    virtual void ComputePoint();
    virtual void draw(QPainter &);
    virtual bool AdjustExist();
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void SetFocus(bool);
    virtual int rtti() const;
    void setFirstVector(DMSVector *);
    void setSecondVector(DMSVector *);
    void updateItem();
    void settype(int);

public:
    DMSVector *             m_500;
    DMSVector *             m_504;
    DMSVector *             m_508;
    int                     m_512;
    int                     m_516;    // not seen in use
    DMSPoint *              m_520;
    DMSPoint *              m_524;
};

#endif
