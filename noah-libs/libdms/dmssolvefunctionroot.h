#ifndef DMSSOLVEFUNCTIONROOT_H
#define DMSSOLVEFUNCTIONROOT_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include "dmstypes.h"
#include "dmshostcanvas.h"
#include <qpointarray.h>
#include <qcanvas.h>
#include <qpoint.h>
#include <qcolor.h>
#include <qstring.h>

class DMSPoint;
class DMSText;
class DMSUnMovePoint;
class QCanvasItem;
class QCanvasPolygon;
class QDataStream;
class QPainter;
class QTimerEvent;

class DMSSolveFunctionRoot : public QCanvasPolygon, public DMSBaseAttribute
{
public:
    DMSSolveFunctionRoot(QCanvas *);
    virtual ~DMSSolveFunctionRoot();
    virtual int getRTTI() { return rtti(); }
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void setDmsRelHide(bool);
    virtual void compute();
    virtual void AnimateFocus(int, int);
    virtual void timerEvent(QTimerEvent *);
    virtual void ComputePoint();
    virtual void draw(QPainter &);
    virtual int rtti() const;
    void setChangeExpress(QString);
    void setExpress(QString);
    void setfunctionPara(int, QString, QString);
    Tag_CDMSLine getFunctionLine();
    void drawfunction();
    bool isOnFuction(QPoint);
    unsigned int getMinDistancePoint(QPoint);
    void updateItem();
    void setSource(QString text) { m_428 = text; }

public:
    QPointArray             m_360;
    int                     m_368;
    int                     m_372;
    double                  m_376;
    double                  m_384;
    QString                 m_392;    // from
    QString                 m_396;    // to
    int                     m_400;    // steps of the method of Newton
    tag_CDMSPOINT *         m_404;    // the points of the graph in screen coordinates, as many as m_360 has
    QColor                  m_408;    // not seen in use
    int                     m_416;    // not seen in use
    QString                 m_420;
    QString                 m_424;
    QString                 m_428;
    QString                 m_432;
    int                     m_436[3];    // not seen in use
    DMSText *               m_448;
    DMSPoint *              m_452;
    int                     m_456;    // not seen in use
    QString                 m_460;
    int                     m_464;
    int                     m_468;
    DMSUnMovePoint *        m_472;
    int                     m_476;    // not seen in use
    double                  m_480;    // the tolerance
    tag_CDMSPOINT *         m_488;    // the steps
    bool                    m_492;
    int                     m_496;    // number of steps
    int                     m_500;    // room for steps
};

#endif
