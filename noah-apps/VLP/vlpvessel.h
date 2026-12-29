#ifndef VLPVESSEL_H
#define VLPVESSEL_H

/* VLPVessel: a piece that holds a liquid (beaker, graduated flask, overflow
 * cup; vendor 0x4CFE80..0x4D4350). 160 bytes. It may stand upright or be
 * tilted (it then pours into the vessels whose mouth is under its lip), and
 * one body (wood, stone, tinsel) may float in it. */

#include "vlputensil.h"
#include <qpainter.h>

/* The liquids; LIQUID_NAME is indexed by type - 1. */
enum LIQUID_TYPE
{
    LT_NONE = 0,
    LT_WATER,
    LT_ALCOHOL,
    LT_KEROSENE,
    LT_PETROL,
    LT_SALT_WATER,              /* 5 */
    LT_COUNT                    /* 6; names ours */
};

#define LIQUID_KINDS 5

extern const double       LIQUID_VOLUME_PREC;
extern const int          LIQUID_NUM;
extern const unsigned int LIQUID_COLOR[LT_COUNT];
extern const double       LIQUID_DENSITY[LT_COUNT];
extern const double       LIQUID_BOILING_POINT[LT_COUNT];
extern const double       LIQUID_MAX_TEMPER[LT_COUNT];
extern const double       LIQUID_SPECIFIC_VOTUME[LT_COUNT];
extern const QString            LIQUID_NAME[LIQUID_KINDS];

class VLPVessel : public VLPUtensil
{
public:
    enum VESSEL_STATUS { VS_UPRIGHT = 0, VS_SLANT };    /* names ours */

    VLPVessel(UTENSIL_TYPE type, int x, int y);
    virtual ~VLPVessel();

    virtual void timeChanged(long ms);
    virtual void someUtensilWillBeRemoved(VLPUtensil* u);
    virtual long tryToLinkSomeUtensil(VLPUtensil* u);
    virtual void linkUtensilChanged();
    virtual double weight();
    virtual void saveDataToStringList(QStringList& list);
    virtual void readDataFromStringList(QStringList& list, int& n);
    virtual void resetLinkPointer(long clear);
    virtual void readDataOK();
    virtual void positionChanged(int dx, int dy);

    /* The liquid's room when full, relative to the picture. */
    virtual QRect fullLiquidRect() = 0;
    virtual void liquidChanged();
    virtual QImage* uprightImage() { return 0; }
    virtual QImage* slantImage() { return 0; }
    virtual double maxVolume() = 0;
    /* The lip, relative to the picture; null when it cannot pour. */
    virtual QPoint dumpPoint() = 0;
    virtual double dumpMinVolume() { return 0; }
    virtual void drawBuble(QPainter&) {}
    virtual void redraw();
    virtual double emptyWeight() { return 0; }

    double temperature();
    void setTemperature(double t);
    long isEmpty() const;
    int liquidHeight();
    QRect realLiquidRect();
    void calBalanceVolume();
    void selectOneDumpTo();
    long canDumpLiquid(VLPVessel* from, VLPVessel* to);
    void procInclusion(long ms);
    void setLiquid(LIQUID_TYPE type, double volume);
    void removeOneDumpTo(VLPVessel* v);
    void addOneDumpTo(VLPVessel* v);
    void setLinkDumpTo(VLPVessel* v);
    long tryToLinkDump(VLPVessel* v);
    void drawLiquid(QPainter& p);
    void setStatus(VESSEL_STATUS status);
    void changeStatus();

    /* Inline getters (names ours). */
    VESSEL_STATUS getStatus() const { return m_status; }
    LIQUID_TYPE   getLiquid() const { return m_liquid; }
    double        getLiquidVolume() const { return m_dbLiquidVolume; }
    double        getRealVolume() const { return m_dbRealVolume; }
    VLPUtensil*   getInclusion() const { return m_pInclusion; }

protected:
    VESSEL_STATUS    m_status;          /* +48 */
    LIQUID_TYPE      m_liquid;          /* +52 */
    double           m_dbLiquidVolume;  /* +56 the liquid alone */
    double           m_dbRealVolume;    /* +64 with the immersed part of the body */
    QList<VLPVessel> m_dumpToList;      /* +72 what is under the lip (ids while loading) */
    VLPVessel*       m_pDumpTo;         /* +104 the highest of them */
    VLPUtensil*      m_pInclusion;      /* +108 the body in the liquid */
    double           m_dbAcceleration;  /* +112 the body's */
    double           m_dbMove;          /* +120 its pending movement, in pixels */
    double           m_dbSinkVolume;    /* +128 its immersed volume */
    double           m_dbTemperature;   /* +136 */
    QImage*          m_pOriginImage;    /* +144 the empty vessel, by status */
    double           m_dbBalanceVolume; /* +152 the immersed volume at which it floats */
};

#endif /* VLPVESSEL_H */
