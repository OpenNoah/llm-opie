#ifndef DMSCIRCLE_H
#define DMSCIRCLE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include "dmshostcanvas.h"
#include <qcanvas.h>
#include <qcolor.h>
#include <qlist.h>
#include <qstring.h>

class DMSPoint;
class QCanvasItem;
class QDataStream;
class QPainter;
class QTimerEvent;

class DMSCircle : public DMSBaseAttribute, public QCanvasEllipse
{
public:
    DMSCircle(QCanvas *);
    virtual ~DMSCircle();
    virtual int rtti() const { return 1041; }
    virtual void getHandlePoint(QList<DMSPoint> &);
    virtual void setCircleName();
    virtual void setXYRadius();
    virtual void setXYArea();
    virtual void setXYCircle();
    virtual void drawShape(QPainter &);
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual int getRTTI() { return rtti(); }
    virtual void compute();
    virtual void AnimateFocus(int, int);
    virtual void timerEvent(QTimerEvent *);
    virtual void load(QDataStream &);
    virtual void ComputePoint();
    virtual void save(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void SetFocus(bool);
    virtual void setDmsRelHide(bool);
    QString FormExpession0();
    QString FormExpession1();
    void setCenter(DMSPoint *);
    void setisshowcenter(bool);
    void setCenter(double, double);
    DMSPoint *getCenter();
    bool getisshowcenter();
    void setRadius(double);
    void updateItem();
    void setCenterXY(double, double);

public:
    bool                    m_364;    // the centre belongs to the circle
    double                  m_368;
    double                  m_376;
    double                  m_384;
    double                  m_392;
    int                     m_400;    // not seen in use
    int                     m_404;    // not seen in use
    DMSPoint *              m_408;
    int                     m_412;    // not seen in use
    double                  m_416;
    double                  m_424;
    QString                 m_432;
    QColor                  m_436;
    bool                    m_444;    // only written
};

#endif
