#ifndef DMSFUNCTION_H
#define DMSFUNCTION_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include "dmstypes.h"
#include "dmshostcanvas.h"
#include <qpointarray.h>
#include <qcanvas.h>
#include <qcolor.h>
#include <qpoint.h>
#include <qstring.h>

class DMSPoint;
class DMSText;
class DMSZLine;
class QCanvasItem;
class QCanvasPolygon;
class QCanvasText;
class QDataStream;
class QPainter;
class QTimerEvent;

class DMSFunction : public QCanvasPolygon, public DMSBaseAttribute
{
public:
    DMSFunction(QCanvas *);
    virtual ~DMSFunction();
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
    void functionMove(tag_CDMSPOINT);
    void drawfunction();
    void dispFunTable();
    QString replace(QString, double);
    void functionSymmetry(int);
    void setChangeExpress(QString);
    void setExpress(QString);
    Tag_CDMSLine getFunctionLine();
    void displayAxisAndVertex();
    tag_CDMSCONIC getFunctionConic();
    QString GetNoParaExpress();
    QString GetNoParaDeriveExpress();
    QString getEquStr(QString, int);
    unsigned int getMinDistancePoint(QPoint);
    bool isOnFuction(QPoint);
    void setFunctionShowNaneEnable(bool);
    QString GetExpress();
    void updateItem();
    int getFunctionStruct();
    // inline in the vendor's header, name ours
    void setSource(QString text) { m_428 = text; }
    void setTyped(QString text) { m_420 = text; }
    void setPolar(bool polar) { m_456 = polar; }

public:
    QPointArray             m_360;
    int                     m_368;
    int                     m_372;
    int                     m_376;
    int                     m_380;    // not seen in use
    double                  m_384;
    double                  m_392;
    tag_CDMSPOINT *         m_400;    // the points of the graph in screen coordinates, as many as m_360 has
    QColor                  m_404;    // not seen in use
    int                     m_412;    // not seen in use
    QString                 m_416;
    QString                 m_420;
    QString                 m_424;
    QString                 m_428;
    QString                 m_432;
    int                     m_436[3];    // not seen in use
    DMSText *               m_448;    // the equation
    DMSPoint *              m_452;
    int                     m_456;
    bool                    m_460;    // only written
    QString                 m_464;
    int                     m_468;
    bool                    m_472;
    DMSPoint *              m_476;
    DMSPoint *              m_480;
    DMSPoint *              m_484;
    DMSPoint *              m_488;
    DMSZLine *              m_492;
    bool                    m_496;
    int                     m_500;    // not seen in use
    double                  m_504;
    double                  m_512;
    double                  m_520;
    DMSText *               m_528;
};

#endif
