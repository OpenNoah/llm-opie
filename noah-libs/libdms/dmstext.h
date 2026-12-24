#ifndef DMSTEXT_H
#define DMSTEXT_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include "dmshostcanvas.h"
#include <qcanvas.h>

class DMSPoint;
class QCanvasItem;
class QCanvasText;
class QDataStream;
class QPainter;

class DMSText : public QCanvasText, public DMSBaseAttribute
{
public:
    DMSText(QCanvas *);
    virtual ~DMSText();
    virtual int getRTTI() { return rtti(); }
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void ComputePoint();
    virtual void draw(QPainter &);
    virtual int rtti() const;
    void setXY(double, double);
    void setDMSPoint(DMSPoint *);
    void disableDMSPoint();
    void updateItem();

public:
    bool                    m_376;    // only written
    int                     m_380;
    DMSPoint *              m_384;
    bool                    m_388;
    bool                    m_389;
};

#endif
