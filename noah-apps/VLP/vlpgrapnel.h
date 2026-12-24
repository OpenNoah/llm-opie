#ifndef VLPGRAPNEL_H
#define VLPGRAPNEL_H

/* VLPGrapnel: 钩码, a weight with a hook at each end (vendor
 * 0x4F3C20..0x4F5760). 64 bytes. */

#include "vlputensil.h"

class VLPGrapnel : public VLPUtensil
{
public:
    VLPGrapnel(int x, int y);
    virtual ~VLPGrapnel();

    virtual void attrChanged();
    virtual void someUtensilWillBeRemoved(VLPUtensil* u);
    virtual long tryToLinkSomeUtensil(VLPUtensil* u);
    virtual void linkUtensilChanged();
    virtual double weight();
    virtual void saveDataToStringList(QStringList& list);
    virtual void readDataFromStringList(QStringList& list, int& n);
    virtual void resetLinkPointer(long clear);
    virtual void readDataOK();
    virtual void positionChanged(int dx, int dy);

    QPoint topHookPoint();
    double netWeight();
    void setWeight(double w);
    void redraw();
    static void loadOriginImages();
    static void freeOriginImages();

    static int     s_iNum;
    static QImage* s_pImgOrigin;

protected:
    double      m_dbWeight;     /* +48 its own, in grams */
    VLPUtensil* m_pHang;        /* +56 what hangs on it */
};

#endif /* VLPGRAPNEL_H */
