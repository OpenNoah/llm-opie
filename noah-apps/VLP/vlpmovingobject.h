#ifndef VLPMOVINGOBJECT_H
#define VLPMOVINGOBJECT_H

/* VLPMovingObject: 运动物体, a picture that crosses the bench at a constant
 * speed (vendor 0x50E050..0x510AC0). 84 bytes. */

#include "vlputensil.h"

class VLPMovingObject : public VLPUtensil
{
public:
    VLPMovingObject(int x, int y);
    virtual ~VLPMovingObject();

    virtual void attrChanged();
    virtual void timeChanged(long ms);
    virtual void saveDataToStringList(QStringList& list);
    virtual void readDataFromStringList(QStringList& list, int& n);
    virtual void saveDataToImageList(QValueList<QImage>& list);
    virtual void readDataFromImageList(QValueList<QImage>& list, int& n);
    virtual void readDataOK();

    void setRealSpeed(double v);
    void setScreenSpeed(double v);
    void setOriginImage(const QImage& img);
    void setTransBgColor(long trans, const QColor& c);

    /* Inline getters (names ours). */
    double getRealSpeed() const { return m_dbRealSpeed; }
    double getScreenSpeed() const { return m_dbScreenSpeed; }
    long   isTrans() const { return m_bTrans; }
    QColor getBgColor() const { return m_colorBg; }
    QImage getOriginImage() const { return m_imgOrigin; }

    static int s_iNum;

protected:
    QImage m_imgOrigin;     /* +48 */
    double m_dbRealSpeed;   /* +56 only shown */
    double m_dbScreenSpeed; /* +64 in cm per second */
    long   m_bTrans;        /* +72 */
    QColor m_colorBg;       /* +76 */
};

#ifdef NOAH_HOST_RESIZE
extern int vlpSceneWidth;
#endif

#endif /* VLPMOVINGOBJECT_H */
