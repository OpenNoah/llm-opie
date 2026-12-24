#ifndef VLPPOISEBOX_H
#define VLPPOISEBOX_H

/* VLPPoiseBox: 砝码盒, a box with six weights (vendor 0x51B930..0x51DCC0).
 * 104 bytes. */

#include "vlputensil.h"

class VLPPoise;

class VLPPoiseBox : public VLPUtensil
{
public:
    enum { POISES = 6 };        /* name ours */

    VLPPoiseBox(int x, int y);
    virtual ~VLPPoiseBox();

    virtual long hasSelectedPart() { return m_iSelected >= 0; }
    virtual long selectPart(int x, int y);
    virtual void saveDataToStringList(QStringList& list);
    virtual void readDataFromStringList(QStringList& list, int& n);
    virtual void resetLinkPointer(long clear);
    virtual void readDataOK();

    VLPPoise* selectedPoise();
    void takeInPoise(VLPPoise* p);
    void takeOutPoise(VLPPoise* p);
    void removeLinkPoises();
    void setLinkPoise(int i, VLPPoise* p);
    void redraw();
    static void loadOriginImages();
    static void freeOriginImages();

    static int     s_iNum;
    static QImage* s_pImgBase;
    static QImage* s_ppImgPoise[POISES];

protected:
    VLPUtensil* m_pLink;            /* +48 never set */
    VLPPoise*   m_pPoise[POISES];   /* +52 */
    long        m_bIn[POISES];      /* +76 it is in the box */
    int         m_iSelected;        /* +100 or -1 */
};

#endif /* VLPPOISEBOX_H */
