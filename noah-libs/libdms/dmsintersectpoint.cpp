// The points in which two objects meet. The object itself is not seen, its points are DMSPoint objects.

#include "dmsnames.h"
#include "dmscolortable.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "dmscircle.h"
#include "dmsconicbase.h"
#include "dmsfunction.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsintersectpoint.h"
#include "dmsline.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"

#include "dmshostinit.h"

// The vendor moves two or four points without asking how many the object has, and uses address 0 for the missing ones.
#ifdef __mips__
#define POINTS(n) (n)
#define ALL_POINTS (m_596 == 5)
#else
#define POINTS(n) ((int)m_364.count() < (n) ? (int)m_364.count() : (n))
#define ALL_POINTS (m_596 == 5 && m_364.count() > 1)
#endif

// 1 segment, 2 ray, 3 vector, 0 anything else
int DMSIntersectPoint::getLineType(DMSBaseAttribute *line)
{
    switch (line->getRTTI() & 0xfff0) {
    case 0x530:
        return 1;
    case 0x540:
        return 1;
    case 0x550:
        return 2;
    case 0x520:
        return 3;
    }
    return 0;
}

void DMSIntersectPoint::onStatusChanged()
{
    compute();
}

void DMSIntersectPoint::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSBaseAttribute::loadBaseAttrNoPic(s);
}

void DMSIntersectPoint::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSBaseAttribute::saveBaseAttrNoPic(s);
}

void DMSIntersectPoint::setModified(bool on)
{
    DMSBaseAttribute::setModified(on);
}

void DMSIntersectPoint::AddChild(DMSPoint *point)
{
    m_364.append(point);
    point->setDmsHideName(true);
    point->setDmsHide(true);
    point->AddToList(this);
}

// Vendor: a ray that is parallel to an axis has no points here.
bool DMSIntersectPoint::Test_PointOnLine(tag_CDMSPOINT p, Tag_CDMSLine line)
{
    if (line.type == 1 || line.type == 3) {
        if (fabs(sqrt(pow(line.y1 - line.y2, 2) + pow(line.x1 - line.x2, 2)) - sqrt(pow(p.y - line.y1, 2) + pow(p.x - line.x1, 2))
                 - sqrt(pow(p.y - line.y2, 2) + pow(p.x - line.x2, 2)))
            < 1e-7)
            return true;
        return false;
    }
    if (line.type == 2) {
        if ((line.x2 - line.x1) * (p.x - line.x1) > -1e-7 && (line.y2 - line.y1) * (p.y - line.y1) > -1e-7)
            return true;
        return false;
    }
    return !(fabs(line.c + (p.x * line.a + p.y * line.b)) > 1e-7);
}

void DMSIntersectPoint::HideThePoint(DMSPoint *point, bool hide)
{
    point->setExist(!hide);
    if (point->dmsShown() && !hide) {
        point->setVisible(!hide);
        return;
    }
    point->setVisible(false);
    if (point->dmsNameItem())
        point->dmsNameItem()->setVisible(false);
}

tag_CDMSCONIC DMSIntersectPoint::GetConic(DMSBaseAttribute *object)
{
    tag_CDMSCONIC c HOST_ZERO;      // vendor: not set for other kinds
    switch (object->getRTTI()) {
    case 0x610:
    case 0x621:
    case 0x622:
    case 0x631:
    case 0x632:
    case 0x641:
    case 0x642:
    case 0x650:
        return *((DMSConicBase *)object)->m_356;
    }
    return c;
}

bool DMSIntersectPoint::getModified()
{
    if (m_400 && m_396) {
        if (!m_396->dmsExist() || !m_400->dmsExist())
            return true;
    }
    return m_44;
}

DMSIntersectPoint::DMSIntersectPoint(QCanvas *canvas)
    : DMSBaseAttribute(canvas), QCanvasLine(canvas)
{
    m_396 = 0;
    m_400 = 0;
    m_596 = 5;
    m_592 = 0;
    m_600 = 5;
}

void DMSIntersectPoint::Watch(DMSBaseAttribute *first, DMSBaseAttribute *second, int kinds, int points)
{
    m_592 = kinds;
    m_596 = points;
    m_396 = first;
    m_400 = second;
    m_396->AddToRel(this);
    if (m_400 != m_396)
        m_400->AddToRel(this);
    for (int i = 0; i < (int)m_364.count(); i++)
        m_364.at(i)->AnimateFocus(2, 200);
    setModified(true);
}

void DMSIntersectPoint::save(QDataStream &s)
{
    s << 2;             // version
    s << m_596;
    s << m_592;
    s << m_600;
    int count = m_364.count();
    s << count;
    for (int i = 0; i < count; i++)
        s << m_364.at(i)->m_76;
    s << m_396->m_76;
    s << m_400->m_76;
    DMSBaseAttribute::saveNoPic(s);
}

void DMSIntersectPoint::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        s >> m_596;
        s >> m_592;
        if (version > 1)
            s >> m_600;
        int count;
        s >> count;
        m_364.clear();
        int id = 0;
        for (int i = 0; i < count; i++) {
            s >> id;
            DMSPoint *point = (DMSPoint *)m_pDMSObjectList->find(id);
            if (!point) {
                bLoadSuccess = false;
                qWarning("--load DMSIntersectPoint error!!!!!");
                return;
            }
            m_364.append(point);
        }
        s >> id;
        m_396 = m_pDMSObjectList->find(id);
        if (!m_396) {
            bLoadSuccess = false;
            qWarning("--load DMSIntersectPoint First error!!!!!");
            return;
        }
        s >> id;
        m_400 = m_pDMSObjectList->find(id);
        if (!m_400) {
            bLoadSuccess = false;
            qWarning("--load DMSIntersectPoint Second error!!!!!");
            return;
        }
    }
#ifndef __mips__
    if (!m_396 || !m_400) {     // version 0: the vendor goes on with null pointers
        bLoadSuccess = false;
        return;
    }
#endif
    DMSBaseAttribute::loadNoPic(s);
    m_396->AddToRel(this);
    if (m_400 != m_396)
        m_400->AddToRel(this);
    setModified(true);
}

void DMSIntersectPoint::MakePointByConicFunction(DMSBaseAttribute *conic, DMSFunction *function)
{
    if (function->getFunctionStruct() == 1) {
        Tag_CDMSLine line = function->getFunctionLine();
        line = LineToPoints(line);
        line.type = 0;
        m_440 = IntersectLineConic(line, GetConic(conic));
        if (!m_440) {
            for (int i = 0; i < (int)m_364.count(); i++)
                HideThePoint(m_364.at(i), true);
            return;
        }
        double dx = XtoScreenX(m_440[0].x) - m_364.at(0)->m_368;
        double dy = YtoScreenY(m_440[0].y) - m_364.at(0)->m_376;
        double dx1 = XtoScreenX(m_440[1].x) - m_364.at(0)->m_368;
        double dy1 = YtoScreenY(m_440[1].y) - m_364.at(0)->m_376;
        int near;
        if (pow(dx, 2) + pow(dy, 2) > pow(dx1, 2) + pow(dy1, 2))
            near = 1;
        else
            near = 0;
        HideThePoint(m_364.at(0), false);
        m_364.at(0)->setXY(XtoScreenX(m_440[near].x), YtoScreenY(m_440[near].y), true);
        if (ALL_POINTS) {
            HideThePoint(m_364.at(1), false);
            m_364.at(1)->setXY(XtoScreenX(m_440[1 - near].x), YtoScreenY(m_440[1 - near].y), true);
        }
        HOST_FREE(m_440);
    } else if (function->getFunctionStruct() == 2) {
        int count = IntersectConics(GetConic(conic), function->getFunctionConic(), m_448);
        for (int i = 0; i < POINTS(4); i++) {
            if (m_596 == 5) {
                HideThePoint(m_364.at(i), false);
                if (i < count)
                    m_364.at(i)->setXY(XtoScreenX(m_448[i].x), YtoScreenY(m_448[i].y), true);
                else
                    HideThePoint(m_364.at(i), true);
            } else {
                double x = -9999;
                double y = -9999;
                for (int k = 0; k < count; k++) {
                    double dx = x - m_364.at(0)->m_368;
                    double dy = y - m_364.at(0)->m_376;
                    double dx1 = XtoScreenX(m_448[k].x) - m_364.at(0)->m_368;
                    double dy1 = YtoScreenY(m_448[k].y) - m_364.at(0)->m_376;
                    if (pow(dx, 2) + pow(dy, 2) > pow(dx1, 2) + pow(dy1, 2)) {
                        x = XtoScreenX(m_448[k].x);
                        y = YtoScreenY(m_448[k].y);
                    }
                }
                HideThePoint(m_364.at(0), false);
                if (x != -9999 && y != -9999)
                    m_364.at(0)->setXY(x, y, true);
                else
                    HideThePoint(m_364.at(0), true);
                break;
            }
        }
    }
}

void DMSIntersectPoint::MakePointByFunctionFunction(DMSFunction *first, DMSFunction *second)
{
    Tag_CDMSLine l1, l2;
    if (first->getFunctionStruct() == 1 && second->getFunctionStruct() == 1) {
        int count = 0;
        l1 = first->getFunctionLine();
        l1 = LineToPoints(l1);
        l1.type = 0;
        l2 = second->getFunctionLine();
        l2 = LineToPoints(l2);
        l2.type = 0;
        tag_CDMSPOINT *p = IntersectLines(l1, l2, &count);
        if (count == 2) {
            HideThePoint(m_364.at(0), false);
            m_364.at(0)->setXY(XtoScreenX(p->x), YtoScreenY(p->y), true);
            free(p);
        } else {
            HideThePoint(m_364.at(0), true);
        }
        return;
    }
    if (first->getFunctionStruct() == 1 && second->getFunctionStruct() == 2) {
        l1 = first->getFunctionLine();
        l1 = LineToPoints(l1);
        l1.type = 0;
        m_440 = IntersectLineConic(l1, second->getFunctionConic());
        if (!m_440) {
            for (int i = 0; i < (int)m_364.count(); i++)
                HideThePoint(m_364.at(i), true);
            return;
        }
        double dx = XtoScreenX(m_440[0].x) - m_364.at(0)->m_368;
        double dy = YtoScreenY(m_440[0].y) - m_364.at(0)->m_376;
        double dx1 = XtoScreenX(m_440[1].x) - m_364.at(0)->m_368;
        double dy1 = YtoScreenY(m_440[1].y) - m_364.at(0)->m_376;
        int near;
        if (pow(dx, 2) + pow(dy, 2) > pow(dx1, 2) + pow(dy1, 2))
            near = 1;
        else
            near = 0;
        HideThePoint(m_364.at(0), false);
        m_364.at(0)->setXY(XtoScreenX(m_440[near].x), YtoScreenY(m_440[near].y), true);
        if (ALL_POINTS) {
            HideThePoint(m_364.at(1), false);
            m_364.at(1)->setXY(XtoScreenX(m_440[1 - near].x), YtoScreenY(m_440[1 - near].y), true);
        }
        HOST_FREE(m_440);
        return;
    }
    if (first->getFunctionStruct() == 2 && second->getFunctionStruct() == 1) {
        l1 = second->getFunctionLine();
        l1 = LineToPoints(l1);
        l1.type = 0;
        m_440 = IntersectLineConic(l1, first->getFunctionConic());
        if (!m_440) {
            for (int i = 0; i < (int)m_364.count(); i++)
                HideThePoint(m_364.at(i), true);
            return;
        }
        double dx = XtoScreenX(m_440[0].x) - m_364.at(0)->m_368;
        double dy = YtoScreenY(m_440[0].y) - m_364.at(0)->m_376;
        double dx1 = XtoScreenX(m_440[1].x) - m_364.at(0)->m_368;
        double dy1 = YtoScreenY(m_440[1].y) - m_364.at(0)->m_376;
        int near;
        if (pow(dx, 2) + pow(dy, 2) > pow(dx1, 2) + pow(dy1, 2))
            near = 1;
        else
            near = 0;
        HideThePoint(m_364.at(0), false);
        m_364.at(0)->setXY(XtoScreenX(m_440[near].x), YtoScreenY(m_440[near].y), true);
        if (ALL_POINTS) {
            HideThePoint(m_364.at(1), false);
            m_364.at(1)->setXY(XtoScreenX(m_440[1 - near].x), YtoScreenY(m_440[1 - near].y), true);
        }
        HOST_FREE(m_440);
        return;
    }
    if (first->getFunctionStruct() == 2 && second->getFunctionStruct() == 2) {
        int count = IntersectConics(first->getFunctionConic(), second->getFunctionConic(), m_448);
        qDebug("mynum=%d", count);
        for (int i = 0; i < POINTS(4); i++) {
            if (m_596 == 5) {
                HideThePoint(m_364.at(i), false);
                if (i < count)
                    m_364.at(i)->setXY(XtoScreenX(m_448[i].x), YtoScreenY(m_448[i].y), true);
                else
                    HideThePoint(m_364.at(i), true);
            } else {
                double x = -9999;
                double y = -9999;
                for (int k = 0; k < count; k++) {
                    double dx = x - m_364.at(0)->m_368;
                    double dy = y - m_364.at(0)->m_376;
                    double dx1 = XtoScreenX(m_448[k].x) - m_364.at(0)->m_368;
                    double dy1 = YtoScreenY(m_448[k].y) - m_364.at(0)->m_376;
                    if (pow(dx, 2) + pow(dy, 2) > pow(dx1, 2) + pow(dy1, 2)) {
                        x = XtoScreenX(m_448[k].x);
                        y = YtoScreenY(m_448[k].y);
                    }
                }
                HideThePoint(m_364.at(0), false);
                if (x != -9999 && y != -9999 && count > 0)
                    m_364.at(0)->setXY(x, y, true);
                else
                    HideThePoint(m_364.at(0), true);
                break;
            }
        }
    }
}

void DMSIntersectPoint::MakePointByLineFunction(DMSLine *line, DMSFunction *function)
{
    Tag_CDMSLine l1 HOST_ZERO;
    m_404.FillStruct(line, &l1);
    if (function->getFunctionStruct() == 1) {
        Tag_CDMSLine l2;
        l2 = function->getFunctionLine();
        l2 = LineToPoints(l2);
        l2.x1 = XtoScreenX(l2.x1);
        l2.x2 = XtoScreenX(l2.x2);
        l2.y1 = YtoScreenY(l2.y1);
        l2.y2 = YtoScreenY(l2.y2);
        l1 = Coefficient(l1);
        l2 = Coefficient(l2);
        l1.type = getLineType(line);
        l2.type = 0;
        int count = 0;
        tag_CDMSPOINT *p = IntersectLines(l1, l2, &count);
        if (count == 2) {
            if (!Test_PointOnLine(*p, l1) || !Test_PointOnLine(*p, l2))
                count = 0;
        }
        if (count == 2) {
            HideThePoint(m_364.at(0), false);
            m_364.at(0)->setXY(p->x, p->y, true);
        } else {
            HideThePoint(m_364.at(0), true);
        }
        if (p)
            free(p);
    } else if (function->getFunctionStruct() == 2) {
        m_408.x = ScreenXtoX(l1.x1);
        m_408.y = ScreenYtoY(l1.y1);
        m_424.x = ScreenXtoX(l1.x2);
        m_424.y = ScreenYtoY(l1.y2);
        l1 = Coefficient_two(m_408, m_424);
        l1.type = 0;
        m_440 = IntersectLineConic(l1, function->getFunctionConic());
        l1.type = getLineType(line);
        if (!m_440) {
            for (int i = 0; i < (int)m_364.count(); i++)
                HideThePoint(m_364.at(i), true);
            return;
        }
        double dx = XtoScreenX(m_440[0].x) - m_364.at(0)->m_368;
        double dy = YtoScreenY(m_440[0].y) - m_364.at(0)->m_376;
        double dx1 = XtoScreenX(m_440[1].x) - m_364.at(0)->m_368;
        double dy1 = YtoScreenY(m_440[1].y) - m_364.at(0)->m_376;
        int near;
        if (pow(dx, 2) + pow(dy, 2) > pow(dx1, 2) + pow(dy1, 2))
            near = 1;
        else
            near = 0;
        qDebug("index=%d", m_596);
        if (Test_PointOnLine(m_440[near], l1)) {
            HideThePoint(m_364.at(0), false);
        } else {
            HideThePoint(m_364.at(0), true);
        }
        m_364.at(0)->setXY(XtoScreenX(m_440[near].x), YtoScreenY(m_440[near].y), true);
        if (ALL_POINTS) {
            qDebug("22222222222");
            if (Test_PointOnLine(m_440[1 - near], l1)) {
                qDebug("333333333333");
                HideThePoint(m_364.at(1), false);
            } else {
                HideThePoint(m_364.at(1), true);
            }
            m_364.at(1)->setXY(XtoScreenX(m_440[1 - near].x), YtoScreenY(m_440[1 - near].y), true);
        }
        free(m_440);
    } else {
        l1.x1 = ScreenXtoX(l1.x1);
        l1.x2 = ScreenXtoX(l1.x2);
        l1.y1 = ScreenYtoY(l1.y1);
        l1.y2 = ScreenYtoY(l1.y2);
        l1 = Coefficient(l1);
        if (fabs(l1.a) < 1e-10 && fabs(l1.c) < 1e-10) {     // the x axis: a zero of the function
            QString text = function->GetNoParaExpress();
            QString derived = function->GetNoParaDeriveExpress();
            tag_CDMSPOINT p;
            int found = 0;
            if (!(derived == "") && !(text == "")) {
                if (m_364.at(0)->m_368 > 0 && m_364.at(0)->m_368 < gScreenWidth)
                    found = NewtonRaphsonMethodSolveFounction((char *)text.latin1(), (char *)derived.latin1(),
                                                              ScreenXtoX(m_364.at(0)->m_368), 1e-5, 100, &p);
                else
                    found = NewtonRaphsonMethodSolveFounction((char *)text.latin1(), (char *)derived.latin1(),
                                                              ScreenXtoX(rand() % gScreenWidth), 1e-5, 100, &p);
            }
            if (found == 1) {
                HideThePoint(m_364.at(0), false);
                m_364.at(0)->setXY(XtoScreenX(p.x), YtoScreenY(p.y), true);
            } else {
                HideThePoint(m_364.at(0), true);
            }
        }
    }
}

void DMSIntersectPoint::MakePointByCirlceFunction(DMSCircle *circle, DMSFunction *function)
{
    tag_CDMSCIRCLE c1;
    c1.r = circle->m_384 / DmsZoom;
    c1.center.x = ScreenXtoX(circle->getCenter()->m_368);
    c1.center.y = ScreenYtoY(circle->getCenter()->m_376);
    if (function->getFunctionStruct() == 1) {
        Tag_CDMSLine line = function->getFunctionLine();
        line = LineToPoints(line);
        line.type = 0;
        m_440 = IntersectLineCircle(line, c1);
        if (!m_440) {
            for (int i = 0; i < (int)m_364.count(); i++)
                HideThePoint(m_364.at(i), true);
            return;
        }
        double dx = XtoScreenX(m_440[0].x) - m_364.at(0)->m_368;
        double dy = YtoScreenY(m_440[0].y) - m_364.at(0)->m_376;
        double dx1 = XtoScreenX(m_440[1].x) - m_364.at(0)->m_368;
        double dy1 = YtoScreenY(m_440[1].y) - m_364.at(0)->m_376;
        int near;
        if (pow(dx, 2) + pow(dy, 2) > pow(dx1, 2) + pow(dy1, 2))
            near = 1;
        else
            near = 0;
        HideThePoint(m_364.at(0), false);
        m_364.at(0)->setXY(XtoScreenX(m_440[near].x), YtoScreenY(m_440[near].y), true);
        if (ALL_POINTS) {
            HideThePoint(m_364.at(1), false);
            m_364.at(1)->setXY(XtoScreenX(m_440[1 - near].x), YtoScreenY(m_440[1 - near].y), true);
        }
        free(m_440);
    } else if (function->getFunctionStruct() == 2) {
        int count = IntersectCircleConic(c1, function->getFunctionConic(), m_448);
        for (int i = 0; i < POINTS(4); i++) {
            if (m_596 == 5) {
                HideThePoint(m_364.at(i), false);
                if (i < count)
                    m_364.at(i)->setXY(XtoScreenX(m_448[i].x), YtoScreenY(m_448[i].y), true);
                else
                    HideThePoint(m_364.at(i), true);
            } else {
                double x = -9999;
                double y = -9999;
                for (int k = 0; k < count; k++) {
                    double dx = x - m_364.at(0)->m_368;
                    double dy = y - m_364.at(0)->m_376;
                    double dx1 = XtoScreenX(m_448[k].x) - m_364.at(0)->m_368;
                    double dy1 = YtoScreenY(m_448[k].y) - m_364.at(0)->m_376;
                    if (pow(dx, 2) + pow(dy, 2) > pow(dx1, 2) + pow(dy1, 2)) {
                        x = XtoScreenX(m_448[k].x);
                        y = YtoScreenY(m_448[k].y);
                    }
                }
                HideThePoint(m_364.at(0), false);
                if (x != -9999 && y != -9999)
                    m_364.at(0)->setXY(x, y, true);
                else
                    HideThePoint(m_364.at(0), true);
                break;
            }
        }
    }
}

void DMSIntersectPoint::compute()
{
#ifndef __mips__
    if (m_364.isEmpty())        // the vendor uses address 0
        return;
#endif
    if (m_396 && m_400) {
        if (!m_396->dmsExist() || !m_400->dmsExist()) {
            for (int i = 0; i < (int)m_364.count(); i++) {
                m_364.at(i)->setExist(false);
                m_364.at(i)->setVisible(false);
                if (m_364.at(i)->dmsNameItem())
                    m_364.at(i)->dmsNameItem()->setVisible(false);
            }
            return;
        }
        switch (m_592) {
        case 11: {      // line, line
            Tag_CDMSLine l1 HOST_ZERO;
            Tag_CDMSLine l2 HOST_ZERO;
            m_404.FillStruct((DMSLine *)m_396, &l1);
            m_404.FillStruct((DMSLine *)m_400, &l2);
            l1 = Coefficient(l1);
            l2 = Coefficient(l2);
            l1.type = getLineType(m_396);
            l2.type = getLineType(m_400);
            int count = 0;
            tag_CDMSPOINT *p = IntersectLines(l1, l2, &count);
            if (count == 2) {
                if (!Test_PointOnLine(*p, l1) || !Test_PointOnLine(*p, l2))
                    count = 0;
            }
            if (count == 2) {
                HideThePoint(m_364.at(0), false);
                m_364.at(0)->setXY(p->x, p->y, true);
            } else {
                HideThePoint(m_364.at(0), true);
            }
            if (count == 2)
                free(p);
            break;
        }
        case 12: {      // line, circle
            Tag_CDMSLine l HOST_ZERO;
            m_404.FillStruct((DMSLine *)m_396, &l);
            m_408.x = ScreenXtoX(l.x1);
            m_408.y = ScreenYtoY(l.y1);
            m_424.x = ScreenXtoX(l.x2);
            m_424.y = ScreenYtoY(l.y2);
            l = Coefficient_two(m_408, m_424);
            l.type = getLineType(m_396);
            tag_CDMSCIRCLE c;
            c.r = ((DMSCircle *)m_400)->m_384 / DmsZoom;
            c.center.x = ScreenXtoX(((DMSCircle *)m_400)->getCenter()->m_368);
            c.center.y = ScreenYtoY(((DMSCircle *)m_400)->getCenter()->m_376);
            m_440 = IntersectLineCircle(l, c);
            if (!m_440) {
                for (int i = 0; i < (int)m_364.count(); i++)
                    HideThePoint(m_364.at(i), true);
                break;
            }
            double dx = XtoScreenX(m_440[0].x) - m_364.at(0)->m_368;
            double dy = YtoScreenY(m_440[0].y) - m_364.at(0)->m_376;
            double dx1 = XtoScreenX(m_440[1].x) - m_364.at(0)->m_368;
            double dy1 = YtoScreenY(m_440[1].y) - m_364.at(0)->m_376;
            int near;
            if (pow(dx, 2) + pow(dy, 2) > pow(dx1, 2) + pow(dy1, 2))
                near = 1;
            else
                near = 0;
            if (Test_PointOnLine(m_440[near], l)) {
                HideThePoint(m_364.at(0), false);
            } else {
                m_364.at(0)->setExist(false);
            }
            m_364.at(0)->setXY(XtoScreenX(m_440[near].x), YtoScreenY(m_440[near].y), true);
            if (ALL_POINTS) {
                if (Test_PointOnLine(m_440[1 - near], l)) {
                    HideThePoint(m_364.at(1), false);
                } else {
                    m_364.at(1)->setExist(false);
                }
                m_364.at(1)->setXY(XtoScreenX(m_440[1 - near].x), YtoScreenY(m_440[1 - near].y), true);
            }
            free(m_440);
            break;
        }
        case 13:        // line, function
            if (((DMSFunction *)m_400)->getFunctionStruct() == m_600 + 1) {
                MakePointByLineFunction((DMSLine *)m_396, (DMSFunction *)m_400);
            } else {
                for (int i = 0; i < (int)m_364.count(); i++)
                    HideThePoint(m_364.at(i), true);
            }
            break;
        case 15: {      // line, conic
            m_404.FillStruct((DMSLine *)m_396, &m_512);
            m_408.x = ScreenXtoX(m_512.x1);
            m_408.y = ScreenYtoY(m_512.y1);
            m_424.x = ScreenXtoX(m_512.x2);
            m_424.y = ScreenYtoY(m_512.y2);
            m_512 = Coefficient_two(m_408, m_424);
            m_512.type = 0;
            m_440 = IntersectLineConic(m_512, GetConic(m_400));
            m_512.type = getLineType(m_396);
            if (!m_440) {
                for (int i = 0; i < (int)m_364.count(); i++)
                    HideThePoint(m_364.at(i), true);
                break;
            }
            double dx = XtoScreenX(m_440[0].x) - m_364.at(0)->m_368;
            double dy = YtoScreenY(m_440[0].y) - m_364.at(0)->m_376;
            double dx1 = XtoScreenX(m_440[1].x) - m_364.at(0)->m_368;
            double dy1 = YtoScreenY(m_440[1].y) - m_364.at(0)->m_376;
            int near;
            if (pow(dx, 2) + pow(dy, 2) > pow(dx1, 2) + pow(dy1, 2))
                near = 1;
            else
                near = 0;
            if (Test_PointOnLine(m_440[near], m_512)) {
                HideThePoint(m_364.at(0), false);
            } else {
                m_364.at(0)->setExist(false);
            }
            m_364.at(0)->setXY(XtoScreenX(m_440[near].x), YtoScreenY(m_440[near].y), true);
            if (ALL_POINTS) {
                if (Test_PointOnLine(m_440[1 - near], m_512)) {
                    HideThePoint(m_364.at(1), false);
                } else {
                    m_364.at(1)->setExist(false);
                }
                m_364.at(1)->setXY(XtoScreenX(m_440[1 - near].x), YtoScreenY(m_440[1 - near].y), true);
            }
            HOST_FREE(m_440);
            break;
        }
        case 22: {      // circle, circle
            tag_CDMSCIRCLE c1;
            c1.r = ((DMSCircle *)m_396)->m_384 / DmsZoom;
            c1.center.x = ScreenXtoX(((DMSCircle *)m_396)->getCenter()->m_368);
            c1.center.y = ScreenYtoY(((DMSCircle *)m_396)->getCenter()->m_376);
            tag_CDMSCIRCLE c2;
            c2.r = ((DMSCircle *)m_400)->m_384 / DmsZoom;
            c2.center.x = ScreenXtoX(((DMSCircle *)m_400)->getCenter()->m_368);
            c2.center.y = ScreenYtoY(((DMSCircle *)m_400)->getCenter()->m_376);
            m_440 = IntersectCircles(c1, c2);
            if (!m_440) {
                for (int i = 0; i < (int)m_364.count(); i++)
                    HideThePoint(m_364.at(i), true);
                break;
            }
            double dx = XtoScreenX(m_440[0].x) - m_364.at(0)->m_368;
            double dy = YtoScreenY(m_440[0].y) - m_364.at(0)->m_376;
            double dx1 = XtoScreenX(m_440[1].x) - m_364.at(0)->m_368;
            double dy1 = YtoScreenY(m_440[1].y) - m_364.at(0)->m_376;
            int near;
            if (pow(dx, 2) + pow(dy, 2) > pow(dx1, 2) + pow(dy1, 2))
                near = 1;
            else
                near = 0;
            HideThePoint(m_364.at(0), false);
            m_364.at(0)->setXY(XtoScreenX(m_440[near].x), YtoScreenY(m_440[near].y), true);
            if (ALL_POINTS) {
                HideThePoint(m_364.at(1), false);
                m_364.at(1)->setXY(XtoScreenX(m_440[1 - near].x), YtoScreenY(m_440[1 - near].y), true);
            }
            HOST_FREE(m_440);
            break;
        }
        case 23:        // circle, function
            if (((DMSFunction *)m_400)->getFunctionStruct() == m_600 + 1) {
                MakePointByCirlceFunction((DMSCircle *)m_396, (DMSFunction *)m_400);
            } else {
                for (int i = 0; i < (int)m_364.count(); i++)
                    HideThePoint(m_364.at(i), true);
            }
            break;
        case 25: {      // circle, conic
            tag_CDMSCIRCLE c1;
            c1.r = ((DMSCircle *)m_396)->m_384 / DmsZoom;
            c1.center.x = ScreenXtoX(((DMSCircle *)m_396)->getCenter()->m_368);
            c1.center.y = ScreenYtoY(((DMSCircle *)m_396)->getCenter()->m_376);
            int count = IntersectCircleConic(c1, GetConic(m_400), m_448);
            for (int i = 0; i < POINTS(4); i++) {
                if (m_596 == 5) {
                    HideThePoint(m_364.at(i), false);
                    if (i < count)
                        m_364.at(i)->setXY(XtoScreenX(m_448[i].x), YtoScreenY(m_448[i].y), true);
                    else
                        HideThePoint(m_364.at(i), true);
                } else {
                    double x = -9999;
                    double y = -9999;
                    for (int k = 0; k < count; k++) {
                        double dx = x - m_364.at(0)->m_368;
                        double dy = y - m_364.at(0)->m_376;
                        double dx1 = XtoScreenX(m_448[k].x) - m_364.at(0)->m_368;
                        double dy1 = YtoScreenY(m_448[k].y) - m_364.at(0)->m_376;
                        if (pow(dx, 2) + pow(dy, 2) > pow(dx1, 2) + pow(dy1, 2)) {
                            x = XtoScreenX(m_448[k].x);
                            y = YtoScreenY(m_448[k].y);
                        }
                    }
                    HideThePoint(m_364.at(0), false);
                    if (x != -9999 && y != -9999)
                        m_364.at(0)->setXY(x, y, true);
                    else
                        HideThePoint(m_364.at(0), true);
                    break;
                }
            }
            break;
        }
        case 33:        // function, function
            if (((DMSFunction *)m_396)->getFunctionStruct() == ((m_600 & 2) >> 1) + 1
                && ((DMSFunction *)m_400)->getFunctionStruct() == (m_600 & 1) + 1) {
                MakePointByFunctionFunction((DMSFunction *)m_396, (DMSFunction *)m_400);
            } else {
                for (int i = 0; i < (int)m_364.count(); i++)
                    HideThePoint(m_364.at(i), true);
            }
            break;
        case 35:        // conic, function
            qDebug("(DMSFunction*)Second)->getFunctionStruct()=%d,funtionType=%d",
                   ((DMSFunction *)m_400)->getFunctionStruct(), m_600);
            if (((DMSFunction *)m_400)->getFunctionStruct() == m_600 + 1) {
                MakePointByConicFunction(m_396, (DMSFunction *)m_400);
            } else {
                for (int i = 0; i < (int)m_364.count(); i++)
                    HideThePoint(m_364.at(i), true);
            }
            break;
        case 55: {      // conic, conic
            int count = IntersectConics(GetConic(m_396), GetConic(m_400), m_448);
            for (int i = 0; i < POINTS(4); i++) {
                if (m_596 == 5) {
                    HideThePoint(m_364.at(i), false);
                    if (i < count)
                        m_364.at(i)->setXY(XtoScreenX(m_448[i].x), YtoScreenY(m_448[i].y), true);
                    else
                        HideThePoint(m_364.at(i), true);
                } else {
                    double x = -9999;
                    double y = -9999;
                    for (int k = 0; k < count; k++) {
                        double dx = x - m_364.at(0)->m_368;
                        double dy = y - m_364.at(0)->m_376;
                        double dx1 = XtoScreenX(m_448[k].x) - m_364.at(0)->m_368;
                        double dy1 = YtoScreenY(m_448[k].y) - m_364.at(0)->m_376;
                        if (pow(dx, 2) + pow(dy, 2) > pow(dx1, 2) + pow(dy1, 2)) {
                            x = XtoScreenX(m_448[k].x);
                            y = YtoScreenY(m_448[k].y);
                        }
                    }
                    HideThePoint(m_364.at(0), false);
                    if (x != -9999 && y != -9999)
                        m_364.at(0)->setXY(x, y, true);
                    else
                        HideThePoint(m_364.at(0), true);
                    break;
                }
            }
            break;
        }
        case 66:        // random points, a trial of the vendor
            for (int i = 0; i < POINTS(2); i++)
                m_364.at(i)->setXY(rand() % 300, YtoScreenY(0), true);
            break;
        }
    }
    for (int i = 0; i < (int)m_364.count(); i++)
        m_364.at(i)->compute();
    setModified(false);
}

DMSIntersectPoint::~DMSIntersectPoint()
{
}
