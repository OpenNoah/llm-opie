// ChineseSearch (语文搜学, "Chinese Search"): reads the vendor's packs for Chinese lessons (*.ssl).
// main(): the vendor's integrity gate (as in the VL* apps: syscall 4322, which the
// device's kernel does not have, so the vendor binary always stops at "decode bad"),
// then the translators and the pack selector, or the pack given on the command line.
//
// Reconstructed from the ChineseSearch binary.

#include <qpe/qpeapplication.h>
#include <qtranslator.h>
#include <qtextcodec.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "csbookselector.h"

// The integrity check's input and expected output (48 bytes and a NUL each; the same blobs as in
// the VL* apps).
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

// The failure banner (the vendor's strings, typos included).
static inline void warnExit(int code)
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
#ifdef NOAH_HOST_PORT
    extern bool noahReturnIsEnter;      // libqpe: Return is the device's OK key
    noahReturnIsEnter = true;
#endif
#ifndef HB_NO_DECODE_GATE       // as in HandBookcase
    char buf[56];       // 48 used (the vendor's frame has room for 53 to 56)
    int code;
    char *p;            // keeps s_checkExpect in .data, as the vendor has it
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
bad:
        warnExit(code);
    }
    puts("cmp ok");
#endif
    {
        QPEApplication app(argc, argv, QApplication::GuiClient);

        QTranslator capTr(0, 0);
        capTr.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale()
                   + "/libCaptureWord.so.qm", QString::null, QString::null, QString::null);
        app.installTranslator(&capTr);
        QTranslator appTr(0, 0);
        appTr.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale()
                   + "/ChineseSearch.qm", QString::null, QString::null, QString::null);
        app.installTranslator(&appTr);
        QTranslator txtTr(0, 0);
        txtTr.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale()
                   + "/libTxtView.so.qm", QString::null, QString::null, QString::null);
        app.installTranslator(&txtTr);
        app.setDefaultCodec(QTextCodec::codecForName("GB18030", 0));

        int rc;
        if (app.argc() < 2) {
            CSBookSelector *w = new CSBookSelector();
            app.setMainWidget(w);
            w->showMaximized();
            rc = app.exec();
            delete w;
        } else {
            puts(app.argv()[1]);
            rc = CSBookSelector::directShowMainWindow(app.argv()[1]) == 0;
        }
        return rc;
    }
}
