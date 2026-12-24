#ifndef VLPDEFS_H
#define VLPDEFS_H

/* vlpdefs.h -- the VLP model's types, constant tables and globals.
 *
 * The constant tables are defined in vlfree.cpp (their .rodata follows that
 * unit's strings), the liquids' in vlpvessel.cpp.
 *
 * Flags are `long` (the vendor's BOOL), as the mangled names show
 * (setVisible(long), timeChanged(long), ...). */

#include <qstring.h>
#include <qlist.h>
#include <qpoint.h>

class VLPUtensil;
class VLPMainWindow;

#define PI 3.141592653589793

/* The kinds of apparatus. UTENSIL_TYPE_NAME holds the enumerator names (they
 * are written into the .vlp file). */
enum UTENSIL_TYPE
{
    UT_NULL = 0,
    UT_RULER,
    UT_BALANCE,
    UT_SPRING_BALANCE,
    UT_GRADUATED_FLASK,
    UT_THERMOMETER,             /* 5 */
    UT_MERCURY_BARO,
    UT_LIQUID_PIEZ,
    UT_STOPWATCH,
    UT_LEVER,
    UT_PULLEY_GROUP,            /* 10 */
    UT_GRAPNEL,
    UT_BEAKER,
    UT_OVERFLOW_CUP,
    UT_ALCOHOL_BURNER,
    UT_HOB_DAIS,                /* 15 */
    UT_WOOD,
    UT_STONE,
    UT_MOVING_OBJECT,
    UT_FIRE_BALLON,
    UT_PIGBOAT,                 /* 20 */
    UT_TEMP_CARD,
    UT_NOTE,
    UT_PICTURE,
    UT_POISE,
    UT_POISE_BOX,               /* 25 */
    UT_FOAM,
    UT_TABLE,
    UT_TINSEL,
    UT_COUNT                    /* 29; name ours */
};

extern const char   FILE_FLAG[];
extern const char   FILE_VERSION[];
extern const int    IMG_DEPTH;
extern const unsigned int DEFAULT_BG_COLOR;
extern const int    PIXELS_PER_CM;
extern const int    TIME_UNIT;
extern const double ENV_TEMP_MIN;
extern const double ENV_TEMP_MAX;
extern const int    ENV_TEMP_PREC;
extern const double ATM_PRESSURE_MIN;
extern const double ATM_PRESSURE_MAX;
extern const int    ATM_PRESSURE_PREC;
extern const double ATM_DENSITY_MIN;
extern const double ATM_DENSITY_MAX;
extern const int    ATM_DENSITY_PREC;
extern const double GRAVITY_ACCEL_MIN;
extern const double GRAVITY_ACCEL_MAX;
extern const int    GRAVITY_ACCEL_PREC;
extern const char   UTENSIL_TYPE_NAME[UT_COUNT][20];
extern const int    UTENSIL_LAYER_LEVEL[UT_COUNT];

/* The surroundings: temperature, air pressure, air density, gravity. */
extern double g_dbEnvTemperatue;
extern double g_dbAtmPressure;
extern double g_dbAtmDensity;
extern double g_dbGravityAccel;

extern QString PICS_PATH;
extern QString g_strFileVersion;

extern VLPUtensil*       g_pSelectedOne;
extern QList<VLPUtensil> g_utensilList;
extern UTENSIL_TYPE      g_tCreateType;

#endif /* VLPDEFS_H */
