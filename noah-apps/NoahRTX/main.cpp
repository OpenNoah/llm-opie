#include <qpe/qpeapplication.h>

#include <qtextcodec.h>
#include <qtranslator.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "nk2pub.h"
#include "rtxmainwnd.h"

// The check at the start: the kernel's call 4322 has to turn the first table into the second.
// Compared through a pointer, as with vl_check_expect[i] gcc puts the table into .rodata.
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

#ifdef NOAH_HOST_PORT
extern bool noahReturnIsEnter;          // libqpe: Return is the device's OK key
#endif

int main(int argc, char **argv)
{
#ifdef NOAH_HOST_PORT
    noahReturnIsEnter = true;
#else
    char buf[56];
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
        vl_warn_exit(code);
    }
    puts("cmp ok");
#endif

    QPEApplication app(argc, argv, QApplication::GuiClient);
    if (QString(QTextCodec::locale()).contains("zh_CN"))
        app.setDefaultCodec(QTextCodec::codecForName("GBK"));
    QPEApplication::grabKeyboard();

    QTranslator trans(0);
    trans.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libnmui.qm",
               QString::null, QString::null, QString::null);
    app.installTranslator(&trans);

    RTXMainWnd wnd;
    qApp->setMainWidget(&wnd);
    wnd.showMaximized();
    return app.exec();
}
