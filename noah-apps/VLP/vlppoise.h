#ifndef VLPPOISE_H
#define VLPPOISE_H

/* VLPPoise: 砝码, a weight out of a box; it is out of sight while it is in it
 * (vendor 0x51DCC0..0x51F2D0). 56 bytes. */

#include "vlputensil.h"

class VLPPoiseBox;

/* The enumerators' names are ours: grams. */
enum E_POISE_TYPE
{
    EPT_5 = 0,
    EPT_10,
    EPT_20,
    EPT_50,
    EPT_100,
    EPT_COUNT
};

class VLPPoise : public VLPUtensil
{
public:
    VLPPoise(VLPPoiseBox* box, int x, int y);
    VLPPoise(E_POISE_TYPE type, VLPPoiseBox* box, int x, int y);     /* nobody calls it */
    virtual ~VLPPoise();

    virtual void setVisible(long b);
    virtual void beLinkedByFirstUtensil(VLPUtensil* u);
    virtual double weight();
    virtual void saveDataToStringList(QStringList& list);
    virtual void readDataFromStringList(QStringList& list, int& n);
    virtual void resetLinkPointer(long clear);

    void init();
    void setPoiseType(E_POISE_TYPE type);
    static void loadOriginImages();
    static void freeOriginImages();

    VLPPoiseBox* getBox() const { return m_pBox; }  /* name ours */

    static int     s_iNum;
    static QImage* s_ppImgPoise[EPT_COUNT];

protected:
    VLPPoiseBox* m_pBox;    /* +48 */
    E_POISE_TYPE m_type;    /* +52 */
};

#endif /* VLPPOISE_H */
