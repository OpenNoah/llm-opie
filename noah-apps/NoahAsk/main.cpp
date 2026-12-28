// NoahAsk (数理化搜学): main(), with the integrity check of the vendor's study programs (system
// call 4322, which the device's kernel does not have: see ../HandBookcase/main.cpp).
// Started with the name of a package it searches in that one, otherwise the packages are shown.

#include <iostream>
#include <qpe/qpeapplication.h>
#include <qtextcodec.h>
#include <qtranslator.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "askpublic.h"
#include "ekqmsgwindow.h"
#include "mainwindow.h"
#include "selectpkg.h"

// The check's input and expected output, 48 bytes and a NUL each (the same as in HandBookcase).
static char s_checkSrc[49] = {
    0xe9, 0xa6, 0x75, 0x73, 0x00, 0xba, 0x1e, 0xb6, 0xf8, 0x8b, 0x8b, 0xd2,
    0xa6, 0xce, 0x8a, 0x47, 0xd3, 0x95, 0x95, 0xff, 0x55, 0x41, 0x38, 0xf5,
    0x94, 0x01, 0x89, 0xda, 0xdb, 0xaa, 0x01, 0x79, 0xd4, 0xc2, 0x05, 0xcc,
    0xf4, 0x55, 0x71, 0x13, 0xbd, 0x7f, 0x38, 0x59, 0x55, 0x4a, 0x3f, 0xaa
};
static char s_checkExpect[49] = {
    0x2b, 0x39, 0xd9, 0x1b, 0x6b, 0x83, 0xe2, 0x06, 0x04, 0x43, 0x4a, 0x73,
    0x74, 0xd4, 0x79, 0xe8, 0xd5, 0x7d, 0x29, 0xb1, 0xf0, 0x34, 0x9b, 0x67,
    0xe5, 0xcb, 0xd4, 0xf7, 0x81, 0x12, 0xb6, 0x2c, 0x4b, 0x90, 0x47, 0x37,
    0x94, 0xa9, 0x3d, 0x98, 0x6c, 0x87, 0x0d, 0x60, 0xdc, 0x06, 0x49, 0xb2
};

int main(int argc, char **argv)
{
#ifdef __mips__
    char buf[56];       // 48 used
    int code;
    char *p;
    memcpy(buf, s_checkSrc, 48);
    if (syscall(4322, buf, 48, 0) != 0) {
        puts("decode bad");
        code = 2;
        goto bad;
    }
    int i;
    p = s_checkExpect;
    for (i = 0; i < 48; i++)
        if (buf[i] != p[i])
            break;
    if (i < 48) {
        puts("cmp bad");
        code = 1;
        goto bad;
    }
    puts("cmp ok");
#endif
    {
        QPEApplication app(argc, argv, QApplication::GuiClient);
        qApp->setDefaultCodec(QTextCodec::codecForName("gbk"));
        QTranslator translator(0);
        translator.load("eask_cn", QPEApplication::qpeDir() + "i18n/zh_CN");
        app.installTranslator(&translator);
#ifdef NOAH_HOST_PORT           // a PC's Return key
        extern bool noahReturnIsEnter;
        noahReturnIsEnter = true;
        struct Clean
        {
            ~Clean()
            {
                noahRemove(qvTmp().left(qvTmp().length() - 1));
                noahRemove(noahUnpackBase("/tmp/noahask/"));
            }
        } clean;
#endif
        if (argc == 2) {
            FILE *f = fopen(argv[1], "rb");
            if (!f) {
                EKQMsgWindow w(QObject::tr("打开文件失败"), 2000);
                w.exec();
                return 0;
            }
            fclose(f);
            gs_eask_PackageSSL = QTextCodec::codecForName("GBK")->toUnicode(argv[1]);
            MainWindow w(0, "mainwindow");
            w.showMaximized();
            w.exec();
            unloadso();
            return 0;
        }
        SelectPkg w(0, "selectpkg");
        w.showMaximized();
        app.setMainWidget(&w);
        return app.exec();
    }
#ifdef __mips__
bad:
    puts("WARING!!!");
    puts("NO COPYRIGTH BY NOAH (www.noahedu.com) FROM 2007 TO 2010");
    puts("PLEASE CALL FANYOOU,A SKYPE ACCOUNT,YOU WILL GET SOME HELP.");
    puts("BY FANYOOU@126.COM SKYPE:FANYOOU");
    puts("2007-07-18");
    exit(code);
#endif
}
