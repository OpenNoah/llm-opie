#ifndef DMSLINELABELBASE_H
#define DMSLINELABELBASE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include <qcanvas.h>

class DMSLine;
class QCanvasItem;
class QCanvasPolygonalItem;
class QDataStream;
class QPainter;

class DMSLineLabelBase : public QCanvasPolygonalItem, public DMSBaseAttribute
{
public:
    DMSLineLabelBase(QCanvas *);
    virtual ~DMSLineLabelBase();
    virtual int getRTTI();
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void compute();
    virtual void setDmsRelHide(bool);
    virtual QPointArray areaPoints() const;
    virtual void drawShape(QPainter &);
    void setRelLine(DMSLine *);

public:
    int                     m_352;
    DMSLine *               m_356;
    double                  m_360;
    double                  m_368;
    double                  m_376;
    int                     m_384;
    int                     m_388;    // not seen in use
};

#endif
