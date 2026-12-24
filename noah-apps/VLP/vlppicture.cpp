/* vlppicture.cpp -- VLPPicture (vendor 0x519B70..0x51B930). */

#include "vlppicture.h"
#include <stdlib.h>
#include "nk2pub.h"


int VLPPicture::s_iNum = 0;

void VLPPicture::readDataOK()
{
    attrChanged();
}

void VLPPicture::setOriginImage(const QImage& img)
{
    m_imgOrigin = img.copy();
}

/* trans: the points of colour c are not painted. */
void VLPPicture::setTransBgColor(long trans, const QColor& c)
{
    m_bTrans = trans;
    m_colorBg = c;
}

void VLPPicture::attrChanged()
{
    *m_pImage = m_imgOrigin.copy();
    if (m_bTrans)
        transResImg(*m_pImage, m_colorBg, 0);
    mainImageChanged();
    VLPUtensil::attrChanged();
}

VLPPicture::~VLPPicture()
{
    s_iNum--;
}

void VLPPicture::saveDataToImageList(QValueList<QImage>& list)
{
    list.append(m_imgOrigin);
}

void VLPPicture::readDataFromImageList(QValueList<QImage>& list, int& n)
{
    m_imgOrigin = list[n++].copy();
}

VLPPicture::VLPPicture(int x, int y)
    : VLPUtensil(UT_PICTURE, x, y)
{
    s_iNum++;
    m_bTrans = 0;
    m_colorBg = Qt::white;
    loadResImg(m_imgOrigin, "pic_obj", 0);
    attrChanged();
}

void VLPPicture::saveDataToStringList(QStringList& list)
{
    VLPUtensil::saveDataToStringList(list);
    list.append(QString::number(m_bTrans));
    list.append(QString::number(m_colorBg.rgb() & 0xffffff));
}

void VLPPicture::readDataFromStringList(QStringList& list, int& n)
{
    VLPUtensil::readDataFromStringList(list, n);
    m_bTrans = list[n++].toInt();
    m_colorBg = QColor(list[n++].toInt());
}
