#ifndef DMSINEQUALAREA_H
#define DMSINEQUALAREA_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include "dmstypes.h"
#include "dmshostcanvas.h"
#include <qpointarray.h>
#include <qcanvas.h>
#include <qlist.h>
#include <qpoint.h>
#include <qstring.h>

class DMSPanelPushbutton;
class DMSPoint;
class DMSText;
class DMSZLine;
class QCanvasItem;
class QDataStream;
class QPainter;
class QTimer;

class DMSInequalArea : public DMSBaseAttribute, public QCanvasPolygon
{
    Q_OBJECT
public:
    DMSInequalArea(QCanvas *);
    virtual ~DMSInequalArea();
    virtual int rtti() const { return 3224; }
    virtual void draw(QPainter &);
    virtual void drawShape(QPainter &);
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual int getRTTI() { return rtti(); }
    virtual void load(QDataStream &);
    virtual void ComputePoint();
    virtual void save(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void setDmsRelHide(bool);
    void drawregion();

public slots:
    void displayregions();
    void FlashOnebyOne();
    void moveline();
    void linemove();

public:
    QList<DMSZLine>         m_356;
    QList<DMSCoffList>      m_388;
    QList<QPoint>           m_420;
    QList<DMSPoint>         m_452;
    int                     m_484;    // not seen in use
    QPointArray             m_488;
    DMSPanelPushbutton *    m_496;
    DMSPanelPushbutton *    m_500;
    DMSText *               m_504;
    DMSCoffList *           m_508;
    DMSPoint *              m_512;
    DMSPoint *              m_516;
    DMSZLine *              m_520;
    DMSPoint *              m_524;
    DMSPoint *              m_528;
    int                     m_532[3];    // not seen in use
    int                     m_544;
    int                     m_548;
    QTimer *                m_552;
    int                     m_556;
    QTimer *                m_560;
    int                     m_564;
    int                     m_568;
    bool                    m_572;
    QString                 m_576;
    int                     m_580;
    int                     m_584;
    int                     m_588;    // not seen in use
};

#endif
