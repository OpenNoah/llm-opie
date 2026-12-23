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
static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

VLCMainWindow *g_pMainWindow;


static char vl_check_src[48] = {
    0xe9, 0xa6, 0x75, 0x73, 0x00, 0xba, 0x1e, 0xb6, 0xf8, 0x8b, 0x8b, 0xd2,
    0xa6, 0xce, 0x8a, 0x47, 0xd3, 0x95, 0x95, 0xff, 0x55, 0x41, 0x38, 0xf5,
    0x94, 0x01, 0x89, 0xda, 0xdb, 0xaa, 0x01, 0x79, 0xd4, 0xc2, 0x05, 0xcc,
    0xf4, 0x55, 0x71, 0x13, 0xbd, 0x7f, 0x38, 0x59, 0x55, 0x4a, 0x3f, 0xaa
};
static char vl_check_expect[48] = {
    0x2b, 0x39, 0xd9, 0x1b, 0x6b, 0x83, 0xe2, 0x06, 0x04, 0x43, 0x4a, 0x73,
    0x74, 0xd4, 0x79, 0xe8, 0xd5, 0x7d, 0x29, 0xb1, 0xf0, 0x34, 0x9b, 0x67,
    0xe5, 0xcb, 0xd4, 0xf7, 0x81, 0x12, 0xb6, 0x2c, 0x4b, 0x90, 0x47, 0x37,
    0x94, 0xa9, 0x3d, 0x98, 0x6c, 0x87, 0x0d, 0x60, 0xdc, 0x06, 0x49, 0xb2
};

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
    int i;
    for (i = 0; i < 48; i++)
        if (buf[i] != vl_check_expect[i])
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
