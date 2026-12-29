// A picture on the drawing, alone or bound to a point.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <qpainter.h>

#include "dmsglobals.h"
#include "dmsimage.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"

DMSImage::DMSImage(QCanvas *canvas)
    : QCanvasRectangle(canvas), DMSBaseAttribute(canvas)
{
    m_376 = 1;
    m_384 = false;
    m_380 = 0;
    setZ(-4);
}

DMSImage::~DMSImage()
{
}

void DMSImage::ComputePoint()
{
    if (m_384)
        setXY(m_380->m_368, m_380->m_376);
}

void DMSImage::loadImage(QPixmap pixmap)
{
    m_360 = pixmap;
    setSize(m_360.width(), m_360.height());
}

void DMSImage::setXY(double x, double y)
{
    setX(x);
    setY(y);
}

void DMSImage::draw(QPainter &p)
{
    p.drawPixmap((int)x(), (int)y(), m_360);
}

void DMSImage::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        s >> m_360;
        setSize(m_360.width(), m_360.height());
        s >> m_376;
        int on;
        s >> on;
        m_384 = (on == 1);
        if (m_384) {
            int id;
            s >> id;
            DMSBaseAttribute *item = m_pDMSObjectList->find(id);
            if (!item) {
                bLoadSuccess = false;
                qWarning("load DMSText Point!!!");      // the vendor's text
                return;
            }
            setDMSPoint((DMSPoint *)item);
        }
    }
    DMSBaseAttribute::load(s);
    if (dmsShown())
        show();
}

void DMSImage::save(QDataStream &s)
{
    s << 1;             // version
    s << m_360;
    s << m_376;
    s << (int)m_384;
    if (m_384)
        s << m_380->m_76;
    DMSBaseAttribute::save(s);
}

void DMSImage::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    s << m_376;
    DMSBaseAttribute::saveBaseAttr(s);
}

void DMSImage::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0)
        s >> m_376;
    DMSBaseAttribute::loadBaseAttr(s);
}

void DMSImage::setDMSPoint(DMSPoint *point)
{
    if (m_380)
        m_380->RemoveFromRel(this);
    point->AddToList(this);
    m_380 = point;
    m_384 = true;
    if (m_pDMSObjectList)
        m_pDMSObjectList->addToList(this);
    setModified(true);
}

void DMSImage::disableDMSPoint()
{
    if (m_380)
        m_380->RemoveFromRel(this);
    m_380 = 0;
    m_384 = false;
    setModified(true);
}
