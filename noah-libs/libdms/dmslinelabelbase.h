#ifndef DMSLINELABELBASE_H
#define DMSLINELABELBASE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include "dmshostcanvas.h"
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
    QCanvasLine **          m_352;    // the strokes of the mark
    DMSLine *               m_356;
    double                  m_360;
    int                     m_368;    // half a stroke
    int                     m_372;
    int                     m_376;    // center of the mark
    int                     m_380;
    int                     m_384;    // number of strokes
    int                     m_388;    // not seen in use
};

#endif
