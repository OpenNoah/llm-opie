#ifndef VLPTHERMOMETER_H
#define VLPTHERMOMETER_H

/* VLPThermometer: 温度计, a thermometer (vendor 0x4E05B0..0x4E4360). 136
 * bytes. The reading is written beside it, each one in a colour of its own. */

#include "vlpbeaker.h"
#include <qfont.h>

class VLPThermometer : public VLPUtensil
{
public:
    enum { COLORS = 10 };       /* name ours */

    VLPThermometer(int x, int y);
    virtual ~VLPThermometer();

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

    void vesselLiquidChanged(VLPBeaker* b);
    double prevValue();
    void freeTextColor();
    void mallocTextColor();
    long canLinkBeaker(VLPBeaker* b);
    void selectOneCanLink();
    void removeOneCanLink(VLPBeaker* b);
    void addOneCanLink(VLPBeaker* b);
    void calRect();
    void redraw();
    static void loadOriginImages();
    static void freeOriginImages();

    /* Inline getters (names ours). */
    double getValue() const { return m_dbValue; }
    QColor getTextColor() const { return m_colorText; }

    static int     s_iNum;
    static QImage* s_pImgBase;
    static long    s_bColorUsed[COLORS];

protected:
    double           m_dbValue;     /* +48 what it shows */
    double           m_dbTarget;    /* +56 the temperature where its bulb is */
    double           m_dbPrevValue; /* +64 at the last prevValue() */
    QFont            m_font;        /* +72 */
    QSize            m_size;        /* +76 of the picture with the text */
    QColor           m_colorText;   /* +84 */
    int              m_iBaseX;      /* +92 the thermometer in the picture */
    int              m_iBaseY;      /* +96 */
    QList<VLPBeaker> m_beakerList;  /* +100 the beakers whose liquid the bulb is in (ids while loading) */
    VLPBeaker*       m_pBeaker;     /* +132 the highest of them */
};

#endif /* VLPTHERMOMETER_H */
