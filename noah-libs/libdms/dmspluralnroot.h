#ifndef DMSPLURALNROOT_H
#define DMSPLURALNROOT_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include "dmshostcanvas.h"
#include <qcanvas.h>
#include <qcolor.h>
#include <qlist.h>

class DMSPoint;
class DMSVector;
class QCanvasItem;
class QCanvasPolygon;
class QDataStream;

class DMSPluralNRoot : public QCanvasPolygon, public DMSBaseAttribute
{
public:
    DMSPluralNRoot(QCanvas *);
    virtual ~DMSPluralNRoot();
    virtual void drawPluralNRoot();
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual int getRTTI() { return rtti(); }
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void setDmsColor(QColor);
    virtual void setDmsRelHide(bool);
    virtual void ComputePoint();
    virtual int rtti() const { return 1317; }
    void produceNRoot(DMSPoint *, int);

public:
    QList<DMSPoint>         m_360;
    QList<DMSVector>        m_392;
    int                     m_424;
    DMSPoint *              m_428;
    DMSPoint *              m_432;
    int                     m_436;    // not seen in use
};

#endif
