#ifndef DMSTRACEPIXMAP_H
#define DMSTRACEPIXMAP_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmshostcanvas.h"
#include <qcanvas.h>
#include <qpoint.h>

class DMSHandle;
class QPainter;

class DMSTracePixmap : public QCanvasPolygon
{
public:
    DMSTracePixmap(QCanvas *);
    virtual ~DMSTracePixmap();
    virtual int rtti() const { return 256; }
    virtual void drawShape(QPainter &);
    void initPixmap();
    void initColorTable();
    QColor getCurrentColor();
    QPixmap *getPixmap();
    QPixmap *getTracePainter();
    int hit(const QPoint &) const;

public:
    DMSHandle *             m_60;
    QColor *                m_64;
    int                     m_68;
    int                     m_72;
    bool                    m_76;    // only written
};

#endif
