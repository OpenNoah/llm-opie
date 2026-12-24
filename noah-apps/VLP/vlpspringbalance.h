#ifndef VLPSPRINGBALANCE_H
#define VLPSPRINGBALANCE_H

/* VLPSpringBalance: 弹簧秤, a spring balance of 5 N (vendor
 * 0x4DCF28..0x4DF85C). 104 bytes. */

#include "vlputensil.h"

class VLPSpringBalance : public VLPUtensil
{
public:
    VLPSpringBalance(int x, int y);
    virtual ~VLPSpringBalance();

    virtual void gravityAccelChanged();
    virtual void timeChanged(long ms);
    virtual void someUtensilWillBeRemoved(VLPUtensil* u);
    virtual long tryToLinkSomeUtensil(VLPUtensil* u);
    virtual void linkUtensilChanged();
    virtual QRect baseRect();
    virtual long containsPoint(int x, int y);
    virtual void saveDataToStringList(QStringList& list);
    virtual void readDataFromStringList(QStringList& list, int& n);
    virtual void resetLinkPointer(long clear);
    virtual void readDataOK();
    virtual void positionChanged(int dx, int dy);

    void redraw();
    void calNewton();
    void setCurrentPull(double pull);
    double currentPull();       /* nobody calls it; name ours */
    static void loadOriginImages();
    static void freeOriginImages();

    static int     s_iNum;
    static QImage* s_pImgBase;
    static QImage* s_pImgHook;

protected:
    /* The pointer jumps to the target, to a place past (or short of) it and
     * back, a step at each timeChanged(). */
    enum STEP { STEP_START = 0, STEP_TARGET, STEP_SWING, STEP_END };  /* names ours */

    double      m_dbNewton;     /* +48 the pull */
    VLPUtensil* m_pHang;        /* +56 what hangs on the hook */
    QPoint      m_pntHook;      /* +60 the hook's picture */
    double      m_dbTargetPos;  /* +72 positions of the pointer, 10 pixels per N */
    double      m_dbSwingPos;   /* +80 */
    double      m_dbCurrentPos; /* +88 */
    int         m_iStep;        /* +96 */
};

#endif /* VLPSPRINGBALANCE_H */
