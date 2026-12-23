#ifndef DMSPERBISECTOR_H
#define DMSPERBISECTOR_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsline.h"

class QCanvas;
class QDataStream;

class DMSPerBisector : public DMSLine
{
public:
    DMSPerBisector(QCanvas *);
    virtual ~DMSPerBisector();
    virtual void load(QDataStream &);
    virtual void ComputePoint();
    virtual void save(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual int rtti() const;

public:
    int                     m_480;
    int                     m_484;
    int                     m_488;
    int                     m_492;
};

#endif
