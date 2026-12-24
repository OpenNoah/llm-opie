#ifndef VLPOVERFLOWCUP_H
#define VLPOVERFLOWCUP_H

/* VLPOverflowCup: 溢水杯, a cup with a spout; always upright (vendor
 * 0x4F6E60..0x4F78F0). */

#include "vlpvessel.h"

class VLPOverflowCup : public VLPVessel
{
public:
    VLPOverflowCup(int x, int y);
    virtual ~VLPOverflowCup();

    virtual void saveDataToStringList(QStringList& list);
    virtual void readDataFromStringList(QStringList& list, int& n);
    virtual QRect fullLiquidRect();
    virtual QImage* uprightImage() { return s_pImgUpright; }
    virtual double maxVolume();
    virtual QPoint dumpPoint();
    virtual double dumpMinVolume();

    static void loadOriginImages();
    static void freeOriginImages();

    static int     s_iNum;
    static QImage* s_pImgUpright;
};

#endif /* VLPOVERFLOWCUP_H */
