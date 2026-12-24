#ifndef VLPSTONE_H
#define VLPSTONE_H

/* VLPStone: 石块, a stone (vendor 0x50C8E0..0x50E050). 64 bytes. */

#include "vlputensil.h"

extern const double STONE_DENSITY;     /* grams per cubic cm */

class VLPStone : public VLPUtensil
{
public:
    VLPStone(int x, int y);
    virtual ~VLPStone();

    virtual void attrChanged();
    virtual double weight() { return m_dbWeight; }
    virtual double volume() { return m_dbVolume; }
    virtual void saveDataToStringList(QStringList& list);
    virtual void readDataFromStringList(QStringList& list, int& n);

    void setWeight(double w);
    void setVolume(double v);
    static void loadOriginImages();
    static void freeOriginImages();

    static int     s_iNum;
    static QImage* s_pImgOrigin;

protected:
    double m_dbWeight;  /* +48 in grams */
    double m_dbVolume;  /* +56 in cubic cm */
};

#endif /* VLPSTONE_H */
