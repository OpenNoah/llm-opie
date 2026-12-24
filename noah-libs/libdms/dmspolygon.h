#ifndef DMSPOLYGON_H
#define DMSPOLYGON_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include "dmshostcanvas.h"
#include <qarray.h>
#include <qcanvas.h>
#include <qcolor.h>
#include <qlist.h>
#include <qpoint.h>

class DMSLine;
class DMSPoint;
class QCanvasItem;
class QCanvasLine;
class QCanvasPolygon;
class QDataStream;
class QPainter;


class DMSPolygon : public QCanvasPolygon, public DMSBaseAttribute
{
public:
    DMSPolygon(QCanvas *);
    virtual ~DMSPolygon();
    virtual void SetFocus(bool);
    virtual void setPolyName();
    virtual void drawpolygon();
    virtual int getRTTI() { return rtti(); }
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void setDmsRelHide(bool);
    virtual void setDmsHide(bool);
    virtual void compute();
    virtual void setDmsColor(QColor);
    virtual void ComputePoint();
    virtual void draw(QPainter &);
    virtual int rtti() const;
    virtual void drawShape(QPainter &);
    void DMSPointConvertToQPA(QList<DMSPoint>);
    void restore();
    void drawendedge();
    void setPolygonColor(QColor);
    void setPolygonLineWidth(int);
    static void RoundPointList(QPointArray &);
    void setPolygonLineStyle(Qt::PenStyle);
    void adjustEdgeLineID();
    void addPoint(DMSPoint *);
    void updateItem();

public:
    QList<DMSLine>          m_360;
    QList<DMSPoint>         m_392;
    int                     m_424;
    QPointArray             m_428;
    QCanvasLine *           m_436;
    int                     m_440;
};

#endif
