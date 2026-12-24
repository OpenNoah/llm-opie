#ifndef DMSPOINT_H
#define DMSPOINT_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include "dmstypes.h"
#include "dmshostcanvas.h"
#include <qcanvas.h>
#include <qcolor.h>
#include <qlist.h>
#include <qpoint.h>
#include <qvaluelist.h>
#include <vector>

class QCanvasItem;
class QDataStream;
class QPainter;
class QTimerEvent;

class DMSPoint : public DMSBaseAttribute, public QCanvasEllipse
{
    Q_OBJECT
public:
    DMSPoint(QCanvas *);
    virtual ~DMSPoint();
    virtual int rtti() const;
    virtual void setXY(double, double, bool);
    virtual void draw(QPainter &);
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual int getRTTI() { return rtti(); }
    virtual void ComputePoint();
    virtual void AnimateFocus(int, int);
    virtual void setDetXY(double, double);
    virtual void timerEvent(QTimerEvent *);
    virtual void SetFocus(bool);
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void compute();
    virtual void setModified(bool);
    virtual void setDmsLineWidth(int);

public slots:
    virtual void drawMoveCartoon();

public:
    DMSPoint *getCopy();
    void AddToList(DMSBaseAttribute *);
    PointeAttribute *getCurrrntPoint(unsigned char);
    PointeAttribute *CreatePoint(unsigned char);
    void draw(QPainter &, int, int, PointeAttribute *, QColor);
    void setRightXY(double, double);
    void RectifyXY();
    void RemovefromList(DMSBaseAttribute *);
    void ModifyItems();
    static void FreePointVector();
    void updateItem();
    // inline in the vendor's header, name ours: a point computed from others
    QList<DMSBaseAttribute> *dependents() { return &m_452; }
    QList<DMSBaseAttribute> dependentsCopy() { return m_452; }
    void setComputed()
    {
        m_416 = true;
        m_412 = 0;
    }

    static std::vector<PointeAttribute *> *m_pPointList;    // the shapes of the point sizes

public:
    int                     m_364;    // not seen in use
    double                  m_368;
    double                  m_376;
    double                  m_384;
    double                  m_392;
    int                     m_400;
    QColor                  m_404;
    int                     m_412;
    bool                    m_416;
    int                     m_420;    // not seen in use
    double                  m_424;
    double                  m_432;
    QValueList<QPoint>      m_440;
    int                     m_444;
    int                     m_448;
    QList<DMSBaseAttribute> m_452;
    bool                    m_484;
};

#endif
