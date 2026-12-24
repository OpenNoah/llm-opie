#ifndef VLPBEAKER_H
#define VLPBEAKER_H

/* VLPBeaker: 烧杯, a beaker; its liquid may be heated till it boils (vendor
 * 0x4F5850..0x4F6E60). 168 bytes. */

#include "vlpvessel.h"
#include "vlpbuble.h"

class VLPBeaker : public VLPVessel
{
public:
    VLPBeaker(int x, int y);
    virtual ~VLPBeaker();

    virtual void timeChanged(long ms);
    virtual void someUtensilWillBeRemoved(VLPUtensil* u);
    virtual long tryToLinkSomeUtensil(VLPUtensil* u);
    virtual void liquidChanged();
    virtual void saveDataToStringList(QStringList& list);
    virtual void readDataFromStringList(QStringList& list, int& n);
    virtual QRect fullLiquidRect();
    virtual QImage* uprightImage() { return s_pImgUpright; }
    virtual QImage* slantImage() { return s_pImgSlant; }
    virtual double maxVolume();
    virtual QPoint dumpPoint();
    virtual void drawBuble(QPainter& p);
    virtual double emptyWeight();

    static void loadOriginImages();
    static void freeOriginImages();

    static int     s_iNum;
    static QImage* s_pImgUpright;
    static QImage* s_pImgSlant;

protected:
    VLPBuble* m_pBuble;         /* +160 */
};

#endif /* VLPBEAKER_H */
