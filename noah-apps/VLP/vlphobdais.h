#ifndef VLPHOBDAIS_H
#define VLPHOBDAIS_H

/* VLPHobDais: 铁架台, an iron stand with a clamp (铁夹) and a ring (铁圈)
 * that move up and down (vendor 0x507420..0x50AA40). 88 bytes. */

#include "vlputensil.h"

class VLPHobDais : public VLPUtensil
{
public:
    enum HOB_DAIS_PART { HDP_NONE = 0, HDP_TIE_JIA, HDP_TIE_QUAN };     /* names ours */

    VLPHobDais(int x, int y);
    virtual ~VLPHobDais();

    virtual long hasSelectedPart() { return m_part != HDP_NONE; }
    virtual long selectPart(int x, int y);
    virtual QRect selectedPartRect();
    virtual QRect tryToMoveSelectedPart(int dx, int dy);
    virtual void endMoveSelectedPart(int dx, int dy);
    virtual void someUtensilWillBeRemoved(VLPUtensil* u);
    virtual long tryToLinkSomeUtensil(VLPUtensil* u);
    virtual void saveDataToStringList(QStringList& list);
    virtual void readDataFromStringList(QStringList& list, int& n);
    virtual void resetLinkPointer(long clear);
    virtual void readDataOK();
    virtual void positionChanged(int dx, int dy);

    void setTieJia(bool b);
    void setTieQuan(bool b);
    QRect burningBottomRect();
    void redraw();
    static void loadOriginImages();
    static void freeOriginImages();

    /* Inline getters (names ours). */
    long        hasTieJia() const { return m_bTieJia; }
    long        hasTieQuan() const { return m_bTieQuan; }
    VLPUtensil* getVessel() const { return m_pVessel; }

    static int     s_iNum;
    static QImage* s_pImgBase;
    static QImage* s_pImgTieJia;
    static QImage* s_pImgTieQuan;

protected:
    long          m_bTieJia;    /* +48 */
    long          m_bTieQuan;   /* +52 */
    int           m_iTieJiaX;   /* +56 */
    int           m_iTieJiaY;   /* +60 */
    int           m_iTieQuanX;  /* +64 */
    int           m_iTieQuanY;  /* +68 */
    HOB_DAIS_PART m_part;       /* +72 the selected one */
    VLPUtensil*   m_pBurner;    /* +76 on the foot */
    VLPUtensil*   m_pVessel;    /* +80 on the ring */
    VLPUtensil*   m_pClamped;   /* +84 in the clamp; never set */
};

#endif /* VLPHOBDAIS_H */
