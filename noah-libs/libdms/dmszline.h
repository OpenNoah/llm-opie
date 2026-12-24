#ifndef DMSZLINE_H
#define DMSZLINE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsline.h"
#include "dmshostcanvas.h"
#include <qpointarray.h>
#include <qpoint.h>

class QCanvas;
class QCanvasPolygon;
class QDataStream;

class DMSZLine : public DMSLine
{
public:
    DMSZLine(QCanvas *);
    virtual ~DMSZLine();
    virtual void setDmsHide(bool);
    virtual void compute();
    virtual void ComputePoint();
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual bool AdjustExist();
    virtual int rtti() const;
    int getLineFillType();
    void setLineFillType(char);

public:
    char                    m_478;
    QPointArray             m_480;
    QCanvasPolygon *        m_488;
};

#endif
