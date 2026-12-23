#ifndef DMSVECTOR_H
#define DMSVECTOR_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsline.h"
#include <qstring.h>

class QCanvas;
class QDataStream;
class QPainter;

class DMSVector : public DMSLine
{
public:
    DMSVector(QCanvas *);
    virtual ~DMSVector();
    virtual QString FormExpession0();
    virtual DMSLine *getCopy();
    virtual void draw(QPainter &);
    virtual void save(QDataStream &);
    virtual void ComputePoint();
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual int rtti() const;

public:
    int                     m_480;    // the two points of the arrow head: x, y
    int                     m_484;
    int                     m_488;
    int                     m_492;
    int                     m_496;
};

#endif
