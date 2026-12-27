#include "nk2pub.h"
#include <qapplication.h>
#include "vldeps.h"
#include "vlpmainwindow.h"
#include "vlpdefs.h"

#include <qpe/applnk.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include <qtextcodec.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qpe/noahrootfs.h>
#include <qpe/noahfileops.h>   /* empty on the device */

#define GBK_DEFAULTDIR  "/mnt/UsrDisk/\xd1\xa7\xcf\xb0/\xc0\xed\xbb\xaf\xca\xb5\xd1\xe9\xca\xd2/" \
                        "\xb3\xf5\xd6\xd0\xce\xef\xc0\xed\xca\xb5\xd1\xe9\xca\xd2/"
#define GBK_PICDIR      "/mnt/UsrDisk/\xd3\xe9\xc0\xd6/" \
                        "\xb5\xe7\xd7\xd3\xcf\xe0\xb2\xe1/"

QString PICS_PATH = QString(getenv("OPIEDIR")) + "/pics/np1000/VLP/";
QString VLP_DEFAULT_DIR = QTextCodec::codecForName("GBK")->toUnicode(GBK_DEFAULTDIR);
QString VLP_PICTURE_DIR = QTextCodec::codecForName("GBK")->toUnicode(GBK_PICDIR);
QString VLP_TEMP_DIR = "/tmp/vlp/";
QString FILE_EXTENDED_NAME = ".vlp";
QString DATA_PATH = "/mnt/Data/VLP/";
QString CONFIG_PATH = "/mnt/Settings/VLP/";
QString CONFIG_NAME = "vlpdata.conf";

QString g_strFileVersion;

double g_dbEnvTemperatue;
double g_dbAtmPressure;
double g_dbAtmDensity;
double g_dbGravityAccel;

const char   FILE_FLAG[] = "NOAH VLP V";
const char   FILE_VERSION[] = "1.1";
const int    IMG_DEPTH = 32;
const unsigned int DEFAULT_BG_COLOR = 0xffffff;
const int    PIXELS_PER_CM = 10;
const int    TIME_UNIT = 1000000;
const double ENV_TEMP_MIN = 0;
const double ENV_TEMP_MAX = 50;
const int    ENV_TEMP_PREC = 1;
const double ATM_PRESSURE_MIN = 40;
const double ATM_PRESSURE_MAX = 90;
const int    ATM_PRESSURE_PREC = 1;
const double ATM_DENSITY_MIN = 0.5;
const double ATM_DENSITY_MAX = 2;
const int    ATM_DENSITY_PREC = 3;
const double GRAVITY_ACCEL_MIN = 3;
const double GRAVITY_ACCEL_MAX = 50;
const int    GRAVITY_ACCEL_PREC = 2;

const char UTENSIL_TYPE_NAME[UT_COUNT][20] = {
    "UT_NULL",
    "UT_RULER",
    "UT_BALANCE",
    "UT_SPRING_BALANCE",
    "UT_GRADUATED_FLASK",
    "UT_THERMOMETER",
    "UT_MERCURY_BARO",
    "UT_LIQUID_PIEZ",
    "UT_STOPWATCH",
    "UT_LEVER",
    "UT_PULLEY_GROUP",
    "UT_GRAPNEL",
    "UT_BEAKER",
    "UT_OVERFLOW_CUP",
    "UT_ALCOHOL_BURNER",
    "UT_HOB_DAIS",
    "UT_WOOD",
    "UT_STONE",
    "UT_MOVING_OBJECT",
    "UT_FIRE_BALLON",
    "UT_PIGBOAT",
    "UT_TEMP_CARD",
    "UT_NOTE",
    "UT_PICTURE",
    "UT_POISE",
    "UT_POISE_BOX",
    "UT_FOAM",
    "UT_TABLE",
    "UT_TINSEL",
};

/* Pieces with a lower level are drawn and hit first. */
const int UTENSIL_LAYER_LEVEL[UT_COUNT] = {
    0, 1, 6, 5, 5, 2, 7, 4, 7, 6, 6, 2, 5, 5, 3,
    6, 2, 2, 7, 7, 7, 8, 1, 9, 2, 5, 5, 3, 2
};

/* d rounded to prec decimals (prec digits after the integer part). */
double getNumPrec(double d, int prec)
{
    char buf[100];
    memset(buf, 0, 100);
    sprintf(buf, "%d", (int)d);
    gcvt(d, strlen(buf) + prec, buf);
    return atof(buf);
}

extern VLPMainWindow* g_pMainWindow;

void showMainWindow(const char* path)
{
    QWidget* parent = qApp->activeWindow();
    if (!parent)
        parent = qApp->focusWidget();
    if (!parent)
        parent = qApp->mainWidget();
    if (path) {

        g_pMainWindow = new VLPMainWindow(path, parent, (char*)0);
    } else {
        /* C1EP7QWidgetPKc → (QWidget* parent, char* name=0) */
        g_pMainWindow = new VLPMainWindow(parent, (char*)0);
    }
    g_pMainWindow->exec(true);     /* vendor: devirtualised NK2Dialog::exec */
    if (g_pMainWindow) {
        delete g_pMainWindow;
        g_pMainWindow = 0;
    }
}

void createDefautDir()
{
#ifdef NOAH_HOST_ROOTFS
    noahMakeDirs(VLP_DEFAULT_DIR);
    noahMakeDirs(VLP_TEMP_DIR);
    noahMakeDirs(CONFIG_PATH);
#else
    /* The codec is looked up once per directory (three calls in the
     * vendor). */
    QCString s = QTextCodec::codecForName("GBK", 0)->fromUnicode(VLP_DEFAULT_DIR);
    char buf[504];
    sprintf(buf, "mkdir -p %s", s.data());
    system(NOAH_SHELL_C( buf ));
    s = QTextCodec::codecForName("GBK", 0)->fromUnicode(VLP_TEMP_DIR);
    sprintf(buf, "mkdir -p %s", s.data());
    system(NOAH_SHELL_C( buf ));
    s = QTextCodec::codecForName("GBK", 0)->fromUnicode(CONFIG_PATH);
    sprintf(buf, "mkdir -p %s", s.data());
    system(NOAH_SHELL_C( buf ));
#endif
}
