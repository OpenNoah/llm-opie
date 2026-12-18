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
        CalButton((unsigned int)(int)t2);
        return;
    }
    iCalCurKey = -1;
}

/* ---- ScicalProgram (vendor, C++ linkage): the application entry point ----
 * QPEApplication, the gbk codec, the translator (the locale file libcalc_<locale>.qm under
 * OPIEDIR/i18n/<locale>/; the locale's codeset is dropped when the file is not found), and the
 * main window NK2Calculator "mainWindow" (320 x 240, shown maximised).
 */
int ScicalProgram(int argc, char **argv)
{
    int ac = argc;
    QPEApplication app(ac, argv, QApplication::GuiClient);
    QTextCodec *codec = QTextCodec::codecForName("gbk", 0);
    app.setDefaultCodec(codec);

    QTranslator translator(0, 0);
    QString loc = QString(QTextCodec::locale());

    QString strPath = scical_i18n_dir + loc;
    QString strPathSep = strPath + QString::fromLatin1("/");
    QString strName = scical_i18n_base + loc + QString::fromLatin1(".qm");
    cout << "strPath = " << strPathSep.latin1() << endl;
    cout << "strName = " << strName.latin1() << endl;

    int loaded = 0;
    QString full = strPathSep + strName;
    if (!QFile::exists(full)) {
        int dot = loc.findRev(QString::fromLatin1("."), -1, TRUE);
        if (dot >= 0) {
            QString loc2 = loc.left(dot);
            QString p2 = scical_i18n_dir + loc2;
            p2 += QString::fromLatin1("/");
            QString n2 = scical_i18n_base + loc2 + QString::fromLatin1(".qm");
            strPathSep = p2;
            strName = n2;
            loaded = translator.load(strName, strPathSep, QString::null, QString::null);
        }
    } else {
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
