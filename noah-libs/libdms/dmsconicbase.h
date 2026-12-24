#ifndef DMSCONICBASE_H
#define DMSCONICBASE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsbaseattribute.h"
#include "dmstypes.h"
#include "dmshostcanvas.h"
#include <qcanvas.h>
#include <qcolor.h>
#include <qpoint.h>
#include <qstring.h>

class QCanvasItem;
class QDataStream;
class QPainter;
class QPointArray;

class DMSConicBase : public DMSBaseAttribute, public QCanvasPolygon
{
    Q_OBJECT
public:
    DMSConicBase(QCanvas *);
    virtual ~DMSConicBase();
    virtual int rtti() const { return 1536; }
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual QCanvasItem *getThisPointer() { return this; }
    virtual int getRTTI() { return rtti(); }
    QString getLineExpession(Tag_CDMSLine);
    QPointArray myBezier(QPointArray &);
    void aliasedDrawshape(QPainter &, QPointArray &);
    void AlphaBlendPixel(QPainter &, int, int, int, int, int, double);
    QColor getPixel(const QPoint &);
    void myBezier(tag_CDMSPOINT *, tag_CDMSPOINT *, int);
    int fround(double);

    // inline in the vendor's header, name ours
    tag_CDMSCONIC conic() { return *m_356; }

public:
    tag_CDMSCONIC *         m_356;    // the coefficients
};

#endif
