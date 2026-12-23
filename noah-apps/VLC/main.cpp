/* VLC (化学实验室, the chemistry lab): main. The integrity gate is VLE's; the np1501 kernel's
 * syscall 4322 decodes the 48 bytes. */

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
#include "vlcmainwindow.h"
#include "vlcpub.h"
#include "vlmainwnd.h"
#include "vlcdata.h"

/* vlfree.cpp */
extern QString VLC_DEFAULT_DIR;
extern QString VLC_TEMP_DIR;
extern QString FILE_EXTENDED_NAME;
extern QString CONFIG_PATH;
extern int g_bLoadYpFcsOK;

void createDefautDir();

/* The NK2 picture directory every unit with NK2 headers gets (unused here). */

VLCMainWindow *g_pMainWindow;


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
#ifndef VL_NO_DECODE_GATE       /* host builds: no syscall 4322, see VLO's main */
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

    QTranslator tr(0, 0);
    tr.load(QPEApplication::qpeDir() + QString("i18n/")
            + QTextCodec::locale() + "/libnmui.qm",
            QString::null, QString::null, QString::null);
    app.installTranslator(&tr);

    g_bLoadYpFcsOK = 0;
    all_yp_count = 0;
    all_fcs_count = 0;
    memset(all_fcs, 0, sizeof(all_fcs));
    memset(all_yp, 0, sizeof(all_yp));

    int rc = 0;
    if (app.argc() < 2) {
        VLMainWnd w(0, "vlmainwnd");           /* ctor(QWidget*, const char*) */
        qApp->setMainWidget(&w);
        w.showMaximized();
        rc = app.exec();
    } else {
        QTextCodec *gbk = QTextCodec::codecForName("GBK", 0);
        QString s = gbk->toUnicode(app.argv()[1]);
        if (s.right(4) == FILE_EXTENDED_NAME) {
            /* FILE_EXTENDED_NAME = ".vlc" (vlfree.cpp static-init; the
             * courseware extension) */
            VLCMainWindow *w = new VLCMainWindow(app.argv()[1], 0, 0);
            g_pMainWindow = w;
            app.setMainWidget(w);
            g_pMainWindow->showMaximized();
            rc = app.exec();
        } else {
            VLMainWnd w(app.argv()[1], 0, 0);  /* ctor(const char*, QWidget*, char*) */
            qApp->setMainWidget(&w);
            w.showMaximized();
            rc = app.exec();
        }
    }

    for (int i = 0; i < all_fcs_count; i++) {
        if (all_fcs[i]) {
            delete all_fcs[i];
            all_fcs[i] = 0;
        }
    }
    for (int i = 0; i < all_yp_count; i++) {
        if (all_yp[i]) {
            delete all_yp[i];
            all_yp[i] = 0;
        }
    }
    if (g_pMainWindow) {
        delete g_pMainWindow;
        g_pMainWindow = 0;
    }
    return rc;
}
