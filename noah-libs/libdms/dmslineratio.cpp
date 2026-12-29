// The ratio of two parts of a line, as a variable.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <math.h>
#include <qtextcodec.h>

#include "dmsglobals.h"
#include "dmsline.h"
#include "dmslineratio.h"
#include "dmsobjectlist.h"
#include "dmsonpoint.h"
#include "dmspoint.h"

int DMSLineRatio::iRatioIndex = 0;

bool PointIsOnLine(DMSLine *line, DMSPoint *point);

void DMSLineRatio::ComputePoint()
{
    if (!m_444 || !m_448 || !m_452)
        return;
    double dx = m_448->m_392 - m_444->m_392;
    double dy = m_448->m_384 - m_444->m_384;
    if (fabs(dy) < fabs(dx))
        m_456 = (m_452->m_392 - m_444->m_392) / dx;
    else
        m_456 = (m_452->m_384 - m_444->m_384) / dy;
    setText(DMSBaseAttribute::tr("比例") + m_444->dmsName() + m_452->dmsName() + "/" + m_444->dmsName()
            + m_448->dmsName() + "="
            + QTextCodec::codecForName("GBK")->toUnicode(PointSavePos(m_456).latin1()));
    m_384 = m_456;
    m_392 = QString::number(m_456);
    m_396 = QString::number(m_456);
}

void DMSLineRatio::load(QDataStream &s)
{
    int version, id;
    s >> version;
    if (version > 0) {
        s >> id;
        DMSBaseAttribute *item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSLineRatio line!!!");
            return;
        }
        setLine((DMSLine *)item);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSLineRatio rottpoint!!!");
            return;
        }
        setRootPoint((DMSPoint *)item);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSLineRatio p1!!!");
            return;
        }
        setPointP1((DMSPoint *)item);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSLineRatio p2!!!");
            return;
        }
        setPointP2((DMSPoint *)item);
    }
    DMSVariables::load(s);
    drawLineRatio();
    if (dmsShown())
        QCanvasText::show();
    setDmsHideName(false);
}

void DMSLineRatio::drawLineRatio()
{
    ComputePoint();
    m_408 = true;
    m_376 = m_444->dmsName() + m_452->dmsName() + "/" + m_444->dmsName() + m_448->dmsName();
    setDmsNameStr(m_376);
}

// Whether the objects 0 to 3 of a list (a line and three points) fit for a ratio: all points on the line.
int testRatioLine(QList<DMSBaseAttribute> &list)
{
    DMSLine *line = (DMSLine *)list.at(0);
    DMSPoint *point1 = (DMSPoint *)list.at(1);
    DMSPoint *point2 = (DMSPoint *)list.at(2);
    DMSPoint *point3 = (DMSPoint *)list.at(3);
    // vendor: the first point is tested twice
    if (PointIsOnLine(line, point1) && PointIsOnLine(line, point1) && PointIsOnLine(line, point2))
        return PointIsOnLine(line, point3);
    return 0;
}

void DMSLineRatio::save(QDataStream &s)
{
    s << 1;             // version
    s << m_440->m_76;
    s << m_444->m_76;
    s << m_448->m_76;
    s << m_452->m_76;
    DMSVariables::save(s);
}

DMSLineRatio::DMSLineRatio(QCanvas *canvas)
    : DMSVariables(canvas)
{
    m_440 = 0;
    m_444 = 0;
    m_448 = 0;
    m_452 = 0;
    m_456 = 0;
}

DMSLineRatio::~DMSLineRatio()
{
}

void DMSLineRatio::setLine(DMSLine *line)
{
    m_440 = line;
    line->AddToRel(this);
}

void DMSLineRatio::setRootPoint(DMSPoint *point)
{
    m_444 = point;
    point->AddToList(this);
}

void DMSLineRatio::setPointP1(DMSPoint *point)
{
    m_448 = point;
    point->AddToList(this);
}

void DMSLineRatio::setPointP2(DMSPoint *point)
{
    m_452 = point;
    point->AddToList(this);
}

void DMSLineRatio::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSVariables::saveBaseAttr(s);
}

void DMSLineRatio::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSVariables::loadBaseAttr(s);
}

int DMSLineRatio::rtti() const
{
    return 0xa05;
}

// Whether a point belongs to a line: one of its ends, or a point that slides on it.
bool PointIsOnLine(DMSLine *line, DMSPoint *point)
{
    if (point->getRTTI() == 0x301) {
        if (point == line->m_368)
            return true;
        return point == line->m_372;
    } else if (point->getRTTI() == 0x302) {
        return false;
    } else if (point->getRTTI() == 0x303) {
        return false;
    } else if (point->getRTTI() == 0x304) {
        return false;
    } else if (point->getRTTI() == 0x305) {
        return ((DMSONPoint *)point)->m_500 == line;
    } else if (point->getRTTI() == 0x306) {
        return false;
    }
    return false;
}
