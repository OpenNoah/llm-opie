#ifndef DMSLINEARPLANNING_H
#define DMSLINEARPLANNING_H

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

class DMSLinearPlanning : public DMSBaseAttribute, public QCanvasPolygon
{
    Q_OBJECT
public:
    DMSLinearPlanning(QCanvas *);
    virtual ~DMSLinearPlanning();
    virtual int rtti() const;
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
    int                     m_452;    // not seen in use
    QPointArray             m_456;
    DMSPanelPushbutton *    m_464;
    DMSPanelPushbutton *    m_468;
    DMSText *               m_472;
    DMSCoffList *           m_476;
    DMSPoint *              m_480;
    DMSPoint *              m_484;
    DMSZLine *              m_488;
    DMSPoint *              m_492;
    DMSPoint *              m_496;
    int                     m_500[3];    // not seen in use
    int                     m_512;
    int                     m_516;
    QTimer *                m_520;
    int                     m_524;
    QTimer *                m_528;
    int                     m_532;
    int                     m_536;
    bool                    m_540;
    QString                 m_544;
    int                     m_548;
    int                     m_552;
    int                     m_556;    // not seen in use
};

#endif
