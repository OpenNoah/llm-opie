#ifndef VLPWOOD_H
#define VLPWOOD_H

/* VLPWood: 木块, a square block of wood (vendor 0x50AA40..0x50C8E0). 72
 * bytes. */

#include "vlputensil.h"

extern const double WOOD_DENSITY;      /* grams per cubic cm */

class VLPWood : public VLPUtensil
{
public:
    VLPWood(int x, int y);
    virtual ~VLPWood();

    virtual void attrChanged();
    virtual double weight() { return m_dbWeight; }
    virtual double volume();
    virtual void saveDataToStringList(QStringList& list);
    virtual void readDataFromStringList(QStringList& list, int& n);
    virtual void readDataOK();

    void setWeight(double w);
    void setHeight(double h);
    void setArea(double a);
    void calWeight();
    static void loadOriginImages();
    static void freeOriginImages();

    /* Inline getters (names ours). */
    double getHeight() const { return m_dbHeight; }
    double getArea() const { return m_dbArea; }

    static int     s_iNum;
    static QImage* s_pImgOrigin;

protected:
    double m_dbWeight;  /* +48 in grams */
    double m_dbHeight;  /* +56 in cm */
    double m_dbArea;    /* +64 of its base, in square cm */
};

#endif /* VLPWOOD_H */
