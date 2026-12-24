#ifndef VLPBALANCE_H
#define VLPBALANCE_H

/* VLPBalance: 托盘天平, a beam balance (vendor 0x4D5700..0x4DCDD0). 200 bytes.
 * The beam has 7 pictures, 1.8 degrees apart; number 3 is level. The objects
 * go on the left pan and the poises on the right one; the floater (游码) and
 * the nut can be moved. */

#include "vlputensil.h"

class VLPBalance : public VLPUtensil
{
public:
    enum { BEAMS = 7, LEVEL = 3 };                      /* names ours */
    enum { PART_NONE = 0, PART_FLOATER, PART_NUT };     /* names ours */

    VLPBalance(int x, int y);
    virtual ~VLPBalance();

    virtual void timeChanged(long ms);
    virtual long hasSelectedPart() { return m_iSelectedPart != PART_NONE; }
    virtual long selectPart(int x, int y);
    virtual QPointArray selectedPartRegion() { return m_partRegion; }
    virtual QRect tryToMoveSelectedPart(int dx, int dy);
    virtual void endMoveSelectedPart(int dx, int dy);
    virtual void someUtensilWillBeRemoved(VLPUtensil* u);
    virtual long tryToLinkSomeUtensil(VLPUtensil* u);
    virtual void linkUtensilChanged();
    virtual void saveDataToStringList(QStringList& list);
    virtual void readDataFromStringList(QStringList& list, int& n);
    virtual void resetLinkPointer(long clear);
    virtual void readDataOK();
    virtual void positionChanged(int dx, int dy);

    void calSway();
    void calOffset();
    void calNutWeight();
    void calFloaterWeight();
    void unionBeam();
    void redraw();
    void removeLink(VLPUtensil* u);
    void resetPartPostion();
    void initData();

    static void loadOriginImages();
    static void freeOriginImages();

    static int         s_iNum;
    static QImage*     s_pImgBase;
    static QImage*     s_pImgDiagraph;                  /* the scale the pointer is on */
    static QImage*     s_pImgSalver;
    static QImage*     s_ppImgBeam[BEAMS];
    static QImage*     s_ppImgNut[BEAMS];
    static QImage*     s_ppImgFloater[BEAMS];
    static QPoint      s_pPntBeam[BEAMS];               /* in the picture */
    static QPoint      s_pPntLeftSalver[BEAMS];
    static QPoint      s_pPntRightSalver[BEAMS];
    static QPoint      s_pPntFloaterLeft[BEAMS];        /* in the beam's picture */
    static QPoint      s_pPntNutLeft[BEAMS];
    static QPointArray s_pFloaterAnglePoints[BEAMS];    /* outlines, rotated */
    static QPointArray s_pNutAnglePoints[BEAMS];
    static int         s_iCenterX;
    static int         s_iDiagraphX;
    static int         s_iBaseX;
    static int         s_iBaseY;

protected:
    QImage            m_imgBeam;            /* +48 beam, floater and nut */
    int               m_iSelectedPart;      /* +52 */
    QPointArray       m_partRegion;         /* +56 */
    QPoint            m_pntFloater;         /* +64 in the beam's picture */
    QPoint            m_pntNut;             /* +72 */
    int               m_iTargetImageNo;     /* +80 where it will come to rest */
    double            m_dbOffset;           /* +88 right less left, in grams */
    int               m_iSway;              /* +96 -1, 1: swinging past the target */
    int               m_iNextImageNo;       /* +100 the end of this swing */
    int               m_iImageNo;           /* +104 */
    double            m_dbNutWeight;        /* +112 */
    double            m_dbFloaterWeight;    /* +120 */
    VLPUtensil*       m_pLink;              /* +128 only saved and loaded */
    QList<VLPUtensil> m_leftList;           /* +132 */
    QList<VLPUtensil> m_rightList;          /* +164 */
};

#endif /* VLPBALANCE_H */
