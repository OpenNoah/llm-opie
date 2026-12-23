/*
 * libscical.so: the Qt-side C-level entry points: the static initialiser (OPIEDIR, the
 * translation path), scical_key_process_program (C++ linkage) and ScicalProgram (the
 * application entry point). The pure logic is in scical_calc.c.
 */
#include "scical_c.h"

#include <qstring.h>
#include <qpeapplication.h>
#include <qtranslator.h>
#include <qtextcodec.h>
#include <qfile.h>
#include <qapplication.h>
#include <stdlib.h>
#include <iostream>

#include "nk2calculator.h"

using std::cout;
using std::endl;

/* g_CJGS_Opie_Path: the OPIEDIR path (vendor static initialiser, FUN_000277c8). */
QString g_CJGS_Opie_Path;
/* the translation directory: OPIEDIR + "/i18n/" (vendor static block at gp-32740 + 0x1bf8). */
static QString scical_i18n_dir;
/* the translation file base name (vendor static block at gp-32740 + 0x1bfc: "libcalc_"). */
static QString scical_i18n_base;

static struct ScicalStaticInit {
    ScicalStaticInit()
    {
        /* RE: the vendor ran this as a static constructor (priority 1, key 0xffff). */
        const char *opie = getenv("OPIEDIR");
        g_CJGS_Opie_Path = QString(opie);
        scical_i18n_dir = QString(opie);
        scical_i18n_dir += QString("/i18n/");
        scical_i18n_base = QString("libcalc_");
    }
} scical_static_init_obj;


/* ---- scical_key_process_program (vendor, C++ linkage): one key of the scientific page ----
 * In the formula type (iCalType == 1) the key is translated and sent to FormulaButton (a
 * failed CalErr = -10 ends the key). Then the keys 0x1e, 0x20 and 0x21 also go to the button
 * path, through FormulaButton(0x2e) and CalButton. */
void scical_key_process_program(int key)
{
    int k = (int)(short)key;
    if (iCalType == 1) {
        short t = CalKeyTransC(k);
        k = (int)t;
        if ((signed char)_CalcErr < 0) {
            FormulaInit();
        } else {
            FormulaButton(k);
            if (_CalcErr == (char)-10) {
                iCalCurKey = -1;
                return;
            }
        }
    }
    unsigned int x = (unsigned int)(k - 0x20) & 0xffff;
    if ((signed char)_CalcErr < 0 || (x > 1 && k != 0x1e))
        return;
    FormulaButton(0x2e);
    short t2 = CalKeyTransC(key);
    if (_CalcErr != (char)-10) {
        CalButton((int)t2);
        return;
    }
    iCalCurKey = -1;
}

/* ---- ScicalProgram (vendor, C++ linkage): the application entry point ----
 * QPEApplication, the gbk codec, the translator (the locale file libcalc_<locale>.qm under
 * OPIEDIR/i18n/<locale>/; the locale's codeset is dropped when the file is not found), and the
 * main window NK2Calculator "mainWindow" (320 x 240, shown maximised).
 */
/* Not identical: only the stack slots of the QString temporaries differ. */
int ScicalProgram(int argc, char **argv)
{
    QPEApplication app(argc, argv, QApplication::GuiClient);   /* &argc: the vendor
                                                                 spills a0 to its arg slot */
    QTextCodec *codec = QTextCodec::codecForName("gbk", 0);
    app.setDefaultCodec(codec);

    QTranslator translator(0, 0);
    /* The vendor's shape (2026-12-18): the path strings live in an inner
     * scope that ends before the install test; on a miss, loc itself is
     * cut at the last '.', the two names are rebuilt in place, and one
     * load call serves both paths. */
    bool loaded = false;
    {
        QString loc = QString(QTextCodec::locale());
        QString strPathSep = scical_i18n_dir + loc + "/";
        QString strName = scical_i18n_base + loc + ".qm";
        cout << "strPath = " << strPathSep.latin1() << endl;
        cout << "strName = " << strName.latin1() << endl;

        bool found = QFile::exists(strPathSep + strName);
        if (!found) {
            int dot = loc.findRev(QString::fromLatin1("."), -1, TRUE);
            if (dot >= 0) {
                loc = loc.left(dot);
                strPathSep = scical_i18n_dir + loc + "/";
                strName = scical_i18n_base + loc + ".qm";
                found = true;
            }
        }
        if (found)
            loaded = translator.load(strName, strPathSep, QString::null, QString::null);
    }
    if (loaded) {
        qApp->installTranslator(&translator);
        qDebug("installTranslator success");
    }

    // Vendor: a stack object (direct showMaximized and ~NK2Calculator calls).
    NK2Calculator w(0, "mainWindow", 0, 0);
    w.setFixedSize(320, 240);
    w.showMaximized();
    app.setMainWidget(&w);
    return app.exec();
}
