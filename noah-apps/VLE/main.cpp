/* VLE (电学实验室, "Electricity Lab") — reconstruction of the app's main TU.
 *
 * Suite context: one of four virtuallab apps (VLM 力学 / VLC 化学 / VLE 电学 /
 * VLP 初中物理, all V1.00 20081008, apps2/virtuallab/*.desktop). Baseline and
 * component catalog: np1501/notes/16-vle.md.
 *
 * Round 1 (2026-12-16): main(), decoded from the vendor binary (bin/VLE,
 * main @0x51af80, 3680 B). createDefautDir (@0x55c550) and the path
 * globals are in vlfree.cpp, the vendor TU that holds them.
 * VLEMainWindow is in vlemainwindow.cpp, VLMainWnd (the recent-list
 * launcher) in vlmainwnd.cpp. (Until 2026-12-19 main used a round-1 stub
 * VLMainWnd, an empty QWidget.)
 *
 * KEY RUNTIME FINDING (qemu-verified 2026-12-16, vendor rootfs as sysroot):
 * the integrity gate below calls syscall(4322), which does NOT exist in the JZ
 * 2.6.24.3 kernel (the o32 table ends at 4320=fallocate; nothing in the tree
 * defines 4322) → it returns -ENOSYS → the vendor app ALWAYS prints "decode
 * bad" + the copyright banner and exit(2)s before anything else runs. All four
 * suite binaries carry the same gate (the strings are in VLM/VLC/VLP too).
 * Everything after the gate — including the zero-reference tr.load call and
 * the VLMainWnd dispatch — is unreachable on the device. Our reconstruction
 * reproduces the gate exactly, so it dies identically.
 *
 * Static-init side effects observed BEFORE the gate (global-object ctors/dtors
 * in this or sibling TUs — reconstructed with their classes in later rounds):
 *   ctor: system("mkdir -p /mnt/vleiso/")   (ISO courseware mount point)
 *   ctor: stderr "LANG isn't zh_CN, maybe cause to some error!" when LANG≠zh_CN
 *   ctor: reads /mnt/Settings/VLE/recent.cfg (recent-files list; warns on miss)
 *   dtor/atexit: system("umount /mnt/vleiso/*"), 7× losetup detach, 
 *                system("rm -rf /mnt/vleiso/*"), writes recent.cfg
 * Another static ctor near main (0x55bf4c) builds an OPIEDIR-based path
 * getenv("OPIEDIR") + "/pics/np1000/nk2pub/" into a global at 0x6483e0.
 */

#include <qpe/qpeapplication.h>
#include <qpe/global.h>

#include <qapplication.h>
#include <qtranslator.h>
#include <qtextcodec.h>
#include <qstring.h>
#include <qcstring.h>
#include <qwidget.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "vlemainwindow.h"
#include "vlmainwnd.h"

/* ------------------------------------------------------------------ */
/* vendor globals — the path QStrings are defined and initialised in
 * vlfree.cpp (the vendor's dir-globals TU, which also holds
 * createDefautDir); main uses these. All are exported
 * OBJECT symbols in the vendor .bss, accessed through statically-
 * resolved .got address slots (the vendor linker's local-data pattern).
 * Values: see vlfree.cpp / notes/16-vle.md §10.                    */
/* ------------------------------------------------------------------ */
extern QString VLE_DEFAULT_DIR;     /* 0x6484a0 — GBK UsrDisk path */
extern QString VLE_TEMP_DIR;        /* 0x6484a4 — "/tmp/vle/" */
extern QString FILE_EXTENDED_NAME;  /* 0x6484a8 — ".vle" */
extern QString CONFIG_PATH;         /* 0x648490 — "/mnt/Settings/VLE/" */

void createDefautDir();      /* vlfree.cpp @0x55c550 */

VLEMainWindow *g_pMainWindow; /* 0x647f00 */


/* ------------------------------------------------------------------ */
/* main @0x51af80 */

/* The check at the start: the kernel's call 4322 has to turn the first table into the second.
 * Compared through a pointer, as with vl_check_expect[i] gcc puts the table into .rodata. */
static char vl_check_src[] =
    "\xe9\xa6\x75\x73\x00\xba\x1e\xb6\xf8\x8b\x8b\xd2"
    "\xa6\xce\x8a\x47\xd3\x95\x95\xff\x55\x41\x38\xf5"
    "\x94\x01\x89\xda\xdb\xaa\x01\x79\xd4\xc2\x05\xcc"
    "\xf4\x55\x71\x13\xbd\x7f\x38\x59\x55\x4a\x3f\xaa";
static char vl_check_expect[] =
    "\x2b\x39\xd9\x1b\x6b\x83\xe2\x06\x04\x43\x4a\x73"
    "\x74\xd4\x79\xe8\xd5\x7d\x29\xb1\xf0\x34\x9b\x67"
    "\xe5\xcb\xd4\xf7\x81\x12\xb6\x2c\x4b\x90\x47\x37"
    "\x94\xa9\x3d\x98\x6c\x87\x0d\x60\xdc\x06\x49\xb2";

/* the failure banner — vendor strings verbatim, typos included
 * ("WARING!!!", "COPYRIGTH"). exit codes: 2 = syscall failed ("decode bad"),
 * 1 = byte comparison failed ("cmp bad"). All via puts() (stdout, buffered —
 * the qemu run confirmed "cmp ok" flushes only at exit). */
static inline void vle_warn_exit(int code)
{
    puts("WARING!!!");
    puts("NO COPYRIGTH BY NOAH (www.noahedu.com) FROM 2007 TO 2010");
    puts("PLEASE CALL FANYOOU,A SKYPE ACCOUNT,YOU WILL GET SOME HELP.");
    puts("BY FANYOOU@126.COM SKYPE:FANYOOU");
    puts("2007-07-18");
    exit(code);
}

int main(int argc, char **argv)
{
    /* integrity gate — see the header comment: syscall 4322 does not exist
     * in the JZ kernel, so this ALWAYS exits(2) on the device. The vendor
     * copies the 48-B blob with an unaligned 16-byte loop (memcpy-shaped
     * codegen) and compares byte-for-byte.
     * VLE_NO_DECODE_GATE (host-native builds, noah-qws): leave it out. The
     * gate needs the vendor kernel's syscall 4322 (a MIPS o32 number; on
     * the np1380 vendor kernel a "decode" call, emulated by qemu-user and
     * noah-virt), which a host kernel does not have. */
#ifndef VLE_NO_DECODE_GATE
    char buf[56];       /* 48 used; the vendor frame needs 53..56 */
    int code;
    memcpy(buf, vl_check_src, 48);
    if (syscall(4322, buf, 48, 0) != 0) {
        puts("decode bad");
        code = 2;
        goto bad;
    }
    const char *e;
    e = vl_check_expect;
    int i;
    for (i = 0; i < 48; i++)
        if (buf[i] != e[i])
            break;
    if (i < 48) {
        puts("cmp bad");
        code = 1;
bad:
        vle_warn_exit(code);    /* the two failures share the banner */
    }
    puts("cmp ok");
#endif

    createDefautDir();

    QPEApplication app(argc, argv, QApplication::GuiClient);  /* Type=1 */

    if (QString(QTextCodec::locale()).contains("zh_CN", true))
        app.setDefaultCodec(QTextCodec::codecForName("GBK", 0));

    /* the vendor passes [0x6451bc] for directory/search_delimiters/suffix —
     * AUDIT 2026-12-18: that is a loader-bound global .got entry for the UND
     * OBJECT QString::null (not a "permanently-zero trap slot"), so the
     * vendor passes exactly the QString::null defaults used here.
     * The path itself: qpeDir() + QString("i18n/") + locale() (a SECOND
     * locale() call) + "/libnmui.qm"; the last two operands are const
     * char*, so locale() runs before the copy for the + (Qt's inline
     * operator+(const QString&, const char*)). libnmui.qm does not exist
     * in the firmware's i18n dirs. */
    QTranslator tr(0, 0);
    tr.load(QPEApplication::qpeDir() + QString("i18n/")
            + QTextCodec::locale() + "/libnmui.qm",
            QString::null, QString::null, QString::null);
    app.installTranslator(&tr);

    int rc = 0;
    if (app.argc() < 2) {
        /* app.argc()/app.argv() are the inline QApplication accessors
         * (app_argc/app_argv members at +36/+40 — the vendor's direct
         * field reads). */
        VLMainWnd w(0, "vlmainwnd");           /* ctor(QWidget*, const char*) */
        /* AUDIT 2026-12-18 — RESOLVED: [0x645710] = qApp and [0x6465a8] =
         * QWidget::showMaximized() are loader-bound GLOBAL .got entries
         * (index >= DT_MIPS_LOCAL_GOTNO 101), NOT "permanently-zero trap
         * slots"; the vtable[15] call (+60) on qApp = QApplication::
         * setMainWidget(QWidget*) (libqpe's _ZTV14QPEApplication entry 15).
         * @0x51b878-0x51b8b8: */
        qApp->setMainWidget(&w);
        w.showMaximized();
        rc = app.exec();
    } else {
        QTextCodec *gbk = QTextCodec::codecForName("GBK", 0);
        QString s = gbk->toUnicode(app.argv()[1]);
        if (s.right(4) == FILE_EXTENDED_NAME) {
            /* FILE_EXTENDED_NAME = ".vle" (vlfree.cpp static-init; the
             * courseware extension) */
            VLEMainWindow *w = new VLEMainWindow(app.argv()[1], 0, 0);
            g_pMainWindow = w;
            app.setMainWidget(w);
            /* g_pMainWindow->vtable[44] (+176) = QWidget::showMaximized()
             * (the vendor _ZTV13VLEMainWindow entry 44 — AUDIT 2026-12-18) */
            g_pMainWindow->showMaximized();
            rc = app.exec();
        } else {
            VLMainWnd w(app.argv()[1], 0, 0);  /* ctor(const char*, QWidget*, char*) */
            /* the same pair as the argc<2 path (@0x51b808-0x51b818) */
            qApp->setMainWidget(&w);
            w.showMaximized();
            rc = app.exec();
        }
    }

    if (g_pMainWindow) {           /* vendor: vtable D0 (delete) + null store */
        delete g_pMainWindow;
        g_pMainWindow = 0;
    }
    return rc;
}
