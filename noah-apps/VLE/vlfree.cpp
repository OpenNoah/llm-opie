/* The vendor TU @0x55C3D0..0x55D2F0: showMainWindow, createDefautDir and
 * the path/dir globals with their static initialiser @0x55C7EC. (Its
 * source name is unknown; the file keeps its old name.) execNEPlayer and
 * addRecentItemToList belong to vlfile.cpp's TU: addRecentItemToList
 * reads the recent list directly, and both follow vlfile's initialiser
 * in the vendor binary. */

#include <qapplication.h>
#include "vldeps.h"
#include "vlemainwindow.h"

#include <qpe/applnk.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include <qtextcodec.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qpe/noahrootfs.h>
#include <qpe/noahfileops.h>   /* empty on the device */

/* ------------------------------------------------------------------ */
/* path/dir globals: vendor dynsym @0x648490-0x6484ac, initialised in
 * definition order by this TU's static initialiser @0x55C7EC (after
 * the TU's own nk2public directory). Decoded GBK strings:
 *   0x5d23c4 = /mnt/UsrDisk/学习/理化实验室/电学实验室/
 *   0x5d2404 = /mnt/UsrDisk/娱乐/电子相册/
 * This TU is linked after vlfile.cpp, so these are built before
 * vlfile's initialiser reads recent.cfg (CONFIG_PATH) and destroyed
 * after its exit cleanup (VLE_TEMP_DIR); see vlfile.cpp. */
/* ------------------------------------------------------------------ */
#define GBK_DEFAULTDIR  "/mnt/UsrDisk/\xd1\xa7\xcf\xb0/\xc0\xed\xbb\xaf\xca\xb5\xd1\xe9\xca\xd2/" \
                        "\xb5\xe7\xd1\xa7\xca\xb5\xd1\xe9\xca\xd2/"
#define GBK_PICDIR      "/mnt/UsrDisk/\xd3\xe9\xc0\xd6/" \
                        "\xb5\xe7\xd7\xd3\xcf\xe0\xb2\xe1/"

/* The nk2public picture directory (0x6484B0, local, unused). */

QString CONFIG_PATH = "/mnt/Settings/VLE/";                         /* 0x648490 */
QString CONFIG_NAME = "vledata.conf";                               /* 0x648494 */
QString PICS_PATH = QString(getenv("OPIEDIR")) + "/pics/np1000/VLE/"; /* 0x648498 */
QString DATA_PATH = QString(getenv("OPIEDIR")) + "/data/vle/";      /* 0x64849c */
QString VLE_DEFAULT_DIR = QTextCodec::codecForName("GBK")->toUnicode(GBK_DEFAULTDIR); /* 0x6484a0 */
QString VLE_TEMP_DIR = QTextCodec::codecForName("GBK")->toUnicode("/tmp/vle/");     /* 0x6484a4 */
QString FILE_EXTENDED_NAME = ".vle";                                /* 0x6484a8 */
QString VLE_PICTURE_DIR = QTextCodec::codecForName("GBK")->toUnicode(GBK_PICDIR);   /* 0x6484ac */

/* isExistsSDCard @0x4643c8 is in vlstorage.cpp (the VLStorage TU). */

/* ------------------------------------------------------------------ */
/* showMainWindow @0x55c3d0 (384 B) — INSTRUCTION-LEVEL */
/* ------------------------------------------------------------------ */

/* The vendor's g_pMainWindow (main.cpp round-1 global, 0x647f00). */
extern VLEMainWindow* g_pMainWindow;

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
        /* new(552) VLEMainWindow(path, parent, 0) —
         * C1EPKcP7QWidgetS1_ with S1_ = PKc → (char*, QWidget*, char*) */
        g_pMainWindow = new VLEMainWindow(path, parent, (char*)0);
    } else {
        /* C1EP7QWidgetPKc → (QWidget* parent, char* name=0) */
        g_pMainWindow = new VLEMainWindow(parent, (char*)0);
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
 * Observed dirs (qemu run): VLE_DEFAULT_DIR (GBK Chinese path), /tmp/vle/,
 * /mnt/Settings/VLE/. The sprintf buffer is on the stack; 504 B gives the
 * vendor's 584-B frame (any size in 497..504 would too). */
/* ------------------------------------------------------------------ */
void createDefautDir()
{
#ifdef NOAH_HOST_ROOTFS
    noahMakeDirs(VLE_DEFAULT_DIR);
    noahMakeDirs(VLE_TEMP_DIR);
    noahMakeDirs(CONFIG_PATH);
#else
    /* The codec is looked up once per directory (three calls in the
     * vendor). */
    QCString s = QTextCodec::codecForName("GBK", 0)->fromUnicode(VLE_DEFAULT_DIR);
    char buf[504];
    sprintf(buf, "mkdir -p %s", s.data());
    system(NOAH_SHELL_C( buf ));
    s = QTextCodec::codecForName("GBK", 0)->fromUnicode(VLE_TEMP_DIR);
    sprintf(buf, "mkdir -p %s", s.data());
    system(NOAH_SHELL_C( buf ));
    s = QTextCodec::codecForName("GBK", 0)->fromUnicode(CONFIG_PATH);
    sprintf(buf, "mkdir -p %s", s.data());
    system(NOAH_SHELL_C( buf ));
#endif
}
