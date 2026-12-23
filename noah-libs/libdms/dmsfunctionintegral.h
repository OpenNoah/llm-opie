#ifndef DMSFUNCTIONINTEGRAL_H
#define DMSFUNCTIONINTEGRAL_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include <qpointarray.h>
#include <qcanvas.h>
#include <qpoint.h>
#include <qstring.h>

class DMSPoint;
class QCanvasItem;
class QCanvasPolygon;
class QCanvasText;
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
    void getFunctionLine();
    void setfunctionPara(int, QString, QString, QString);
    void drawfunction();
    bool isOnFuction(QPoint);
    unsigned int getMinDistancePoint(QPoint);
    void updateItem();

public:
    QPointArray             m_360;
    int                     m_368;
    int                     m_372;
    double                  m_376;
    double                  m_384;
    QString                 m_392;
    QString                 m_396;
    float                   m_400;
    int                     m_404;
    int                     m_408;
    int                     m_412;
    int                     m_416;
    int                     m_420;    // not seen in use
    QString                 m_424;
    QString                 m_428;
    QString                 m_432;
    QString                 m_436;
    int                     m_440;    // not seen in use
    int                     m_444;    // not seen in use
    QCanvasText *           m_448;
    DMSPoint *              m_452;
    int                     m_456;    // not seen in use
    QString                 m_460;
    QString                 m_464;
    int                     m_468;
    int                     m_472;
    int                     m_476;    // not seen in use
    double                  m_480;
    double                  m_488;
    double                  m_496;
};

#endif
