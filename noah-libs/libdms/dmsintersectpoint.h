#ifndef DMSINTERSECTPOINT_H
#define DMSINTERSECTPOINT_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include "dmstranslate.h"
#include "dmstypes.h"
#include "dmshostcanvas.h"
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
    static tag_CDMSCONIC GetConic(DMSBaseAttribute *);
    void HideThePoint(DMSPoint *, bool);
    static bool Test_PointOnLine(tag_CDMSPOINT, Tag_CDMSLine);
    void AddChild(DMSPoint *);
    int getLineType(DMSBaseAttribute *);

public:
    QList<DMSPoint>         m_364;
    DMSBaseAttribute *      m_396;
    DMSBaseAttribute *      m_400;
    DMSTranslate            m_404;
    tag_CDMSPOINT           m_408;      // the line of compute() and MakePointByLineFunction(), in user coordinates
    tag_CDMSPOINT           m_424;
    tag_CDMSPOINT *         m_440;      // two points of a line or circle, from malloc(); not freed everywhere (vendor)
    tag_CDMSPOINT           m_448[4];   // points of two conics
    Tag_CDMSLine            m_512;
    int                     m_592;      // the kinds of both objects, see compute()
    int                     m_596;      // 5: all points, else the one nearest to the first point
    int                     m_600;      // the kind the functions had: 0 line, 1 conic (bit 1 the first, bit 0 the second)
    int                     m_604;    // not seen in use
};

#endif
