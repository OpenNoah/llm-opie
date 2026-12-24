#ifndef VLPSTOPWATCH_H
#define VLPSTOPWATCH_H

/* VLPStopwatch: 停表, a stopwatch: a hand of 30 s and one of 15 min (vendor
 * 0x4E97A0..0x4EB700). 64 bytes. Its two buttons are its selectable parts. */

#include "vlputensil.h"

class VLPStopwatch : public VLPUtensil
{
public:
    /* Names ours. */
    enum STOPWATCH_PART { SP_NONE = 0, SP_START, SP_RESET };
    enum STOPWATCH_STATUS { SS_STOPPED = 0, SS_RUNNING };

    VLPStopwatch(int x, int y);
    virtual ~VLPStopwatch();

    virtual void timeChanged(long ms);
    virtual long hasSelectedPart() { return m_part != SP_NONE; }
    virtual long selectPart(int x, int y);
    virtual void endMoveSelectedPart(int dx, int dy);
    virtual void saveDataToStringList(QStringList& list);
    virtual void readDataFromStringList(QStringList& list, int& n);

    void startOrStop();
    void redraw();
    void reset();
    static void loadOriginImages();
    static void freeOriginImages();

    static int         s_iNum;
    static QImage*     s_pImgBase;
    static QPointArray s_pntArrayBig;       /* where the hands may point */
    static QPointArray s_pntArrayBig2;
    static QPointArray s_pntArraySmall;

protected:
    STOPWATCH_PART   m_part;    /* +48 */
    STOPWATCH_STATUS m_status;  /* +52 */
    long             m_lTime;   /* +56 in TIME_UNITs of a second */
    long             m_lShown;  /* +60 */
};

#endif /* VLPSTOPWATCH_H */
