#ifndef VLPFIREBALLON_H
#define VLPFIREBALLON_H

/* VLPFireBallon: 热气球, a hot-air balloon (vendor 0x510AC0..0x5126B0). 88
 * bytes. */

#include "vlputensil.h"

class VLPFireBallon : public VLPUtensil
{
public:
    VLPFireBallon(int x, int y);
    virtual ~VLPFireBallon();

    virtual void attrChanged();
    virtual void timeChanged(long ms);
    virtual void saveDataToStringList(QStringList& list);
    virtual void readDataFromStringList(QStringList& list, int& n);

    void calOffset();

    /* Inline setters and getters (names ours). */
    void   setWeight(double w) { m_dbWeight = w; }
    void   setVolume(double v) { m_dbVolume = v; }
    void   setDensity(double d) { m_dbDensity = d; }
    double getWeight() const { return m_dbWeight; }
    double getVolume() const { return m_dbVolume; }
    double getDensity() const { return m_dbDensity; }

    static int s_iNum;

protected:
    double m_dbWeight;  /* +48 without the gas, in kg */
    double m_dbVolume;  /* +56 in cubic metres */
    double m_dbDensity; /* +64 of the gas, in kg per cubic metre */
    double m_dbOffset;  /* +72 the weight less the lift */
    double m_dbMove;    /* +80 not yet done, in pixels */
};

#endif /* VLPFIREBALLON_H */
