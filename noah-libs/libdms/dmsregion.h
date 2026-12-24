#ifndef DMSREGION_H
#define DMSREGION_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include "dmspoint.h"
#include "dmshostcanvas.h"
#include <qpointarray.h>
#include <qcanvas.h>
#include <qlist.h>
#include <qpoint.h>
#include <qstring.h>

class QCanvasItem;
class QCanvasPolygon;
class QDataStream;
class QPainter;
class QTimerEvent;

class DMSRegion : public QCanvasPolygon, public DMSBaseAttribute
{
public:
    DMSRegion(QCanvas *);
    virtual ~DMSRegion();
    virtual void SetFocus(bool);
    virtual int getRTTI() { return rtti(); }
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void setDmsRelHide(bool);
    virtual void AnimateFocus(int, int);
    virtual void timerEvent(QTimerEvent *);
    virtual void ComputePoint();
    virtual void draw(QPainter &);
    virtual void drawShape(QPainter &);
    virtual int rtti() const;
    DMSRegion *getCopy();
    void Peel();
    void setRegionName();
    void setRegionCircle();
    void DMSPointConvertToQPA(QList<DMSPoint>);
    void GDKclear();
    void setRegionArea();
    void drawregion();
    void updateItem();
    // inline in the vendor's header, names ours
    QList<DMSPoint> points() { return m_360; }
    void addPoint(DMSPoint *point)
    {
        m_360.append(point);
        point->AddToList(this);
    }

public:
    QList<DMSPoint>         m_360;
    int                     m_392;
    QPointArray             m_396;
    float                   m_404;
    float                   m_408;
    QString                 m_412;
    int                     m_416;
    int                     m_420;    // not seen in use
};

#endif
