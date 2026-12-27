/* VLM: the unit with showMainWindow, createDefautDir and the path/dir
 * globals (static initialiser @0x60c574). Started as a copy of VLE's
 * vlfree.cpp; the addresses below the globals are VLE's (notes 16). (Its
 * source name is unknown; the file keeps its old name.) execNEPlayer and
 * addRecentItemToList belong to vlfile.cpp's TU: addRecentItemToList
 * reads the recent list directly, and both follow vlfile's initialiser
 * in the vendor binary. */

#include <qapplication.h>
#include "vldeps.h"
#include "vlmmainwindow.h"

#include <qpe/applnk.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include <qtextcodec.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <unistd.h>         /* write */
#include <sys/time.h>       /* gettimeofday */
#include <qdatetime.h>
#include <qpe/noahrootfs.h>
#include <qpe/noahfileops.h>   /* empty on the device */

/* ------------------------------------------------------------------ */
/* path/dir globals (VLM dynsym @0x6deaf0..0x6deb0c), built in definition
 * order by this unit's static initialiser @0x60c574 (after the unit's own
 * nk2public directory @0x6deb10). VLM differs from VLE here: PICS_PATH
 * comes first, there is no DATA_PATH, and VLM_PASTEPICTURE_DIR (the 贴图
 * sub-directory) is new. Decoded GBK strings:
 *   0x660f30 = /mnt/UsrDisk/学习/理化实验室/力学实验室/
 *   0x660f5c = /mnt/UsrDisk/学习/理化实验室/力学实验室/贴图/
 *   0x660f8c = /mnt/UsrDisk/娱乐/电子相册/ */
/* ------------------------------------------------------------------ */
#define GBK_DEFAULTDIR  "/mnt/UsrDisk/\xd1\xa7\xcf\xb0/\xc0\xed\xbb\xaf\xca\xb5\xd1\xe9\xca\xd2/" \
                        "\xc1\xa6\xd1\xa7\xca\xb5\xd1\xe9\xca\xd2/"
#define GBK_PASTEDIR    GBK_DEFAULTDIR "\xcc\xf9\xcd\xbc/"
#define GBK_PICDIR      "/mnt/UsrDisk/\xd3\xe9\xc0\xd6/" \
                        "\xb5\xe7\xd7\xd3\xcf\xe0\xb2\xe1/"

QString PICS_PATH = QString(getenv("OPIEDIR")) + "/pics/np1000/VLM/"; /* 0x6deaf0 */
QString CONFIG_PATH = "/mnt/Settings/VLM/";                         /* 0x6deaf4 */
QString CONFIG_NAME = "vlmdata.conf";                               /* 0x6deaf8 */
QString VLM_DEFAULT_DIR = QTextCodec::codecForName("GBK")->toUnicode(GBK_DEFAULTDIR);     /* 0x6deafc */
QString VLM_PASTEPICTURE_DIR = QTextCodec::codecForName("GBK")->toUnicode(GBK_PASTEDIR);  /* 0x6deb00 */
QString VLM_PICTURE_DIR = QTextCodec::codecForName("GBK")->toUnicode(GBK_PICDIR);         /* 0x6deb04 */
QString VLM_TEMP_DIR = QTextCodec::codecForName("GBK")->toUnicode("/tmp/vlm/");           /* 0x6deb08 */
QString FILE_EXTENDED_NAME = ".vlm";                                /* 0x6deb0c */

/* isExistsSDCard @0x4643c8 is in vlstorage.cpp (the VLStorage TU). */

/* ------------------------------------------------------------------ */
/* showMainWindow @0x55c3d0 (384 B) — INSTRUCTION-LEVEL */
/* ------------------------------------------------------------------ */

/* The vendor's g_pMainWindow (main.cpp round-1 global, 0x647f00). */
extern VLMMainWindow* g_pMainWindow;

void showMainWindow(const char* path)
{
    /* Vendor parent-object chain: s0 = *P1, else *P2, else
     * g_pMainWindow (P1 = got slot 0x6475c4, P2 = 0x6466c4 — runtime-
     * filled global slots whose pointees are not statically resolvable;
     * g_pMainWindow is the resolvable last resort and stands in here). */
    /* the parent is the active window, else the focus widget, else the
     * main widget (Ghidra + objdump, 2026-12-18; ours used
     * g_pMainWindow) */
    QWidget* parent = qApp->activeWindow();
    if (!parent)
        parent = qApp->focusWidget();
    if (!parent)
        parent = qApp->mainWidget();
    if (path) {
        /* new(552) VLMMainWindow(path, parent, 0) —
         * C1EPKcP7QWidgetS1_ with S1_ = PKc → (char*, QWidget*, char*) */
        g_pMainWindow = new VLMMainWindow(path, parent, (char*)0);
    } else {
        /* C1EP7QWidgetPKc → (QWidget* parent, char* name=0) */
        g_pMainWindow = new VLMMainWindow(parent, (char*)0);
    }
    g_pMainWindow->exec(true);     /* vendor: devirtualised NK2Dialog::exec */
    if (g_pMainWindow) {
        delete g_pMainWindow;        /* virtual D0 via vtable slot 1 */
        g_pMainWindow = 0;
    }
}

/* ------------------------------------------------------------------ */
/* createDefautDir @0x55c550 — the vendor's typo'd name is kept. It is
 * exported (VLECurveWnd::procSaveClicked calls it), so not static.
 * Decoded shape: GBK-encode each directory, sprintf "mkdir -p %s", system().
 * Block 1 initialises the QCString in place (NRVO — fromUnicode's sret is the
 * local); blocks 2/3 assign through temporaries (QGArray::assign + temp dtor).
 * Observed dirs (qemu run): VLM_DEFAULT_DIR (GBK Chinese path), /tmp/vle/,
 * /mnt/Settings/VLE/. The sprintf buffer is on the stack; 504 B gives the
 * vendor's 584-B frame (any size in 497..504 would too). */
/* ------------------------------------------------------------------ */
void createDefautDir()
{
#ifdef NOAH_HOST_ROOTFS
    noahMakeDirs(VLM_DEFAULT_DIR);
    noahMakeDirs(VLM_TEMP_DIR);
    noahMakeDirs(CONFIG_PATH);
    noahMakeDirs(VLM_PASTEPICTURE_DIR);
#else
    /* The codec is looked up once per directory (three calls in the
     * vendor). */
    QCString s = QTextCodec::codecForName("GBK", 0)->fromUnicode(VLM_DEFAULT_DIR);
    char buf[504];
    sprintf(buf, "mkdir -p %s", s.data());
    system(NOAH_SHELL_C( buf ));
    s = QTextCodec::codecForName("GBK", 0)->fromUnicode(VLM_TEMP_DIR);
    sprintf(buf, "mkdir -p %s", s.data());
    system(NOAH_SHELL_C( buf ));
    s = QTextCodec::codecForName("GBK", 0)->fromUnicode(CONFIG_PATH);
    sprintf(buf, "mkdir -p %s", s.data());
    system(NOAH_SHELL_C( buf ));
    /* VLM: the 贴图 (pasted pictures) directory too. */
    s = QTextCodec::codecForName("GBK", 0)->fromUnicode(VLM_PASTEPICTURE_DIR);
    sprintf(buf, "mkdir -p %s", s.data());
    system(NOAH_SHELL_C( buf ));
#endif
}

/* The three functions below are for debugging; nobody calls them and
 * their names are ours. */

/* printf with the date and time in front. (vendor: the text shares the
 * buffer with the time stamp.) */
int debugLog(const char* fmt, ...)
{
    QDate date = QDate::currentDate();
    QTime time = QTime::currentTime();
    char buf[1000];
    va_list ap;
    int n;

    n = sprintf(buf, "[%04d-%02d-%02d %02d:%02d:%02d:%03d]", date.year(), date.month(), date.day(),
                time.hour(), time.minute(), time.second(), time.msec());
    write(1, buf, n);
    va_start(ap, fmt);
    n = write(1, buf, vsprintf(buf, fmt, ap));
    va_end(ap);
    printf("\n");
    return n;
}

static double s_startTime;

void startTimer()
{
    struct timeval tv;
    struct timezone tz;
    gettimeofday(&tv, &tz);
    s_startTime = tv.tv_sec * 1000000 + tv.tv_usec;
}

/* The milliseconds since the last call (or startTimer). */
void printTimer(const char* text)
{
    struct timeval tv;
    struct timezone tz;
    gettimeofday(&tv, &tz);
    double now = tv.tv_sec * 1000000 + tv.tv_usec;
    printf("%s:%f\n", text, (now - s_startTime) / 1000.0);
    s_startTime = now;
}
