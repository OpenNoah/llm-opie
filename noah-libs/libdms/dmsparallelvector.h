#ifndef DMSPARALLELVECTOR_H
#define DMSPARALLELVECTOR_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsvector.h"

class DMSPoint;
class QCanvas;
class QDataStream;
class QPainter;

class DMSParallelVector : public DMSVector
{
public:
    DMSParallelVector(QCanvas *);
    virtual ~DMSParallelVector();
    virtual void ComputePoint();
    virtual void load(QDataStream &);
    virtual void draw(QPainter &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void save(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual int rtti() const;
    void setRelPoint(DMSPoint *);
    void setRelVector(DMSVector *);

public:
    bool                    m_500;    // only written
    bool                    m_501;    // only written
    DMSVector *             m_504;
    DMSPoint *              m_508;
};

#endif
