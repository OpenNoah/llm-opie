/*
 * main.cpp: newstandard (新课标), the new curriculum standard English
 * dictionary: the shared state, the translators and the start window.
 * Started with -EXT (by the dictionary query service) it shows no window;
 * NKBListener opens the entry window for the queried entry.
 *
 * Reconstructed from the vendor binary.
 */
#include <stdlib.h>
#include <string.h>
#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/qpeapplication.h>
#include "nkbglobal.h"
#include "querymain.h"
#include "listener.h"

QString g_NKB_Opie_Path = getenv("OPIEDIR");
QString g_NKB_Opie_Pic_Path = g_NKB_Opie_Path + QString("");
QString g_NKB_Opie_Data_Path = g_NKB_Opie_Path + QString("/data/");
bool g_NKB_bQueryFlag;
bool g_bCanSpeak;
bool g_bCanTTSSpeak;
unsigned short m_wFontSize;
unsigned int g_NKB_dwWordIndex;
QWidget *g_pDispParent;
/* The vendor has a global of 4 bytes here that nothing uses: a global without
   references is not in the dynamic symbol table, so neither its name nor its
   type is known. */
int g_nkbUnused;
NKBDisplay *g_pDisplay;
bool g_bInitEngine = TRUE;

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv, QPEApplication::GuiClient);
    NKBListener listener;
    a.setDefaultCodec(QTextCodec::codecForName("gb2312"));

    QTranslator tUi(0, 0);
    QTranslator tRead(0, 0);
    QTranslator tCapture(0, 0);
    QTranslator tStudy(0, 0);
    tUi.load(g_NKB_Opie_Path + QString("/i18n/") + QTextCodec::locale() + "/libnmui.qm");
    tRead.load(g_NKB_Opie_Path + QString("/i18n/") + QTextCodec::locale() + "/libreadafter.so.qm");
    tCapture.load(g_NKB_Opie_Path + QString("/i18n/") + QTextCodec::locale() + "/libCaptureWord.so.qm");
    tStudy.load(g_NKB_Opie_Path + QString("/i18n/") + QTextCodec::locale() + "/libStudyEngine.so.qm");
    a.installTranslator(&tUi);
    a.installTranslator(&tRead);
    a.installTranslator(&tCapture);
    a.installTranslator(&tStudy);

    if (argc == 2 && strcmp(argv[1], "-EXT") == 0)
        return a.exec();
    g_NKB_bQueryFlag = FALSE;
    NKBQueryMain w(0, "Initial", 0);
    w.move(-1, -1);
    w.show();
    return a.exec();
}
