#ifndef VLPPICTURE_H
#define VLPPICTURE_H

/* VLPPicture: 图片, a picture of the user's (vendor 0x519B70..0x51B930). 64
 * bytes. */

#include "vlputensil.h"

class VLPPicture : public VLPUtensil
{
public:
    VLPPicture(int x, int y);
    virtual ~VLPPicture();

    virtual void attrChanged();
    virtual void saveDataToStringList(QStringList& list);
    virtual void readDataFromStringList(QStringList& list, int& n);
    virtual void saveDataToImageList(QValueList<QImage>& list);
    virtual void readDataFromImageList(QValueList<QImage>& list, int& n);
    virtual void readDataOK();

    void setOriginImage(const QImage& img);
    void setTransBgColor(long trans, const QColor& c);

    /* Inline getters (names ours). */
    long   isTrans() const { return m_bTrans; }
    QColor getBgColor() const { return m_colorBg; }
    QImage getOriginImage() const { return m_imgOrigin; }

    static int s_iNum;

protected:
    QImage m_imgOrigin;     /* +48 */
    long   m_bTrans;        /* +52 */
    QColor m_colorBg;       /* +56 */
};

#endif /* VLPPICTURE_H */
