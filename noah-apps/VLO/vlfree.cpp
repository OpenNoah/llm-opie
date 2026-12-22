/* The vendor TU @0x52E2E0..0x52ED68: showMainWindow and the path/dir
 * globals with their static initialiser @0x52E460. (Its source name is
 * unknown; the file keeps VLE's name.) In VLE createDefautDir is in this
 * TU too; in VLO it follows the initialiser, so it is in the next TU
 * (vlomainwindow.cpp). */

#include <qapplication.h>
#include "vldeps.h"
#include "vlomainwindow.h"
#include "vlodefs.h"

#include <qpe/applnk.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include <qtextcodec.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ------------------------------------------------------------------ */
/* path/dir globals: vendor dynsym @0x5d7970-0x5d798c, initialised in
 * definition order by this TU's static initialiser (after the TU's own
 * nk2public directory). Decoded GBK strings:
 *   0x56a674 = /mnt/UsrDisk/学习/理化实验室/光学实验室/
 *   0x56a6a0 = /mnt/UsrDisk/娱乐/电子相册/
 * The order differs from VLE's; DATA_PATH is an absolute path here (VLE:
 * $OPIEDIR/data/vle/). */
/* ------------------------------------------------------------------ */
#define GBK_DEFAULTDIR  "/mnt/UsrDisk/\xd1\xa7\xcf\xb0/\xc0\xed\xbb\xaf\xca\xb5\xd1\xe9\xca\xd2/" \
                        "\xb9\xe2\xd1\xa7\xca\xb5\xd1\xe9\xca\xd2/"
#define GBK_PICDIR      "/mnt/UsrDisk/\xd3\xe9\xc0\xd6/" \
                        "\xb5\xe7\xd7\xd3\xcf\xe0\xb2\xe1/"

/* The nk2public picture directory (0x5d7990, local, unused). */
static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

QString PICS_PATH = QString(getenv("OPIEDIR")) + "/pics/np1000/VLO/"; /* 0x5d7970 */
QString VLO_DEFAULT_DIR = QTextCodec::codecForName("GBK")->toUnicode(GBK_DEFAULTDIR); /* 0x5d7974 */
QString VLO_PICTURE_DIR = QTextCodec::codecForName("GBK")->toUnicode(GBK_PICDIR);   /* 0x5d7978 */
QString VLO_TEMP_DIR = "/tmp/vlo/";                                 /* 0x5d797c */
QString FILE_EXTENDED_NAME = ".vlo";                                /* 0x5d7980 */
QString DATA_PATH = "/mnt/Data/VLO/";                               /* 0x5d7984 */
QString CONFIG_PATH = "/mnt/Settings/VLO/";                         /* 0x5d7988 */
QString CONFIG_NAME = "vlodata.conf";                               /* 0x5d798c */
/* ------------------------------------------------------------------ */
/* The file and utensil tables (.rodata 0x56A710..0x56AA78). */
/* ------------------------------------------------------------------ */
const char FILE_FLAG[11] = "NOAH VLO V";
const char FILE_VERSION[4] = "1.0";
const int  IMG_DEPTH = 32;

/* The type names (the file format stores these). */
const char UTENSIL_TYPE_NAME[UT_COUNT][20] = {
    "UT_NULL",
    "UT_SQU_MEDIUM",
    "UT_TRI_MEDIUM",
    "UT_REAL_CONVEX",
    "UT_REAL_CONCAVE",
    "UT_IDEAL_CONVEX",
    "UT_IDEAL_CONCAVE",
    "UT_CONVEX_MIRROR",
    "UT_CONCAVE_MIRROR",
    "UT_PLANE_MIRROR",
    "UT_DOT_LAMP_HOUSE",
    "UT_RAY",
    "UT_LIGHT_BEAM",
    "UT_LIGHT_OBJECT",
    "UT_WHITE_SCREEN",
    "UT_NOTE",
    "UT_BUTTON",
    "UT_LINE_SEGMENT",
    "UT_PROTRACTOR",
};

/* The display names (GBK): 空, 方形介质, 三角介质, 真实凸透镜, 真实凹透镜, 理想凸透镜, 理想凹透镜, 凸面镜, 凹面镜, 平面镜, 点光源, 光线, 平行光束, 物体, 白屏, 注释文本, 动画按钮, 普通线段, 量角器 */
const char UTENSIL_TYPE_CNAME[UT_COUNT][20] = {
    "\xbf\xd5",                        /* 空 */
    "\xb7\xbd\xd0\xce\xbd\xe9\xd6\xca", /* 方形介质 */
    "\xc8\xfd\xbd\xc7\xbd\xe9\xd6\xca", /* 三角介质 */
    "\xd5\xe6\xca\xb5\xcd\xb9\xcd\xb8\xbe\xb5", /* 真实凸透镜 */
    "\xd5\xe6\xca\xb5\xb0\xbc\xcd\xb8\xbe\xb5", /* 真实凹透镜 */
    "\xc0\xed\xcf\xeb\xcd\xb9\xcd\xb8\xbe\xb5", /* 理想凸透镜 */
    "\xc0\xed\xcf\xeb\xb0\xbc\xcd\xb8\xbe\xb5", /* 理想凹透镜 */
    "\xcd\xb9\xc3\xe6\xbe\xb5",        /* 凸面镜 */
    "\xb0\xbc\xc3\xe6\xbe\xb5",        /* 凹面镜 */
    "\xc6\xbd\xc3\xe6\xbe\xb5",        /* 平面镜 */
    "\xb5\xe3\xb9\xe2\xd4\xb4",        /* 点光源 */
    "\xb9\xe2\xcf\xdf",                /* 光线 */
    "\xc6\xbd\xd0\xd0\xb9\xe2\xca\xf8", /* 平行光束 */
    "\xce\xef\xcc\xe5",                /* 物体 */
    "\xb0\xd7\xc6\xc1",                /* 白屏 */
    "\xd7\xa2\xca\xcd\xce\xc4\xb1\xbe", /* 注释文本 */
    "\xb6\xaf\xbb\xad\xb0\xb4\xc5\xa5", /* 动画按钮 */
    "\xc6\xd5\xcd\xa8\xcf\xdf\xb6\xce", /* 普通线段 */
    "\xc1\xbf\xbd\xc7\xc6\xf7",        /* 量角器 */
};

/* The drawing order: rays and beams (1) below everything else (3). */
const int UTENSIL_LAYER_LEVEL[UT_COUNT] = {
    0, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 1, 1, 3, 3, 3, 3, 3, 3
};

/* ------------------------------------------------------------------ */
/* showMainWindow @0x52e2e0 (384 B): VLE's, with VLOMainWindow (564 B). */
/* ------------------------------------------------------------------ */

extern VLOMainWindow* g_pMainWindow;   /* main.cpp, 0x5d79a0 */

void showMainWindow(const char* path)
{
    /* the parent is the active window, else the focus widget, else the
     * main widget */
    QWidget* parent = qApp->activeWindow();
    if (!parent)
        parent = qApp->focusWidget();
    if (!parent)
        parent = qApp->mainWidget();
    if (path)
        g_pMainWindow = new VLOMainWindow(path, parent, (char*)0);
    else
        g_pMainWindow = new VLOMainWindow(parent, (char*)0);
    g_pMainWindow->exec(true);     /* vendor: devirtualised NK2Dialog::exec */
    if (g_pMainWindow) {
        delete g_pMainWindow;        /* virtual D0 via vtable slot 1 */
        g_pMainWindow = 0;
    }
}
