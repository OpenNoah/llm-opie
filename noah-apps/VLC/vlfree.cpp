#include <qapplication.h>
#include "vldeps.h"
#include "vlcpub.h"
#include "vlcmainwindow.h"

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
                        "\xbb\xaf\xd1\xa7\xca\xb5\xd1\xe9\xca\xd2/"
#define GBK_PICDIR      "/mnt/UsrDisk/\xd3\xe9\xc0\xd6/" \
                        "\xb5\xe7\xd7\xd3\xcf\xe0\xb2\xe1/"


QString PICS_PATH = QString(getenv("OPIEDIR")) + "/pics/np1000/VLC/";
int g_bLoadYpFcsOK;     /* the reagent and equation files were loaded */
QString HELP_PATH_NAME = QString(getenv("OPIEDIR")) + "/help/zh_CN/html/VLC/VLC.html";
QString VLC_DEFAULT_DIR = QTextCodec::codecForName("GBK")->toUnicode(GBK_DEFAULTDIR);
QString VLC_PICTURE_DIR = QTextCodec::codecForName("GBK")->toUnicode(GBK_PICDIR);
QString VLC_TEMP_DIR = QTextCodec::codecForName("GBK")->toUnicode("/tmp/vlc/");
QString FILE_EXTENDED_NAME = ".vlc";
QString CONFIG_PATH = "/mnt/Settings/VLC/";
QString DATA_PATH = "/mnt/Data/VLC/";
QString CONFIG_NAME = "vlcdata.conf";

extern VLCMainWindow* g_pMainWindow;

void showMainWindow(const char* path)
{
    QWidget* parent = qApp->activeWindow();
    if (!parent)
        parent = qApp->focusWidget();
    if (!parent)
        parent = qApp->mainWidget();
    if (path) {
        /* new(552) VLCMainWindow(path, parent, 0) —
         * C1EPKcP7QWidgetS1_ with S1_ = PKc → (char*, QWidget*, char*) */
        g_pMainWindow = new VLCMainWindow(path, parent, (char*)0);
    } else {
        /* C1EP7QWidgetPKc → (QWidget* parent, char* name=0) */
        g_pMainWindow = new VLCMainWindow(parent, (char*)0);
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
    noahMakeDirs(VLC_DEFAULT_DIR);
    noahMakeDirs(VLC_TEMP_DIR);
    noahMakeDirs(CONFIG_PATH);
#else
    /* The codec is looked up once per directory (three calls in the
     * vendor). */
    QCString s = QTextCodec::codecForName("GBK", 0)->fromUnicode(VLC_DEFAULT_DIR);
    char buf[504];
    sprintf(buf, "mkdir -p %s", s.data());
    system(NOAH_SHELL_C( buf ));
    s = QTextCodec::codecForName("GBK", 0)->fromUnicode(VLC_TEMP_DIR);
    sprintf(buf, "mkdir -p %s", s.data());
    system(NOAH_SHELL_C( buf ));
    s = QTextCodec::codecForName("GBK", 0)->fromUnicode(CONFIG_PATH);
    sprintf(buf, "mkdir -p %s", s.data());
    system(NOAH_SHELL_C( buf ));
#endif
}
