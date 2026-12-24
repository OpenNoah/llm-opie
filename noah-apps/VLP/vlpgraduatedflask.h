#ifndef VLPGRADUATEDFLASK_H
#define VLPGRADUATEDFLASK_H

/* VLPGraduatedFlask: 量筒, a measuring cylinder (vendor 0x4DF940..0x4E05B0). */

#include "vlpvessel.h"

class VLPGraduatedFlask : public VLPVessel
{
public:
    VLPGraduatedFlask(int x, int y);
    virtual ~VLPGraduatedFlask();

    virtual void saveDataToStringList(QStringList& list);
    virtual void readDataFromStringList(QStringList& list, int& n);
    virtual QRect fullLiquidRect();
    virtual QImage* uprightImage() { return s_pImgUpright; }
    virtual QImage* slantImage() { return s_pImgSlant; }
    virtual double maxVolume();
    virtual QPoint dumpPoint();

    static void loadOriginImages();
    static void freeOriginImages();

    static int     s_iNum;
    static QImage* s_pImgUpright;
    static QImage* s_pImgSlant;
};

#endif /* VLPGRADUATEDFLASK_H */
