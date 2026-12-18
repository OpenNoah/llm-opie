/* VLE (电学实验室, "Electricity Lab") — reconstruction of the app's main TU.
 *
 * Suite context: one of four virtuallab apps (VLM 力学 / VLC 化学 / VLE 电学 /
 * VLP 初中物理, all V1.00 20081008, apps2/virtuallab/*.desktop). Baseline and
 * component catalog: np1501/notes/16-vle.md.
 *
 * Round 1 (2026-12-16): main() + createDefautDir() + the globals, decoded from
 * the vendor binary (bin/VLE, main @0x51af80, 3680 B; createDefautDir @0x55c550).
 * The VLMainWnd/VLEMainWindow classes are NOT reconstructed yet — minimal stubs
 * below stand in until their rounds (round 1 gate: build + the integrity-check
 * block matching the vendor).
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

/* ------------------------------------------------------------------ */
/* vendor globals — the framework/path QString cluster is DEFINED in
 * vlfile.cpp (round 2: the vendor's static-init layer assigns them);
 * main.cpp externs the ones createDefautDir/main use. All are exported
 * OBJECT symbols in the vendor .bss, accessed through statically-
 * resolved .got address slots (the vendor linker's local-data pattern).
 * Values: see vlfile.cpp / notes/16-vle.md §10.                    */
/* ------------------------------------------------------------------ */
extern QString VLE_DEFAULT_DIR;     /* 0x6484a0 — GBK UsrDisk path */
extern QString VLE_TEMP_DIR;        /* 0x6484a4 — "/tmp/vle/" */
extern QString FILE_EXTENDED_NAME;  /* 0x6484a8 — ".vle" */
extern QString CONFIG_PATH;         /* 0x648490 — "/mnt/Settings/VLE/" */

class VLEMainWindow;         /* real class: round 2+ */
class VLMainWnd;             /* suite framework class: round 2+ */
VLEMainWindow *g_pMainWindow; /* 0x647f00 */

/* Round-1 stubs — replaced when the classes are reconstructed. The vendor's
 * dispatch calls into two permanently-zero .got slots here (see the TODOs in
 * main()), which are vendor-linker artefacts; the stubs keep main() compiling
 * without guessing those calls. */
class VLMainWnd : public QWidget
{
public:
    VLMainWnd(const char *f, QWidget * = 0, char * = 0) { Q_UNUSED(f); }
    VLMainWnd(QWidget * = 0, const char *n = 0)         { Q_UNUSED(n); }
};
class VLEMainWindow : public QWidget
{
public:
    VLEMainWindow(const char *f, QWidget * = 0, char * = 0) { Q_UNUSED(f); }
};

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
    /* The codec is looked up once per directory (three calls in the
     * vendor). */
    QCString s = QTextCodec::codecForName("GBK", 0)->fromUnicode(VLE_DEFAULT_DIR);
    char buf[504];
    sprintf(buf, "mkdir -p %s", s.data());
    system(buf);
    s = QTextCodec::codecForName("GBK", 0)->fromUnicode(VLE_TEMP_DIR);
    sprintf(buf, "mkdir -p %s", s.data());
    system(buf);
    s = QTextCodec::codecForName("GBK", 0)->fromUnicode(CONFIG_PATH);
    sprintf(buf, "mkdir -p %s", s.data());
    system(buf);
}

/* ------------------------------------------------------------------ */
/* main @0x51af80 */

/* the integrity-check blobs — vendor .data 0x6444F0 (source, 48 B) and
 * 0x644524 (expected, 48 B). The gate: copy source → syscall(4322, buf, 48, 0)
 * must return 0, then buf must equal expected byte-for-byte, else banner+exit.
 * Byte-exact copies; both are opaque (encrypted-looking) blobs. */
static const unsigned char vle_check_src[48] = {
    0xe9, 0xa6, 0x75, 0x73, 0x00, 0xba, 0x1e, 0xb6, 0xf8, 0x8b, 0x8b, 0xd2,
    0xa6, 0xce, 0x8a, 0x47, 0xd3, 0x95, 0x95, 0xff, 0x55, 0x41, 0x38, 0xf5,
    0x94, 0x01, 0x89, 0xda, 0xdb, 0xaa, 0x01, 0x79, 0xd4, 0xc2, 0x05, 0xcc,
    0xf4, 0x55, 0x71, 0x13, 0xbd, 0x7f, 0x38, 0x59, 0x55, 0x4a, 0x3f, 0xaa
};
static const unsigned char vle_check_expect[48] = {
    0x2b, 0x39, 0xd9, 0x1b, 0x6b, 0x83, 0xe2, 0x06, 0x04, 0x43, 0x4a, 0x73,
    0x74, 0xd4, 0x79, 0xe8, 0xd5, 0x7d, 0x29, 0xb1, 0xf0, 0x34, 0x9b, 0x67,
    0xe5, 0xcb, 0xd4, 0xf7, 0x81, 0x12, 0xb6, 0x2c, 0x4b, 0x90, 0x47, 0x37,
    0x94, 0xa9, 0x3d, 0x98, 0x6c, 0x87, 0x0d, 0x60, 0xdc, 0x06, 0x49, 0xb2
};

/* the failure banner — vendor strings verbatim, typos included
 * ("WARING!!!", "COPYRIGTH"). exit codes: 2 = syscall failed ("decode bad"),
 * 1 = byte comparison failed ("cmp bad"). All via puts() (stdout, buffered —
 * the qemu run confirmed "cmp ok" flushes only at exit). */
static void vle_warn_exit(int code)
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
     * codegen) and compares byte-for-byte. */
    unsigned char buf[48];
    memcpy(buf, vle_check_src, 48);
    if (syscall(4322, buf, 48, 0) != 0) {
        puts("decode bad");
        vle_warn_exit(2);
    }
    for (int i = 0; i < 48; i++)
        if (buf[i] != vle_check_expect[i]) {
            puts("cmp bad");
            vle_warn_exit(1);
        }
    puts("cmp ok");

    createDefautDir();

    QPEApplication app(argc, argv, QApplication::GuiClient);  /* Type=1 */

    if (QString(QTextCodec::locale()).contains("zh_CN", true))
        app.setDefaultCodec(QTextCodec::codecForName("GBK", 0));

    /* the vendor passes [0x6451bc] for directory/search_delimiters/suffix —
     * AUDIT 2026-12-18: that is a loader-bound global .got entry for the UND
     * OBJECT QString::null (not a "permanently-zero trap slot"), so the
     * vendor passes exactly the QString::null defaults used here.
     * The path itself: qpeDir() + QString("i18n/") + fromLatin1(locale())
     * (a SECOND locale() call — the profile shows 2) + fromLatin1("/libnmui.qm"),
     * via the (QString,QString) operator+ overload (copy ctor + +=, three
     * temporaries). libnmui.qm does not exist in the firmware's i18n dirs. */
    QTranslator tr(0, 0);
    tr.load(QPEApplication::qpeDir() + QString("i18n/")
            + QString::fromLatin1(QTextCodec::locale())
            + QString::fromLatin1("/libnmui.qm"),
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
            /* FILE_EXTENDED_NAME = ".vle" (vlfile.cpp static-init; the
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
