#ifndef DMSINTERSECTPOINT_H
#define DMSINTERSECTPOINT_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include "dmstypes.h"
#include <qcanvas.h>
#include <qlist.h>

class DMSCircle;
class DMSFunction;
class DMSLine;
class DMSPoint;
class QCanvasItem;
class QDataStream;

class DMSIntersectPoint : public DMSBaseAttribute, public QCanvasLine
{
public:
    DMSIntersectPoint(QCanvas *);
    virtual ~DMSIntersectPoint();
    virtual int rtti() const { return 3184; }
    virtual void onStatusChanged();
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual int getRTTI() { return rtti(); }
    virtual void compute();
    virtual void load(QDataStream &);
    virtual void save(QDataStream &);
    virtual bool getModified();
    virtual void setModified(bool);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    void MakePointByCirlceFunction(DMSCircle *, DMSFunction *);
    void MakePointByLineFunction(DMSLine *, DMSFunction *);
    void MakePointByFunctionFunction(DMSFunction *, DMSFunction *);
    void MakePointByConicFunction(DMSBaseAttribute *, DMSFunction *);
    void Watch(DMSBaseAttribute *, DMSBaseAttribute *, int, int);
    tag_CDMSCONIC GetConic(DMSBaseAttribute *);
    void HideThePoint(DMSPoint *, bool);
    void Test_PointOnLine(tag_CDMSPOINT, Tag_CDMSLine);
    void AddChild(DMSPoint *);
    void getLineType(DMSBaseAttribute *);

public:
    QList<DMSPoint>         m_364;
    DMSBaseAttribute *      m_396;
    DMSBaseAttribute *      m_400;
    int                     m_404;    // only its address is used
    double                  m_408;
    double                  m_416;
    double                  m_424;
    double                  m_432;
    int                     m_440;
    int                     m_444[37];    // not seen in use
    int                     m_592;
    int                     m_596;
    int                     m_600;
    int                     m_604;    // not seen in use
};

#endif
