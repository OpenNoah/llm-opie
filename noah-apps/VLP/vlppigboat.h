#ifndef VLPPIGBOAT_H
#define VLPPIGBOAT_H

/* VLPPigboat: 潜艇, a submarine in a pool; it sinks or rises by the water in
 * its tanks (vendor 0x5126B0..0x514850). 72 bytes. */

#include "vlputensil.h"

class VLPPigboat : public VLPUtensil
{
public:
    VLPPigboat(int x, int y);
    virtual ~VLPPigboat();

    virtual void timeChanged(long ms);
    virtual long hasSelectedPart() { return m_bSelected; }
    virtual long selectPart(int x, int y);
    virtual QRect selectedPartRect();
    virtual QRect tryToMoveSelectedPart(int dx, int dy);
    virtual void endMoveSelectedPart(int dx, int dy);
    virtual void saveDataToStringList(QStringList& list);
    virtual void readDataFromStringList(QStringList& list, int& n);

    void setWaterCapability(int n);
    void redraw();
    static void loadOriginImages();
    static void freeOriginImages();

    int getWaterCapability() const { return m_iWaterCapability; }   /* name ours */

    static int     s_iNum;
    static QImage* s_pImgBase;
    static QImage* s_pImgBoat;

protected:
    int    m_iWaterCapability;  /* +48 */
    int    m_iBoatX;            /* +52 in the pool's picture */
    int    m_iBoatY;            /* +56 */
    long   m_bSelected;         /* +60 the boat */
    double m_dbMove;            /* +64 not yet done, in pixels */
};

#endif /* VLPPIGBOAT_H */
