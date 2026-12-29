// Iterated figures: a group of points and rules that map the points of one picture to the next one.

#include "dmsnames.h"
#include <iostream>     // vendor: not used
#include "dmscolortable.h"

#include <math.h>

#include <qpixmap.h>

#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsgroup.h"
#include "dmshandle.h"
#include "dmsimagedata.h"
#include "dmsline.h"
#include "dmslink.h"
#include "dmsmpoint.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmstracepixmap.h"
#include "dmstranslate.h"

#include "dmshostinit.h"
#include <qapplication.h>  // not needed; with it the compiler makes the same code as the vendor's

int DMSGroup::IterateTimes = 3;

DMSGroup::DMSGroup(QCanvas *canvas)
    : DMSBaseAttribute(canvas), QCanvasLine(canvas)
{
    m_620 = "000";
    m_624 = 0;
}

DMSGroup::~DMSGroup()
{
    m_524.setAutoDelete(true);
    m_524.clear();
    m_588.setAutoDelete(true);
    m_588.clear();
    m_428.setAutoDelete(true);
    m_428.clear();
    m_364.setAutoDelete(true);
    m_364.clear();
    m_396.setAutoDelete(true);
    m_396.clear();
    m_556.setAutoDelete(true);
    m_556.clear();
}

void DMSGroup::IterateIncrease()
{
    Iterate(m_624 + 1);
    canvas()->update();
}

void DMSGroup::IterateDecrease()
{
    Iterate(m_624 - 1);
    canvas()->update();
}

void DMSGroup::load(QDataStream &s)
{
    int version;
    int times;
    int points;
    int maps;
    s >> version;
    s >> times;
    s >> points;
    for (int i = 0; i < points; i++) {
        int id;
        s >> id;
        DMSBaseAttribute *item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("----load DMSGroup error!!!!");
            return;
        }
        AddToGroup(item);
    }
    s >> maps;
    for (int i = 0; i < maps; i++) {
        QString map;
        s >> map;
        m_588.append(new QString(map));
    }
    DMSBaseAttribute::loadNoPic(s);
    m_624 = 0;
    Iterate(times);
    m_624 = times;
    if (m_phandle)
        m_phandle->ShowIterateHandle(this);
}

void DMSGroup::save(QDataStream &s)
{
    s << 1;             // version
    s << m_624;
    int n = m_460.count();
    s << n;
    for (int i = 0; i < n; i++)
        s << m_460.at(i)->m_76;
    n = m_588.count();
    s << n;
    for (int i = 0; i < n; i++)
        s << *m_588.at(i);
    DMSBaseAttribute::saveNoPic(s);
}

void DMSGroup::Iterate(int times)
{
    if (times < 0)
        return;
    if (m_588.count() == 0)
        return;
    QList<DMSImageData> from;
    QList<DMSImageData> to;
    int maps = m_588.count();
    if (m_428.count() == 0)
        getFirstImage();
    int total = 0;
    for (int i = 0; i < times; i++)
        total += dmsInt(pow((double)maps, (double)(i + 1)));
    total++;
    while ((int)m_428.count() > total) {
        delete m_428.at(m_428.count() - 1);
        m_428.last();
        m_428.remove();
    }
    int first = m_428.count() - dmsInt(pow((double)maps, (double)m_624));
    for (int i = first; i < (int)m_428.count(); i++)
        from.append(m_428.at(i));
    for (int i = m_624; i < times; i++) {
        to.clear();
        for (int j = 0; j < (int)from.count(); j++) {
            for (int k = 0; k < maps; k++) {
                ChangeMap(k);
                to.append(MakeImage(from.at(j), k));
            }
        }
        from.clear();
        for (int j = 0; j < (int)to.count(); j++)
            from.append(to.at(j));
    }
    m_624 = times;
    emit Iterated(times);
    setModified(true);
}

// The first picture is the points themselves. Points that depend on others of the group get a rule.
DMSImageData *DMSGroup::getFirstImage()
{
    DMSImageData *image = new DMSImageData(0, 0);
    for (int i = 0; i < (int)m_460.count(); i++) {
        if (IsFree(m_460.at(i))) {
            int *index = new int;
            *index = i;
            m_524.append(index);
            int first = m_364.count();
            index = new int;
            *index = first;
            m_556.append(index);
            FindRelationShip(i);
            m_364.append(0);
        }
        m_460.at(i)->AddToList(this);
        tag_CDMSPOINT *p = new tag_CDMSPOINT;
        DMSTranslate().FillStruct(m_460.at(i), p);
        image->m_36.append(p);
        for (int j = i + 1; j < (int)m_460.count(); j++) {
            if (SearchLine(m_460.at(i), m_460.at(j))) {
                SearchValue *line = new SearchValue;
                line->m_4 = j;
                line->m_8 = -1;
                line->m_16 = 0;
                line->m_12 = 0;
                line->m_0 = i;
                m_396.append(line);
            }
        }
    }
    m_428.append(image);
    return image;
}

// Adds the rules of all points that depend on this one
void DMSGroup::FindRelationShip(int index)
{
    QList<DMSBaseAttribute> list = m_460.at(index)->dependentsCopy();
    for (int i = 0; i < (int)list.count(); i++) {
        if (list.at(i)->getRTTI() == 0xc20) {
            DMSLink *link = (DMSLink *)list.at(i);
            for (int j = 0; j < (int)m_460.count(); j++) {
                if (m_460.at(j) == link->m_400 && index != j) {
                    SearchValue *value = new SearchValue;
                    value->m_0 = -1;
                    value->m_4 = -1;
                    value->m_8 = j;
                    value->m_16 = 0;
                    value->m_12 = link;
                    for (int k = 0; k < (int)m_460.count(); k++) {
                        if (m_460.at(k) == link->m_392)
                            value->m_0 = k;
                        if (m_460.at(k) == link->m_396)
                            value->m_4 = k;
                    }
                    m_364.append(value);
                    FindRelationShip(j);
                }
            }
        }
        if (list.at(i)->getRTTI() == 0x304) {
            DMSMPoint *point = (DMSMPoint *)list.at(i);
            for (int j = 0; j < (int)m_460.count(); j++) {
                if (point == m_460.at(j) && index != j) {
                    SearchValue *value = new SearchValue;
                    value->m_0 = -1;
                    value->m_4 = -1;
                    value->m_8 = j;
                    value->m_12 = 0;
                    value->m_16 = point;
                    for (int k = 0; k < (int)m_460.count(); k++) {
                        if (m_460.at(k) == point->m_496)
                            value->m_0 = k;
                        if (m_460.at(k) == point->m_500)
                            value->m_4 = k;
                    }
                    m_364.append(value);
                    FindRelationShip(j);
                }
            }
        }
    }
}

DMSLink *DMSGroup::SearchLink(DMSPoint *point1, DMSPoint *point2, int first)
{
    QList<DMSBaseAttribute> list = point1->dependentsCopy();
    for (int i = first; i < (int)list.count(); i++) {
        if (list.at(i)->getRTTI() == 0xc20) {
            DMSLink *link = (DMSLink *)list.at(i);
            if (link->m_368 % 10 != 0 && ((link->m_392 == point1 && link->m_400 == point2) || link->m_392 == point2))
                return link;
            if (point1 != link->m_400 && (link->m_392 == point2 || point2 == link->m_396))
                return link;
        }
    }
    return 0;
}

int DMSGroup::IsFree(DMSPoint *point)
{
    if (point->rtti() == 0x304)
        return 0;
    QList<DMSBaseAttribute> list = point->dependentsCopy();
    for (int i = 0; i < (int)list.count(); i++) {
        if (list.at(i)->getRTTI() == 0xc20) {
            DMSLink *link = (DMSLink *)list.at(i);
            if (link->m_400 == point)
                return 0;
        }
    }
    return 1;
}

DMSLine *DMSGroup::SearchLine(DMSPoint *point1, DMSPoint *point2)
{
    QList<DMSBaseAttribute> list = point1->dependentsCopy();
    for (int i = 0; i < (int)list.count(); i++) {
        if ((list.at(i)->getRTTI() & 0xff00) == 0x500) {
            DMSLine *line = (DMSLine *)list.at(i);
            if ((point1 == line->m_368 && point2 == line->m_372) || (point2 == line->m_368 && point1 == line->m_372))
                return line;
        }
    }
    return 0;
}

DMSImageData *DMSGroup::MakeImage(DMSImageData *from, int map)
{
    DMSImageData *image = new DMSImageData(m_460.at(0)->canvas(), map);
    image->m_72 = from;
    int n = from->m_36.count();
    for (int i = 0; i < n; i++) {
        int j = getMap(i);
        tag_CDMSPOINT *p = new tag_CDMSPOINT;
        *p = *from->m_36.at(j);
        image->m_36.append(p);
    }
    m_428.append(image);
    return image;
}

DMSPoint *DMSGroup::LocatePoint(int index)
{
    return m_460.at(index);
}

void DMSGroup::compute()
{
    setModified(false);
    Update();
    setModified(false);
}

void DMSGroup::Update()
{
    if (m_428.at(0))
        GetData();
    for (int i = 1; i < (int)m_428.count(); i++) {
        if (!m_428.at(i)->m_72)
            continue;
        DMSImageData *image = m_428.at(i);
        // The same map each time; the vendor does the work once for each map of the group.
        for (int j = 0; j < (int)m_588.count(); j++) {
            ChangeMap(image->m_76);
            for (int k = 0; k < (int)m_524.count(); k++) {
                int free = *m_524.at(k);
                int first = *m_556.at(k);
                *image->m_36.at(free) = *image->m_72->m_36.at(getMap(free));
                for (int l = first; l < (int)m_364.count(); l++) {
                    SearchValue *value = m_364.at(l);
                    if (!value)
                        break;
                    if (value->m_16) {
                        double ratio = value->m_16->m_488;
                        if (ratio != -1 && value->m_0 != -1 && value->m_4 != -1) {
                            tag_CDMSPOINT p1 = *image->m_36.at(value->m_0);
                            tag_CDMSPOINT p2 = *image->m_36.at(value->m_4);
                            image->m_36.at(value->m_8)->x = 1 / (ratio + 1) * (p1.x - p2.x) + p2.x;
                            image->m_36.at(value->m_8)->y = p2.y + 1 / (ratio + 1) * (p1.y - p2.y);
                        }
                    } else {
                        double x = value->m_12->m_376;
                        double y = -value->m_12->m_384;
                        if (fabs(x) > 999999)
                            return;
                        switch (value->m_12->m_368 % 10) {
                        case 0:
                            if (value->m_0 != -1 && value->m_4 != -1)
                                *image->m_36.at(value->m_8) = GetPointMirrorPoint(*image->m_36.at(value->m_0), *image->m_36.at(value->m_4));
                            break;
                        case 1:
                            if (value->m_0 != -1 && value->m_4 != -1)
                                *image->m_36.at(value->m_8) = GetRotatePoint(*image->m_36.at(value->m_0), *image->m_36.at(value->m_4), x);
                            break;
                        case 2:
                            if (value->m_0 != -1 && value->m_4 != -1) {
                                tag_CDMSPOINT p1 = *image->m_36.at(value->m_0);
                                tag_CDMSPOINT p2 = *image->m_36.at(value->m_4);
                                image->m_36.at(value->m_8)->x = x * (p1.x - p2.x) + p2.x;
                                image->m_36.at(value->m_8)->y = x * (p1.y - p2.y) + p2.y;
                            }
                            break;
                        case 3:
                            if (fabs(y) > 999999)
                                return;
                            image->m_36.at(value->m_8)->x = x + image->m_36.at(value->m_0)->x;
                            image->m_36.at(value->m_8)->y = y + image->m_36.at(value->m_0)->y;
                            break;
                        }
                    }
                }
            }
        }
    }
    if (m_pTracePixmap) {
        m_pTracePixmap->getPixmap()->fill(Qt::white);
        m_pTracePixmap->m_60->repaintAxesAndGridNoUpdate();
    }
    for (int i = 1; (uint)i < m_428.count(); i++) {
        m_428.at(i)->DrawImage();
        for (int j = 0; j < (int)m_396.count(); j++)
            m_428.at(i)->drawLine(m_396.at(j)->m_0, m_396.at(j)->m_4);
    }
}

void DMSGroup::GetData()
{
    DMSTranslate translate;
    for (int i = 0; i < (int)m_460.count(); i++)
        translate.FillStruct(m_460.at(i), m_428.at(0)->m_36.at(i));
}

// A map is one string with three digits for each point
QString DMSGroup::SetMapString()
{
    QString map("");
    for (int i = 0; i < (int)m_492.count(); i++) {
        QString number = QString::number(*m_492.at(i));
        while (number.length() < 3)
            number = "0" + number;
        map += number;
    }
    m_588.append(new QString(map));
    return map;
}

int DMSGroup::getMap(int index)
{
    QString s = m_620.left((index + 1) * 3);
    s = s.right(3);
    return s.toInt();
}

void DMSGroup::Swap(int i, int j)
{
    int *a = m_492.at(i);
    int *b = m_492.at(j);
    m_492.insert(i, b);
    m_492.remove(i + 1);
    m_492.insert(j, a);
    m_492.remove(j + 1);
}

void DMSGroup::ClearMap()
{
    m_492.setAutoDelete(true);
    m_492.clear();
}

void DMSGroup::ChangeMap(int index)
{
    m_620 = *m_588.at(index);
}

int DMSGroup::AddToGroup(DMSBaseAttribute *item)
{
    m_460.append((DMSPoint *)item);
    return m_460.count();
}

void DMSGroup::SetMap()
{
    for (int i = 0; i < (int)m_460.count(); i++) {
        int *index = new int;
        *index = i;
        m_492.append(index);
    }
}

void DMSGroup::setModified(bool on)
{
    DMSBaseAttribute::setModified(on);
}

int DMSGroup::LocatePoint(int, double)
{
    return 0;
}

bool DMSGroup::getModified()
{
    return m_44;
}
