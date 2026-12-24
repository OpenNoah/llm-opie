/* vlptable.cpp -- VLPTable (vendor 0x521A10..0x523B10). */

#include "vlptable.h"
#include <stdlib.h>
#include "nk2pub.h"


const int    TABLE_FOOT1_STARTX = 6;
const int    TABLE_FOOT1_ENDX = 11;
const int    TABLE_FOOT2_STARTX = 42;
const int    TABLE_FOOT2_ENDX = 47;
const int    TABLE_WIDTH = 53;
const double TABLE_NET_WEIGHT = 200;

int VLPTable::s_iNum = 0;

void VLPTable::linkUtensilChanged()
{
    attrChanged();
}

/* Puts u (0: all of them) onto the table: on its top, or between the feet of
 * the upended one. */
void VLPTable::resetLinkPosition(VLPUtensil* u)
{
    for (VLPUtensil* p = m_poiseList.first(); p; p = m_poiseList.next()) {
        if (!u || u == p) {
            int x = p->getX();
            int y = m_rect.top() - p->getRect().height();
            if (m_status == TS_UPEND) {
                int min = m_rect.left() + TABLE_FOOT1_ENDX;
                int max = m_rect.left() - p->getRect().width() + TABLE_FOOT2_STARTX;
                y += m_rect.height() - 8;
                if (x < min)
                    x = min;
                else if (x > max)
                    x = max;
            }
            p->setPosition(x, y);
        }
    }
}

long VLPTable::tryToLinkSomeUtensil(VLPUtensil* u)
{
    if (!u || u == this || u->getType() != UT_POISE)
        return 0;
    QRect r = m_rect;
    r.rTop() -= 10;
    if (!r.contains(u->getRect().bottomLeft()) || !r.contains(u->getRect().bottomRight())) {
        m_poiseList.remove(u);
        attrChanged();
        return 0;
    }
    if (m_poiseList.find(u) < 0)
        m_poiseList.append(u);
    resetLinkPosition(u);
    attrChanged();
    return 1;
}

void VLPTable::someUtensilWillBeRemoved(VLPUtensil* u)
{
    if (m_poiseList.remove(u))
        attrChanged();
}

double VLPTable::weight()
{
    double w = TABLE_NET_WEIGHT;
    for (VLPUtensil* p = m_poiseList.first(); p; p = m_poiseList.next())
        w += p->weight();
    return w;
}

void VLPTable::positionChanged(int dx, int dy)
{
    for (VLPUtensil* p = m_poiseList.first(); p; p = m_poiseList.next())
        p->moveBy(dx, dy);
}

void VLPTable::setStatus(TABLE_STATUS status)
{
    switch (status) {
    case TS_UPRIGHT:
        loadResImg(*m_pImage, "table_upright", 1);
        break;
    case TS_UPEND:
        loadResImg(*m_pImage, "table_upend", 1);
        break;
    default:
        return;
    }
    m_status = status;
    mainImageChanged();
    resetLinkPosition(0);
    attrChanged();
}

void VLPTable::readDataOK()
{
    setStatus(m_status);
}

void VLPTable::readDataFromStringList(QStringList& list, int& n)
{
    VLPUtensil::readDataFromStringList(list, n);
    m_status = (TABLE_STATUS)list[n++].toInt();
    int count = list[n++].toInt();
    m_poiseList.clear();
    for (int i = 0; i < count; i++)
        m_poiseList.append((VLPUtensil*)(long)list[n++].toInt());
}

void VLPTable::resetLinkPointer(long clear)
{
    VLPUtensil::resetLinkPointer(clear);
    if (clear) {
        m_poiseList.clear();
        return;
    }
    QList<VLPUtensil> list;
    list.clear();
    for (VLPUtensil* p = m_poiseList.first(); p; p = m_poiseList.next())
        list.append(findUtensil((long)p));
    m_poiseList = list;
}

VLPTable::~VLPTable()
{
    s_iNum--;
}

VLPTable::VLPTable(int x, int y)
    : VLPUtensil(UT_TABLE, x, y)
{
    m_poiseList.setAutoDelete(false);
    s_iNum++;
    m_poiseList.clear();
    setStatus(TS_UPRIGHT);
}

void VLPTable::saveDataToStringList(QStringList& list)
{
    VLPUtensil::saveDataToStringList(list);
    list.append(QString::number((int)m_status));
    list.append(QString::number(m_poiseList.count()));
    for (VLPUtensil* p = m_poiseList.first(); p; p = m_poiseList.next())
        addUtensilToStringList(list, p);
}
