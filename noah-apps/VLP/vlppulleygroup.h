#ifndef VLPPULLEYGROUP_H
#define VLPPULLEYGROUP_H

/* VLPPulleyGroup: 滑轮组, a fixed pulley, a movable one or a group of both,
 * with a load and a hand on the rope's end (vendor 0x4EE300..0x4F39C0). 248
 * bytes. */

#include "vlputensil.h"
#include <qfont.h>

/* The enumerators' names are ours. */
enum PULLEY_GROUP_TYPE
{
    PGT_IMMOBILE = 1,           /* one fixed pulley */
    PGT_MOBILE,                 /* one movable pulley */
    PGT_GROUP                   /* 3 */
};

enum PULLEY_HEAVY_TYPE
{
    PHT_NONE = 0,
    PHT_WOOD_BOX,
    PHT_IRON_BOX,
    PHT_WATER_BARREL,           /* 3 */
    PHT_COUNT
};

/* Where the rope of a group may touch the pulleys: `DING` the fixed block,
 * `DONG` the movable one; the hooks, and the sides of the (outer and inner)
 * wheels. A rope is the list of the points it goes along. */
enum GROUP_ROPE_DOT_TYPE
{
    GRD_NONE = 0,
    GRD_DING_HOOK,
    GRD_DING_LEFT,
    GRD_DING_RIGHT,
    GRD_DING2_LEFT,
    GRD_DING2_RIGHT,            /* 5 */
    GRD_DONG_HOOK,
    GRD_DONG_LEFT,
    GRD_DONG_RIGHT,
    GRD_DONG2_LEFT,
    GRD_DONG2_RIGHT             /* 10 */
};

class VLPPulleyGroup : public VLPUtensil
{
public:
    enum { ROPE_DOTS = 11 };    /* name ours */

    VLPPulleyGroup(int x, int y);
    virtual ~VLPPulleyGroup();

    virtual void gravityAccelChanged();
    virtual void attrChanged();
    virtual long hasSelectedPart() { return m_bSelected; }
    virtual long selectPart(int x, int y);
    virtual QRect selectedPartRect();
    virtual QRect tryToMoveSelectedPart(int dx, int dy);
    virtual void endMoveSelectedPart(int dx, int dy);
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

    void setPulleyType(PULLEY_GROUP_TYPE type);
    void setHeavyType(PULLEY_HEAVY_TYPE type);
    void setMachineEfficiency(double percent);
    void setShowLinePull(long show);
    void setImmobilePulleyNum(int n);
    void setMobilePulleyNum(int n);
    void setRopeDots(GROUP_ROPE_DOT_TYPE* dots, int num, long keep);
    void getRopeDots(GROUP_ROPE_DOT_TYPE** dots, int num);
    static QPoint getRopeDotsPoint(const QPoint& ding, const QPoint& dong, int dingNum, int dongNum,
                                   GROUP_ROPE_DOT_TYPE dot);
    void calLinePull();
    void redraw();
    void redrawImmobile();
    void redrawMobile();
    void redrawGroup();
    static void loadOriginImages();
    static void freeOriginImages();

    /* Inline getters (names ours). */
    PULLEY_GROUP_TYPE getPulleyType() const { return m_type; }
    PULLEY_HEAVY_TYPE getHeavyType() const { return m_heavy; }
    double getMachineEfficiency() const { return m_dbEfficiency; }
    long   isShowLinePull() const { return m_bShowPull; }
    int    getImmobilePulleyNum() const { return m_iImmobileNum; }
    int    getMobilePulleyNum() const { return m_iMobileNum; }

    static int     s_iNum;
    static QImage* s_pImgWoodBox;
    static QImage* s_pImgIronBox;
    static QImage* s_pImgWaterBarrel;
    static QImage* s_pImgDing0;
    static QImage* s_pImgDing1;
    static QImage* s_pImgDing2;
    static QImage* s_pImgDong0;
    static QImage* s_pImgDong1;
    static QImage* s_pImgDong2;
    static QImage* s_pImgHook;
    static QImage* s_pImgCeiling;

protected:
    PULLEY_GROUP_TYPE   m_type;         /* +48 */
    PULLEY_HEAVY_TYPE   m_heavy;        /* +52 */
    double              m_dbEfficiency; /* +56 in percent */
    long                m_bShowPull;    /* +64 write the pull beside it */
    double              m_dbRopeLength; /* +72 of the hand's end, in 100 (group: 200) pixels */
    double              m_dbRopeAngle;  /* +80 of the hand's end from the vertical (group) */
    int                 m_iImmobileNum; /* +88 fixed pulleys, 1 or 2 */
    int                 m_iMobileNum;   /* +92 movable ones */
    GROUP_ROPE_DOT_TYPE m_dots[ROPE_DOTS];  /* +96 */
    VLPUtensil*         m_pHang;        /* +140 the grapnel on the hook */
    int                 m_iDistance;    /* +144 between the blocks */
    int                 m_iHandX;       /* +148 -1: not known yet */
    QFont               m_font;         /* +152 */
    QRect               m_rectBase;     /* +156 without the hand and the load */
    QRect               m_rectHand;     /* +172 */
    long                m_bSelected;    /* +188 the hand is selected */
    QPoint              m_pntDing;      /* +192 the fixed block in the picture */
    QPoint              m_pntRope;      /* +200 where the hand's end leaves the pulley */
    QPoint              m_pntDong;      /* +208 the movable block */
    QPoint              m_pntHook;      /* +216 */
    int                 m_iDirX;        /* +224 of the hand's end: 1 right, -1 left */
    int                 m_iDirY;        /* +228 1 down, -1 up */
    int                 m_iRopeNum;     /* +232 pieces of the rope */
    int                 m_iAxisX;       /* +236 */
    double              m_dbLinePull;   /* +240 in N */
};

#endif /* VLPPULLEYGROUP_H */
