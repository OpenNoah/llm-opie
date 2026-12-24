#ifndef VLPMERCURYBARO_H
#define VLPMERCURYBARO_H

/* VLPMercuryBaro: 水银气压计, a mercury barometer (vendor
 * 0x4E4360..0x4E5260). 48 bytes. */

#include "vlputensil.h"

class VLPMercuryBaro : public VLPUtensil
{
public:
    VLPMercuryBaro(int x, int y);
    virtual ~VLPMercuryBaro();

    virtual void atmPressureChanged();
    virtual void saveDataToStringList(QStringList& list);
    virtual void readDataFromStringList(QStringList& list, int& n);

    static void loadOriginImages();
    static void freeOriginImages();

    static int     s_iNum;
    static QImage* s_pImgBase;
    static QImage* s_pImgLine;
};

#endif /* VLPMERCURYBARO_H */
