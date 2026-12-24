/* vlpmovingobject.cpp -- VLPMovingObject (vendor 0x50E050..0x510AC0). */

#include "vlpmovingobject.h"
#include <stdlib.h>
#include "nk2pub.h"


/* The bench, in pixels: this much of a wide picture stays on it. */
#ifdef NOAH_HOST_RESIZE
int vlpSceneWidth = 320;         /* VLPCanvasView::resizeEvent */
#define SCENE_WIDTH vlpSceneWidth
#else
#define SCENE_WIDTH 320
#endif
#define KEEP_VISIBLE 8

int VLPMovingObject::s_iNum = 0;

void VLPMovingObject::setRealSpeed(double v)
{
    m_dbRealSpeed = v;
}

void VLPMovingObject::setScreenSpeed(double v)
{
    m_dbScreenSpeed = v;
}

void VLPMovingObject::readDataOK()
{
    attrChanged();
}

void VLPMovingObject::setOriginImage(const QImage& img)
{
    m_imgOrigin = img.copy();
}

/* trans: the points of colour c are not painted. */
void VLPMovingObject::setTransBgColor(long trans, const QColor& c)
{
    m_bTrans = trans;
    m_colorBg = c;
}

void VLPMovingObject::attrChanged()
{
    *m_pImage = m_imgOrigin.copy();
    if (m_bTrans)
        transResImg(*m_pImage, m_colorBg, 0);
    mainImageChanged();
    VLPUtensil::attrChanged();
}

VLPMovingObject::~VLPMovingObject()
{
    s_iNum--;
}

void VLPMovingObject::timeChanged(long ms)
{
    int x = m_rect.left() + (int)(PIXELS_PER_CM * m_dbScreenSpeed * ms / TIME_UNIT);
    int w = m_rect.width();
    int min = KEEP_VISIBLE - w;
    int max = SCENE_WIDTH - KEEP_VISIBLE;
    if (w < KEEP_VISIBLE) {
        max = SCENE_WIDTH - w;
        min = 0;
    }
    if (x > max)
        x = max;
    else if (x < min)
        x = min;
    if (x != m_rect.left())
        setX(x);
}

void VLPMovingObject::saveDataToImageList(QValueList<QImage>& list)
{
    list.append(m_imgOrigin);
}

void VLPMovingObject::readDataFromImageList(QValueList<QImage>& list, int& n)
{
    m_imgOrigin = list[n++].copy();
}

VLPMovingObject::VLPMovingObject(int x, int y)
    : VLPUtensil(UT_MOVING_OBJECT, x, y)
{
    s_iNum++;
    m_dbRealSpeed = 0;
    m_dbScreenSpeed = 0;
    m_bTrans = 1;
    m_colorBg = Qt::white;
    loadResImg(m_imgOrigin, "mov_obj", 0);
    attrChanged();
}

void VLPMovingObject::saveDataToStringList(QStringList& list)
{
    VLPUtensil::saveDataToStringList(list);
    list.append(QString::number(m_dbRealSpeed));
    list.append(QString::number(m_dbScreenSpeed));
    list.append(QString::number(m_bTrans));
    list.append(QString::number(m_colorBg.rgb() & 0xffffff));
}

void VLPMovingObject::readDataFromStringList(QStringList& list, int& n)
{
    VLPUtensil::readDataFromStringList(list, n);
    m_dbRealSpeed = list[n++].toDouble();
    m_dbScreenSpeed = list[n++].toDouble();
    m_bTrans = list[n++].toInt();
    m_colorBg = QColor(list[n++].toInt());
}
