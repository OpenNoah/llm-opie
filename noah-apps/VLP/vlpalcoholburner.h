#ifndef VLPALCOHOLBURNER_H
#define VLPALCOHOLBURNER_H

/* VLPAlcoholBurner: 酒精灯, a spirit burner with its cover on or burning
 * (vendor 0x4F78F0..0x507420). 72 bytes. */

#include "vlputensil.h"

class QPainter;

class VLPAlcoholBurner : public VLPUtensil
{
public:
    VLPAlcoholBurner(int x, int y);
    virtual ~VLPAlcoholBurner();

    virtual void timeChanged(long ms);
    virtual void someUtensilWillBeRemoved(VLPUtensil* u);
    virtual long tryToLinkSomeUtensil(VLPUtensil* u);
    virtual QRect baseRect();
    virtual long containsPoint(int x, int y);
    virtual void saveDataToStringList(QStringList& list);
    virtual void readDataFromStringList(QStringList& list, int& n);
    virtual void resetLinkPointer(long clear);
    virtual void readDataOK();
    virtual void positionChanged(int dx, int dy);

    void setBurning(bool b);
    void resetBurningLink();
    void redraw();
    void drawFlame(const QRect& rect, int c1, int c2, int c3, int back, QPainter* p, double k, int type);
    void drawFlameLine(QPainter* p, const QPointArray& a, int n, int c1, int c2);
    static void loadOriginImages();
    static void freeOriginImages();

    /* Inline getters (names ours). */
    long        isBurning() const { return m_bBurning; }
    VLPUtensil* getHeated() const { return m_pHeated; }

    static int     s_iNum;
    static QImage* s_pImgBase;
    static QImage* s_pImgCover;

protected:
    QImage      m_imgFlame;     /* +48 */
    long        m_bBurning;     /* +52 */
    int         m_iFlameWidth;  /* +56 */
    int         m_iFlameHeight; /* +60 */
    int         m_iFlameType;   /* +64 of drawFlame(): 0 something is above, 1 not */
    VLPUtensil* m_pHeated;      /* +68 what stands above the flame */
};

#endif /* VLPALCOHOLBURNER_H */
