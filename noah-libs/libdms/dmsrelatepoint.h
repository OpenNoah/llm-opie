#ifndef DMSRELATEPOINT_H
#define DMSRELATEPOINT_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"

class DMSPoint;
class QCanvas;
class QCanvasItem;
class QDataStream;

class DMSRelatePoint : public DMSBaseAttribute
{
public:
    DMSRelatePoint(QCanvas *);
    virtual ~DMSRelatePoint();
    virtual QCanvasItem *getThisPointer() { return (QCanvasItem *)this; }
    virtual int getRTTI() { return 7889; }
    virtual void compute();
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    void setDMSPoint(DMSPoint *);
    void showRelPoint();

public:
    int                     m_296;
    int                     m_300;
    DMSPoint *              m_304;
    int                     m_308;
};

#endif
