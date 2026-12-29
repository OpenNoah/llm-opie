// The sum or the difference of two vectors, with the second vector moved to the end of the first.

#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmscolors.h"

#include <qpainter.h>

#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmstracepixmap.h"
#include "dmsvectoraddminus.h"

#include "dmshostinit.h"

// Vendor: not used.
static QColor s_colorSelected(Qt::blue);
static QColor s_colorNormal(Qt::red);

void DMSVectorAddMinus::ComputePoint()
{
    if (!AdjustExist())
        return;
    tag_CDMSPOINT p1, p2, p3, p4;
    p1.x = ScreenXtoX(m_500->m_368->m_368);
    p1.y = ScreenYtoY(m_500->m_368->m_376);
    p2.x = ScreenXtoX(m_500->m_372->m_368);
    p2.y = ScreenYtoY(m_500->m_372->m_376);
    p3.x = ScreenXtoX(m_504->m_368->m_368);
    p3.y = ScreenYtoY(m_504->m_368->m_376);
    p4.x = ScreenXtoX(m_504->m_372->m_368);
    p4.y = ScreenYtoY(m_504->m_372->m_376);
    if (!m_508) {
        m_508 = new DMSVector(canvas());
        m_508->setVisible(true);
        m_508->setDmsPen(QPen(Qt::blue, 1, Qt::DashDotLine));
    }
    m_508->setStartPoint(m_500->m_368);
    if (!m_524) {
        m_524 = new DMSPoint(canvas());
        m_524->setComputed();
        m_524->setDmsNameStr(allotName(NamePoint));
    }
    int dx = dmsInt(m_504->m_368->m_368 - m_500->m_368->m_368);
    int dy = dmsInt(m_504->m_368->m_376 - m_500->m_368->m_376);
    m_524->setXY(m_504->m_372->m_368 - dx, m_504->m_372->m_376 - dy, true);
    m_508->setEndPoint(m_524);
    if (m_500->m_368 == m_504->m_368)
        m_508->setDmsHide(false);
    switch (m_512) {
    case 0x21f:
        Tag_CDMSLine sum;
        sum = VectorSum(p1, p2, p3, p4);
        setStartPoint(m_500->m_368);
        if (!m_520) {
            m_520 = new DMSPoint(canvas());
            m_520->setDmsHide(true);
            m_520->setDmsNameStr(allotName(NamePoint));
        }
        m_520->setXY(XtoScreenX(sum.x2), YtoScreenY(sum.y2), true);
        setEndPoint(m_520);
        break;
    case 0x220:
        setStartPoint(m_524);
        setEndPoint(m_500->m_372);
        break;
    }
    DMSVector::ComputePoint();
}

void DMSVectorAddMinus::draw(QPainter &p)
{
    p.setPen(dmsPen());
    p.drawLine(m_480, m_484, dmsPix(m_432), dmsPix(m_440));
    p.drawLine(m_488, m_492, dmsPix(m_432), dmsPix(m_440));
    DMSLine::draw(p);
    if (dmsTrace() && m_pTracePixmap) {
        QPainter painter;
        painter.begin(m_pTracePixmap->getTracePainter());
        QPen pen(dmsPen());
        pen.setColor(pen.color().light(150));
        pen.setWidth(1);
        painter.setPen(pen);
        painter.drawLine(m_480, m_484, dmsPix(m_432), dmsPix(m_440));
        painter.drawLine(m_488, m_492, dmsPix(m_432), dmsPix(m_440));
        painter.end();
    }
}

bool DMSVectorAddMinus::AdjustExist()
{
    if (m_500->dmsExist() && m_504->dmsExist()) {
        setExist(true);
        if (m_524)
            m_524->setVisible(true);
        return true;
    }
    setExist(false);
    if (m_524)
        m_524->setVisible(false);
    return false;
}

void DMSVectorAddMinus::save(QDataStream &s)
{
    s << 1;             // version
    s << m_512;
    s << m_500->m_76;
    s << m_504->m_76;
    DMSVector::save(s);
}

DMSVectorAddMinus::DMSVectorAddMinus(QCanvas *canvas)
    : DMSVector(canvas)
{
    m_500 = 0;
    m_504 = 0;
    m_508 = 0;
    m_520 = 0;
    m_524 = 0;
    setDmsPen(QPen(s_colorVectorAddMinus, 1));
    setDms80(0);
}

DMSVectorAddMinus::~DMSVectorAddMinus()
{
    if (m_508) {
        delete m_508;
        m_508 = 0;
    }
    if (m_512 == 0x21f && m_520) {
        delete m_520;
        m_520 = 0;
    }
    if (m_524) {
        delete m_524;
        m_524 = 0;
    }
}

void DMSVectorAddMinus::load(QDataStream &s)
{
    int version;
    s >> version;
    s >> m_512;
    int id;
    s >> id;
    DMSBaseAttribute *item = m_pDMSObjectList->find(id);
    if (!item) {
        bLoadSuccess = false;
        qWarning("load DMSVectorOP First vector!!!");           // the vendor's texts
        return;
    }
    setFirstVector((DMSVector *)item);
    s >> id;
    item = m_pDMSObjectList->find(id);
    if (!item) {
        bLoadSuccess = false;
        qWarning("load DMSVectorOP second vector !!!");
        return;
    }
    setSecondVector((DMSVector *)item);
    ComputePoint();
    DMSVector::load(s);
}

void DMSVectorAddMinus::setFirstVector(DMSVector *vector)
{
    m_500 = vector;
    m_500->AddToRel(this);
}

void DMSVectorAddMinus::setSecondVector(DMSVector *vector)
{
    m_504 = vector;
    m_504->AddToRel(this);
    setModified(true);
}

void DMSVectorAddMinus::SetFocus(bool)
{
    updateItem();
}

void DMSVectorAddMinus::updateItem()
{
    if (visible())
        show();
    else
        hide();
}

void DMSVectorAddMinus::settype(int type)
{
    m_512 = type;
}

int DMSVectorAddMinus::rtti() const
{
    return 0x524;
}

void DMSVectorAddMinus::setDmsRelHide(bool on)
{
    if (m_508)
        m_508->setDmsHide(on);
    if (m_524)
        m_524->setDmsHide(on);
    if (m_520)
        m_520->setDmsHide(on);
}
