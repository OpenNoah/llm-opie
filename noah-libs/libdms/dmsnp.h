#ifndef DMSNP_H
#define DMSNP_H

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
class QCanvasLine;
class QCanvasPolygon;
class QDataStream;
class QPainter;

class DMSNP : public QCanvasPolygon, public DMSBaseAttribute
{
public:
    DMSNP(QCanvas *);
    virtual ~DMSNP();
    virtual void ComputePoint();
    virtual void setDmsHide(bool);
    virtual void compute();
    virtual int getRTTI() { return rtti(); }
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void setDmsRelHide(bool);
    virtual int rtti() const;
    virtual void draw(QPainter &);
    void ThrowError(QString);
    void setNpName();
    void ConvertToQPA(QList<DMSPoint>);
    void ShowMe();
    void DrawEdges();
    void setPolygonColor(QColor);
    void setPolygonLineWidth(int);
    void setPolygonLineStyle(Qt::PenStyle);
    void BindPoint(DMSPoint *);
    void setCenterPoint(DMSPoint *);
    void setNum(QString);
    int BindNum();

public:
    QPointArray             m_360;
    QList<DMSPoint>         m_368;
    QList<QPoint>           m_400;
    QList<DMSLine>          m_432;
    QList<QCanvasLine>      m_464;
    QColor                  m_496;
    int                     m_504;
    int                     m_508;
    QString                 m_512;
    QString                 m_516;
    QString                 m_520;
    bool                    m_524;    // only written
    DMSPoint *              m_528;
    int                     m_532;    // not seen in use
};

#endif
