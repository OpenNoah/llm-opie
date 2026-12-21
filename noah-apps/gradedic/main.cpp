/*
 * main.cpp: 分级词典 (gradedic) start-up: the GBK codec, the translators,
 * the dictionary data (Data/FenJDict.bin), then the start window with the
 * grade levels.
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/qpeapplication.h>
#include "gradeengine.h"
#include "gradeentrywnd.h"

/* After the font family of gradefont.h (included above): the vendor's
   static initialiser constructs that string first. */
GradeState g_tGrade;

void NM_MessageOutput(QtMsgType type, const char *msg)
{
    switch (type) {
    case QtDebugMsg:
        fprintf(stderr, "\033[42;37m XX-调试:\033[0m %s\n", msg);
        break;
    case QtWarningMsg:
        fprintf(stderr, "\033[43;37m XX-警告:\033[0m %s\n", msg);
        break;
    case QtFatalMsg:
        fprintf(stderr, "\033[41;37m XX-错误:\033[0m %s\n", msg);
        abort();
    }
}

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
    qInstallMsgHandler(NM_MessageOutput);
    a.setDefaultCodec(QTextCodec::codecForName("gbk"));

    QTranslator tNmui(0);
    tNmui.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libnmui.qm");
    a.installTranslator(&tNmui);
    QTranslator tReadAfter(0);
    tReadAfter.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libreadafter.so.qm");
    a.installTranslator(&tReadAfter);
    QTranslator tCapture(0);
    tCapture.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libCaptureWord.so.qm");
    a.installTranslator(&tCapture);
    QTranslator tGradedic(0);
    tGradedic.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/gradedic.qm");
    a.installTranslator(&tGradedic);
    QTranslator tStudy(0);
    tStudy.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libStudyEngine.so.qm");
    a.installTranslator(&tStudy);

    g_tGrade.opiePath = getenv("OPIEDIR");
    QString path = g_tGrade.opiePath + "/data/";
    path += QString("FenJDict.bin");
    if (GRADE_DictInit(path.ascii()) == 0)
        return -1;

    GRADEEntryWnd w(0, "Catalog", Qt::WType_TopLevel | Qt::WStyle_Dialog, FALSE);
    a.setMainWidget(&w);
    w.show();
    return a.exec();
}
