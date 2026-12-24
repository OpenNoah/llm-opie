#ifndef DMS4P_H
#define DMS4P_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include "dmshostcanvas.h"
#include <qpointarray.h>
#include <qcanvas.h>
#include <qcolor.h>
#include <qlist.h>
#include <qpoint.h>
#include <qstring.h>

class DMSLine;
class DMSPoint;
class QCanvasItem;
class QCanvasPolygon;
class QDataStream;
class QPainter;

class DMS4P : public QCanvasPolygon, public DMSBaseAttribute
{
public:
    DMS4P(QCanvas *);
    virtual ~DMS4P();
    virtual void compute();
    virtual void ComputePoint();
    virtual void setDmsHide(bool);
    virtual int getRTTI() { return rtti(); }
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void setDmsRelHide(bool);
    virtual void setXYArea();
    virtual void setXYCircle();
    virtual int rtti() const { return 1840; }
    virtual void draw(QPainter &);
    void DMSPointConvertToQPA(QList<DMSPoint>);
    void ShowMe();
    void setPolyName();
    void ThrowError(QString);
    void DrawEdges();
    void BindPoint(DMSPoint *, int);
    void setPolygonColor(QColor);
    void setPolygonLineWidth(int);
    void setPolygonLineStyle(Qt::PenStyle);
    int BindNum();
    int GetOutsidePoints();

public:
    QPointArray             m_360;
    QList<DMSPoint>         m_368;
    QList<DMSLine>          m_400;
    QColor                  m_432;
    int                     m_440;
    int                     m_444;    // not seen in use
    double                  m_448;
    double                  m_456;
    int                     m_464;
    int                     m_468;    // not seen in use
};

#endif
