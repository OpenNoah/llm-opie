/* VLO (光学实验室, the optics lab) — the app's main TU.
 *
 * Suite context: the fifth virtuallab app (np1380 firmware,
 * apps2/virtuallab/04vlo.desktop, V1.00 20081008); VLE (电学实验室,
 * noah-apps/VLE, notes 16) is its sibling and this file started as a copy
 * of VLE's main.cpp. Baseline: np1501/notes/44-vlo.md.
 *
 * main (vendor VLO @0x52d1b0, 3632 B) is VLE's main with VLOMainWindow
 * (new(564)) in place of VLEMainWindow, and with app.setMainWidget(&w)
 * (a direct call) where VLE calls qApp->setMainWidget(&w) through the
 * vtable. The integrity gate is VLE's: the same two 48-byte blobs and the
 * same banner strings (notes 16 §9a). The noah-virt kernel implements the
 * gate's syscall 4322, so VLO runs on the VM.
 *
 * The TU's static initialiser (vendor 0x52dfe0) builds this TU's copy of
 * the nk2public picture directory.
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
#include "vlomainwindow.h"
#include "vlmainwnd.h"

/* ------------------------------------------------------------------ */
/* vendor globals — the path QStrings are defined and initialised in
 * vlfree.cpp (the vendor's dir-globals TU); main uses these. All are exported
 * OBJECT symbols in the vendor .bss, accessed through statically-
 * resolved .got address slots (the vendor linker's local-data pattern).
 * Values: see vlfree.cpp.                                         */
/* ------------------------------------------------------------------ */
extern QString VLO_DEFAULT_DIR;     /* 0x5d7974 — GBK UsrDisk path */
extern QString VLO_TEMP_DIR;        /* 0x5d797c — "/tmp/vlo/" */
extern QString FILE_EXTENDED_NAME;  /* 0x5d7980 — ".vlo" */
extern QString CONFIG_PATH;         /* 0x5d7988 — "/mnt/Settings/VLO/" */

void createDefautDir();      /* @0x52ed68 */

extern VLOMainWindow *g_pMainWindow;   /* vlomainwindow.cpp */


/* ------------------------------------------------------------------ */
/* main @0x52d1b0 */

/* the integrity-check blobs — vendor .data 0x5d4050 (source, 48 B) and
 * 0x5d4084 (expected, 48 B); the bytes are VLE's. The gate: copy source → syscall(4322, buf, 48, 0)
 * must return 0, then buf must equal expected byte-for-byte, else banner+exit.
 * Byte-exact copies; both are opaque (encrypted-looking) blobs. They are
 * strings (49 bytes, so 52 apart in .data), compared through a pointer:
 * with `vl_check_expect[i]` gcc puts the table into .rodata. */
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
static inline void vl_warn_exit(int code)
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
     * VL_NO_DECODE_GATE (host-native builds, noah-qws): leave it out. The
     * gate needs the vendor kernel's syscall 4322 (a MIPS o32 number; on
     * the np1380 vendor kernel a "decode" call, emulated by qemu-user and
     * noah-virt), which a host kernel does not have. */
#ifndef VL_NO_DECODE_GATE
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
        vl_warn_exit(code);    /* the two failures share the banner */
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
        /* VLE calls qApp->setMainWidget(&w) through the vtable here;
         * VLO calls QApplication::setMainWidget on app directly. */
        app.setMainWidget(&w);
        w.showMaximized();
        rc = app.exec();
    } else {
        QTextCodec *gbk = QTextCodec::codecForName("GBK", 0);
        QString s = gbk->toUnicode(app.argv()[1]);
        if (s.right(4) == FILE_EXTENDED_NAME) {
            /* FILE_EXTENDED_NAME = ".vlo" (vlfree.cpp) */
            VLOMainWindow *w = new VLOMainWindow(app.argv()[1], 0, 0);
            g_pMainWindow = w;
            app.setMainWidget(w);
            /* g_pMainWindow->vtable[44] (+176) = QWidget::showMaximized() */
            g_pMainWindow->showMaximized();
            rc = app.exec();
        } else {
            VLMainWnd w(app.argv()[1], 0, 0);  /* ctor(const char*, QWidget*, char*) */
            /* the same pair as the argc<2 path */
            app.setMainWidget(&w);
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
