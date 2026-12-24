#ifndef VLPLEVER_H
#define VLPLEVER_H

/* VLPLever: 杠杆, a lever with five holes on each side for grapnels (vendor
 * 0x4EB700..0x4EE300). 104 bytes. */

#include "vlputensil.h"

class VLPLever : public VLPUtensil
{
public:
    enum { LEVERS = 5, HOOKS = 5, LEVEL = 2 };  /* names ours */

    VLPLever(int x, int y);
    virtual ~VLPLever();

    virtual void timeChanged(long ms);
    virtual void someUtensilWillBeRemoved(VLPUtensil* u);
    virtual long tryToLinkSomeUtensil(VLPUtensil* u);
    virtual void linkUtensilChanged();
    virtual void saveDataToStringList(QStringList& list);
    virtual void readDataFromStringList(QStringList& list, int& n);
    virtual void resetLinkPointer(long clear);
    virtual void readDataOK();
    virtual void positionChanged(int dx, int dy);

    void calOffset();
    void removeLink(VLPUtensil* u);
    void redraw();
    static void loadOriginImages();
    static void freeOriginImages();

    static int     s_iNum;
    static QImage* s_pImgBase;
    static QImage* s_ppImgLever[LEVERS];                /* the last ones: right side down */
    static QPoint  s_leftHookPoints[LEVERS][HOOKS];     /* from the middle outwards, in the lever's picture */
    static QPoint  s_rightHookPoints[LEVERS][HOOKS];

protected:
    int         m_iLeverX;              /* +48 the lever in the picture */
    int         m_iLeverY;              /* +52 */
    int         m_iOffset;              /* +56 the right moment less the left one */
    int         m_iImageNo;             /* +60 of the lever */
    VLPUtensil* m_pLeft[HOOKS];         /* +64 */
    VLPUtensil* m_pRight[HOOKS];        /* +84 */
};

#endif /* VLPLEVER_H */
