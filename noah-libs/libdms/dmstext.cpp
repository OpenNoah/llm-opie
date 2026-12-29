// A text on the drawing, alone or bound to a point.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <qpainter.h>

#include "dmsglobals.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmstext.h"

DMSText::DMSText(QCanvas *canvas)
    : QCanvasText(canvas), DMSBaseAttribute(canvas)
{
    setFont(QFont("宋体", 14, QFont::Bold));
    m_376 = true;
    m_380 = 1;
    m_388 = false;
    m_384 = 0;
    m_389 = false;
}

DMSText::~DMSText()
{
    if (m_389)
        delOneMeasureTextPos();
}

void DMSText::ComputePoint()
{
    if (m_388)
        setXY(m_384->m_368, m_384->m_376);
}

void DMSText::setXY(double x, double y)
{
    setX(x);
    setY(y);
}

void DMSText::load(QDataStream &s)
{
    int version;
    s >> version;
    QIODevice *device = s.device();
    int at = device->at();
    int magic = 0;          // version 3 and later, the older files go on with the text
    s >> magic;
    device->at(at);
    if (magic != 0x55aa55aa) {
        QString text;
        s >> text;
        setText(text);
        int on;
        s >> on;
        m_388 = (on == 1);
        if (m_388) {
            int id;
            s >> id;
            DMSBaseAttribute *item = m_pDMSObjectList->find(id);
            if (!item) {
                bLoadSuccess = false;
                qWarning("load DMSText Point!!!");
                return;
            }
            setDMSPoint((DMSPoint *)item);
        }
    } else {
        s >> magic;
        if (version > 0) {
            QString text;
            s >> text;
            setText(text);
            int on;
            s >> on;
            m_388 = (on == 1);
            if (m_388) {
                int id;
                s >> id;
                DMSBaseAttribute *item = m_pDMSObjectList->find(id);
                if (!item) {
                    bLoadSuccess = false;
                    qWarning("load DMSText Point!!!");
                    return;
                }
                setDMSPoint((DMSPoint *)item);
            }
        }
        if (version >= 3) {
            QFont font;
            s >> font;
            if (font.pointSize() < 14)
                font.setPointSize(14);
            setFont(font);
        }
        if (version >= 2)
            s >> m_380;
        if (version >= 4) {
            int on;
            s >> on;
            m_389 = (on == 1);
        }
    }
    DMSBaseAttribute::load(s);
    if (dmsShown())
        show();
    setDmsHideName(false);
}

void DMSText::save(QDataStream &s)
{
    s << 4;             // version
    s << 0x55aa55aa;
    QString str = text();
    s << str;
    s << (int)m_388;
    if (m_388)
        s << m_384->m_76;
    s << font();
    s << m_380;
    s << (int)m_389;
    DMSBaseAttribute::save(s);
}

void DMSText::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSBaseAttribute::saveBaseAttr(s);
}

void DMSText::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSBaseAttribute::loadBaseAttr(s);
}

void DMSText::setDMSPoint(DMSPoint *point)
{
    if (m_384)
        m_384->RemoveFromRel(this);
    point->AddToList(this);
    m_384 = point;
    m_388 = true;
    setModified(true);
    m_pDMSObjectList->addToList(this);
}

void DMSText::disableDMSPoint()
{
    if (m_384)
        m_384->RemoveFromRel(this);
    m_384 = 0;
    m_388 = false;
    setModified(true);
}

void DMSText::draw(QPainter &p)
{
    setColor(dmsColor());
    QCanvasText::draw(p);
}

void DMSText::updateItem()
{
}

int DMSText::rtti() const
{
    return 0xb01;
}
