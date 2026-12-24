/* vlpfoam.cpp -- VLPFoam (vendor 0x51F2D0..0x521A10). */

#include "vlpfoam.h"
#include "vlptable.h"
#include <stdlib.h>
#include "nk2pub.h"


int     VLPFoam::s_iNum = 0;
QImage* VLPFoam::s_pImgOrigin = 0;

/* The table's weight in newtons; the pixels its feet and its top sink in for
 * a newton per pixel of width (names ours): alone it makes dents of 8 and 6
 * pixels. */
static double s_dbTableForce = TABLE_NET_WEIGHT * 9.8 / 1000;
static double s_dbFootRatio = ((TABLE_FOOT1_ENDX - TABLE_FOOT1_STARTX + 1) + (TABLE_FOOT2_ENDX - TABLE_FOOT2_STARTX + 1))
                              * 8 / s_dbTableForce;
static double s_dbTopRatio = TABLE_WIDTH * 6 / s_dbTableForce;

void VLPFoam::calDepth()
{
    m_iDepth = 0;
    m_iDepth2 = 0;
    m_iStart1 = 0;
    m_iEnd1 = 0;
    m_iStart2 = 0;
    m_iEnd2 = 0;
    if (!m_pTable)
        return;
    double force = m_pTable->weight() * g_dbGravityAccel / 1000;
    int start1, end1, start2, end2, width;
    double ratio;
    if (m_pTable->getType() == UT_TABLE && ((VLPTable*)m_pTable)->getStatus() == VLPTable::TS_UPRIGHT) {
        int x = m_pTable->getX() - m_rect.left();
        start1 = x + TABLE_FOOT1_STARTX;
        end1 = x + TABLE_FOOT1_ENDX;
        start2 = x + TABLE_FOOT2_STARTX;
        end2 = x + TABLE_FOOT2_ENDX;
        width = end1 - start1 + 1 + end2 - start2 + 1;
        ratio = s_dbFootRatio;
    } else {
        QRect r = m_pTable->getRect();
        start1 = (m_rect.left() < r.left() ? r.left() : m_rect.left()) - m_rect.left();
        end1 = (r.right() < m_rect.right() ? r.right() : m_rect.right()) - m_rect.left();
        start2 = 0;
        end2 = 0;
        width = end1 - start1 + 1;
        ratio = s_dbTopRatio;
    }
    m_iStart1 = start1;
    m_iEnd1 = end1;
    m_iStart2 = start2;
    m_iEnd2 = end2;
    m_iDepth = (int)(force / width * ratio);
    if (m_iDepth > m_rect.height())
        m_iDepth = m_rect.height() - 1;
    m_iDepth2 = m_iDepth;
}

void VLPFoam::freeOriginImages()
{
    if (s_iNum > 0)
        return;
    if (s_pImgOrigin) {
        delete s_pImgOrigin;
        s_pImgOrigin = 0;
    }
}

void VLPFoam::positionChanged(int dx, int dy)
{
    if (m_pTable)
        m_pTable->moveBy(dx, dy);
}

void VLPFoam::resetLinkPointer(long clear)
{
    VLPUtensil::resetLinkPointer(clear);
    if (clear) {
        m_pTable = 0;
        return;
    }
    m_pTable = findUtensil((long)m_pTable);
}

VLPFoam::~VLPFoam()
{
    s_iNum--;
    freeOriginImages();
}

/* The column x of the picture goes down by depth; only its upper half is
 * moved. */
void VLPFoam::toSink(int x, int depth)
{
    if (x < 0 || x >= m_pImage->width())
        return;
    if (depth < 0)
        depth = 0;
    else if (depth >= m_pImage->height())
        depth = m_pImage->height() - 1;
    int i;
    for (i = (m_pImage->height() - depth) / 2; i >= depth; i--) {
        uchar* dst = m_pImage->scanLine(i) + x * 4;
        uchar* src = m_pImage->scanLine(i - depth) + x * 4;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
    }
    for (; i >= 0; i--)
        (m_pImage->scanLine(i) + x * 4)[3] = 1;
}

/* The dents, with slopes at both sides. */
void VLPFoam::procSinkImage()
{
    int w = m_iDepth2 / 3;
    if (w < 2)
        w = 2;
    int step = m_iDepth2 / w;
    int i, d, start, end;
    if (m_iStart1 < m_iEnd1) {
        start = m_iStart1 - w;
        if (start < 0)
            start = 0;
        end = m_iEnd1 + w;
        if (end >= m_rect.width())
            end = m_rect.width() - 1;
        d = 1;
        for (i = start; i < m_iStart1; i++) {
            toSink(i, d);
            d += step;
        }
        for (; i <= m_iEnd1; i++)
            toSink(i, m_iDepth2);
        for (; i <= end; i++)
            toSink(i, (end - i) * step + 1);
    }
    if (m_iStart2 < m_iEnd2) {
        start = m_iStart2 - w;
        if (start < 0)
            start = 0;
        end = m_iEnd2 + w;
        if (end >= m_rect.width())
            end = m_rect.width() - 1;
        d = 1;
        for (i = start; i < m_iStart2; i++) {
            toSink(i, d);
            d += step;
        }
        for (; i <= m_iEnd2; i++)
            toSink(i, m_iDepth2);
        for (; i <= end; i++)
            toSink(i, (end - i) * step + 1);
    }
}

void VLPFoam::redraw()
{
    calDepth();
    *m_pImage = s_pImgOrigin->copy();
    if (!m_pTable)
        return;
    procSinkImage();
    if (m_pTable)
        m_pTable->setY(m_rect.top() - m_pTable->getRect().height() + m_iDepth2);
}

void VLPFoam::readDataOK()
{
    redraw();
}

void VLPFoam::gravityAccelChanged()
{
    redraw();
}

void VLPFoam::linkUtensilChanged()
{
    redraw();
}

long VLPFoam::tryToLinkSomeUtensil(VLPUtensil* u)
{
    if (!u || u == this)
        return 0;
    VLPUtensil* old = m_pTable;
    if (old && u != old)
        return 0;
    m_pTable = 0;
    if (u->getType() == UT_TABLE) {
        QRect r = m_rect;
        r.rTop() -= 10;
        if (r.contains(u->getRect().bottomLeft()) && r.contains(u->getRect().bottomRight())) {
            m_pTable = u;
            redraw();
            return 1;
        }
    }
    if (old)
        redraw();
    return 0;
}

void VLPFoam::someUtensilWillBeRemoved(VLPUtensil* u)
{
    if (m_pTable == u) {
        m_pTable = 0;
        redraw();
    }
}

void VLPFoam::loadOriginImages()
{
    if (!s_pImgOrigin) {
        s_pImgOrigin = new QImage;
        loadResImg(*s_pImgOrigin, "foam", 1);
    }
}

VLPFoam::VLPFoam(int x, int y)
    : VLPUtensil(UT_FOAM, x, y)
{
    s_iNum++;
    loadOriginImages();
    m_pTable = 0;
    calDepth();
    redraw();
    mainImageChanged();
}

void VLPFoam::saveDataToStringList(QStringList& list)
{
    VLPUtensil::saveDataToStringList(list);
    addUtensilToStringList(list, m_pTable);
    list.append(QString::number(m_iDepth));
    list.append(QString::number(m_iDepth2));
    list.append(QString::number(m_iStart1));
    list.append(QString::number(m_iEnd1));
    list.append(QString::number(m_iStart2));
    list.append(QString::number(m_iEnd2));
}

void VLPFoam::readDataFromStringList(QStringList& list, int& n)
{
    VLPUtensil::readDataFromStringList(list, n);
    m_pTable = (VLPUtensil*)(long)list[n++].toInt();
    m_iDepth = list[n++].toInt();
    m_iDepth2 = list[n++].toInt();
    m_iStart1 = list[n++].toInt();
    m_iEnd1 = list[n++].toInt();
    m_iStart2 = list[n++].toInt();
    m_iEnd2 = list[n++].toInt();
}
