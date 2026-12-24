#ifndef DMSFUNCTIONINTEGRAL_H
#define DMSFUNCTIONINTEGRAL_H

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
class QCanvasItem;
class QCanvasPolygon;
class DMSText;
class QDataStream;
class QPainter;
class QTimerEvent;

class DMSFunctionIntegral : public QCanvasPolygon, public DMSBaseAttribute
{
public:
    DMSFunctionIntegral(QCanvas *);
    virtual ~DMSFunctionIntegral();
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
    Tag_CDMSLine getFunctionLine();
    void setfunctionPara(int, QString, QString, QString);
    void drawfunction();
    bool isOnFuction(QPoint);
    unsigned int getMinDistancePoint(QPoint);
    void updateItem();
    void setSource(QString text) { m_432 = text; }

public:
    QPointArray             m_360;
    int                     m_368;
    int                     m_372;
    double                  m_376;
    double                  m_384;
    QString                 m_392;    // from
    QString                 m_396;    // to
    int                     m_400;    // number of rectangles
    tag_CDMSPOINT *         m_404;    // the points of the graph in screen coordinates, as many as m_360 has
    double *                m_408;    // the heights of the rectangles, one more than m_400
    QColor                  m_412;    // not seen in use
    int                     m_420;    // not seen in use
    QString                 m_424;
    QString                 m_428;
    QString                 m_432;
    QString                 m_436;
    int                     m_440;    // not seen in use
    int                     m_444;    // not seen in use
    DMSText *               m_448;
    DMSPoint *              m_452;
    int                     m_456;    // not seen in use
    QString                 m_460;
    QString                 m_464;    // number of rectangles
    int                     m_468;
    int                     m_472;
    int                     m_476;    // not seen in use
    double                  m_480;    // the width of a rectangle
    double                  m_488;    // the value of the integral
    double                  m_496;    // the sum of the rectangles
};

#endif
