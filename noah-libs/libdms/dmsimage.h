#ifndef DMSIMAGE_H
#define DMSIMAGE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include <qcanvas.h>
#include <qpixmap.h>

class DMSPoint;
class QCanvasItem;
class QCanvasRectangle;
class QDataStream;
class QPainter;

class DMSImage : public QCanvasRectangle, public DMSBaseAttribute
{
public:
    DMSImage(QCanvas *);
    virtual ~DMSImage();
    virtual int getRTTI() { return rtti(); }
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void ComputePoint();
    virtual int rtti() const { return 2818; }
    virtual void draw(QPainter &);
    void loadImage(QPixmap);
    void setXY(double, double);
    void setDMSPoint(DMSPoint *);
    void disableDMSPoint();

public:
    QPixmap                 m_360;
    int                     m_376;
    DMSPoint *              m_380;
    bool                    m_384;
    int                     m_388;    // not seen in use
};

#endif
