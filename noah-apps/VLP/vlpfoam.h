#ifndef VLPFOAM_H
#define VLPFOAM_H

/* VLPFoam: 海绵, a foam that gives way under a table, or anything else with a
 * weight (vendor 0x51F2D0..0x521A10). 76 bytes. */

#include "vlputensil.h"

class VLPFoam : public VLPUtensil
{
public:
    VLPFoam(int x, int y);
    virtual ~VLPFoam();

    virtual void gravityAccelChanged();
    virtual void someUtensilWillBeRemoved(VLPUtensil* u);
    virtual long tryToLinkSomeUtensil(VLPUtensil* u);
    virtual void linkUtensilChanged();
    virtual void saveDataToStringList(QStringList& list);
    virtual void readDataFromStringList(QStringList& list, int& n);
    virtual void resetLinkPointer(long clear);
    virtual void readDataOK();
    virtual void positionChanged(int dx, int dy);

    void calDepth();
    void toSink(int x, int depth);
    void procSinkImage();
    void redraw();
    static void loadOriginImages();
    static void freeOriginImages();

    static int     s_iNum;
    static QImage* s_pImgOrigin;

protected:
    VLPUtensil* m_pTable;   /* +48 what stands on it */
    int         m_iDepth;   /* +52 how far that sinks in, in pixels */
    int         m_iDepth2;  /* +56 the same */
    int         m_iStart1;  /* +60 the dents, in the picture: under the first foot */
    int         m_iEnd1;    /* +64 */
    int         m_iStart2;  /* +68 under the second one */
    int         m_iEnd2;    /* +72 */
};

#endif /* VLPFOAM_H */
