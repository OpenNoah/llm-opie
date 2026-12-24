#ifndef VLPTEMPCARD_H
#define VLPTEMPCARD_H

/* VLPTempCard: 温度记录卡, draws the curves of all the thermometers on the
 * bench; its buttons 开始, 停止 and 清除 are in the picture (vendor
 * 0x514850..0x516720). 76 bytes. */

#include "vlputensil.h"

class VLPTempCard : public VLPUtensil
{
public:
    enum TEMP_CARD_BUTTON { TCB_NONE = 0, TCB_START, TCB_STOP, TCB_CLEAR }; /* names ours */

    VLPTempCard(int x, int y);
    virtual ~VLPTempCard();

    virtual void timeChanged(long us);
    virtual long hasSelectedPart() { return m_button != TCB_NONE; }
    virtual long selectPart(int x, int y);
    virtual QRect selectedPartRect();
    virtual void endMoveSelectedPart(int dx, int dy);
    virtual void saveDataToStringList(QStringList& list);
    virtual void readDataFromStringList(QStringList& list, int& n);

    int recordTime();
    void setRecordTime(int minutes);
    void start();
    void stop();
    void clear();
    void drawDot(int x, int y, const QColor& c);
    static void loadOriginImages();
    static void freeOriginImages();

    static int     s_iNum;
    static QImage* s_pImgOrigin;

protected:
    long             m_lRecordTime; /* +48 in microseconds */
    long             m_lTime;       /* +52 so far */
    long             m_bRunning;    /* +56 */
    int              m_iLastX;      /* +60 of the curves' end in the picture */
    double           m_dbScale;     /* +64 pixels per microsecond */
    TEMP_CARD_BUTTON m_button;      /* +72 the one that is pressed */
};

#endif /* VLPTEMPCARD_H */
