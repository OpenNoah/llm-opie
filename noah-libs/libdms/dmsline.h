#ifndef DMSLINE_H
#define DMSLINE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include "dmshostcanvas.h"
#include <qcanvas.h>
#include <qcolor.h>
#include <qstring.h>

class DMSPoint;
class QCanvasItem;
class QCanvasLine;
class QDataStream;
class QPainter;
class QTimerEvent;

class DMSLine : public QCanvasLine, public DMSBaseAttribute
{
public:
    DMSLine(QCanvas *);
    virtual ~DMSLine();
    virtual void getcoef();
    virtual void setLinePoints(DMSPoint *, DMSPoint *);
    virtual void setStartPoint(DMSPoint *);
    virtual void setStartPoint(double, double);
    virtual void setEndPoint(DMSPoint *);
    virtual void setEndPoint(double, double);
    virtual void SetFocus(bool);
    virtual DMSLine *getCopy();
    virtual int getRTTI() { return rtti(); }
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual bool getModified();
    virtual void compute();
    virtual void AnimateFocus(int, int);
    virtual void timerEvent(QTimerEvent *);
    virtual void setDetXY(double, double);
    virtual void ComputePoint();
    virtual bool AdjustExist();
    virtual QString FormExpession0();
    virtual QString FormExpession1();
    virtual QString FormExpession2();
    virtual void draw(QPainter &);
    virtual int rtti() const;
    QString getSpecExpress();
    void aliasedDrawshape(QPainter &);
    double getLinek();
    double getLength();
    void updateItem();
    void setLinePoints();
    bool IsSetPoint(DMSPoint *);

    static bool AntiSawTooth;    // 1 bytes

public:
    DMSPoint *              m_368;
    DMSPoint *              m_372;
    double                  m_376;
    double                  m_384;
    double                  m_392;
    double                  m_400;
    double                  m_408;
    double                  m_416;
    double                  m_424;
    double                  m_432;
    double                  m_440;
    double                  m_448;
    QColor                  m_456;
    int                     m_464;    // not seen in use
    int                     m_468;
    int                     m_472;
    bool                    m_476;    // only written
    bool                    m_477;
};

#endif
