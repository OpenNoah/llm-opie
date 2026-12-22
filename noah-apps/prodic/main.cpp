/*
 * main.cpp: prodic (专业词典), the reader of the subject dictionaries (*.dic):
 * the shared state, the translators, the pronunciation engines and the start
 * window: the list of the installed dictionaries, or the query window when
 * started with a dictionary file.
 *
 * Reconstructed from the vendor binary.
 */
#include <stdlib.h>
#include <qfileinfo.h>      /* not used; gcc's code for main() depends on the number of
                               declarations before it (notes 21) */
#include <qstringlist.h>
#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/qpeapplication.h>
#include "netglobal.h"
#include "querymain.h"
#include "list.h"
#include "speakword.h"
#include "tts.h"

QString g_NET_Opie_Path = getenv("OPIEDIR");
QString g_NET_Opie_Pic_Path = g_NET_Opie_Path + QString("");
QString g_NET_Opie_Data_Path = g_NET_Opie_Path + QString("/data/");
unsigned int g_NET_dwWordIndex;
bool g_bCanSpeak;
bool g_bCanTTSSpeak;
unsigned short m_wFontSize;
QString g_strCaption("");
bool g_engine;

/* The vendor binary does not export the names of these two (ours). */
static void initSpeak()
{
    QString path = g_NET_Opie_Path + QString("/data/");
    if (Speakword_Init(path.ascii()) == 0)
        g_bCanSpeak = FALSE;
    else
        g_bCanSpeak = TRUE;
    QString resource = g_NET_Opie_Path + QString("/data/tts/") + QString("Resource.dat");
    if (TTS_Init(resource.ascii()) != 0)
        g_bCanTTSSpeak = FALSE;
    else
        g_bCanTTSSpeak = TRUE;
}

static void finalSpeak()
{
    TTS_Uninit();
    Speakword_Final();
}

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv, QPEApplication::GuiClient);
    a.setDefaultCodec(QTextCodec::codecForName("gb2312"));

    QTranslator tUi(0, 0);
    QTranslator tRead(0, 0);
    QTranslator tCapture(0, 0);
    QTranslator tStudy(0, 0);
    tUi.load(g_NET_Opie_Path + QString("/i18n/") + QTextCodec::locale() + "/libnmui.qm");
    tRead.load(g_NET_Opie_Path + QString("/i18n/") + QTextCodec::locale() + "/libreadafter.so.qm");
    tCapture.load(g_NET_Opie_Path + QString("/i18n/") + QTextCodec::locale() + "/libCaptureWord.so.qm");
    tStudy.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libStudyEngine.so.qm");
    a.installTranslator(&tUi);
    a.installTranslator(&tRead);
    a.installTranslator(&tCapture);
    a.installTranslator(&tStudy);
    initSpeak();

    int ret;
    if (argc == 2) {
        QString path = QTextCodec::codecForLocale()->toUnicode(argv[1]);
        QStringList list = QStringList::split(QString("/"), path);
        QString name = list.last();
        list = QStringList::split(QString("."), name);
        name = list.first();
        int length = name.length();
        if (length >= 7) {
            g_strCaption = name.left(5);
            g_strCaption += QObject::tr("...");
        } else {
            g_strCaption = name;
        }
        NETQueryMain *w = new NETQueryMain(path, 0, "Initial", 0);
        w->move(-1, -1);
        w->show();
        ret = a.exec();
        finalSpeak();
    } else {
        NETList w(0, "Catalog", 0);
        w.move(-1, -1);
        w.show();
        a.setMainWidget(&w);
        ret = a.exec();
        finalSpeak();
    }
    return ret;
}
