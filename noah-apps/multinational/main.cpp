/*
 * main.cpp: 多国语 (multinational) start-up: the list of the dictionaries;
 * with -EXT (started by the dictionary query service) only the receiver; with
 * a data file (*.lan) as the argument its input window.
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/qpeapplication.h>
#include <qpe/noahrootfs.h>
#include "cdictlistwnd.h"
#include "cextmsg.h"
#include "cinputwnd.h"
#include "mulengine.h"
#include "mulglobal.h"

void MessageOutput(QtMsgType type, const char *msg)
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
        break;
    }
}

/* Opens the input window for the data file. (The function's name is ours: gcc
   put it into main.) */
static void ShowFile(char *file)
{
    /* Vendor quirks: fopen is not checked, and the file is closed only if its
       id is unknown. */
    int version = 0;
    int id = 0;
    char magic[256];
    char name[256];
    memset(magic, 0, sizeof(magic));
    memset(name, 0, sizeof(name));
    FILE *fp = fopen(NOAH_PATH_C(file), "rb");
#ifdef NOAH_HOST_PORT
    if (!fp)
        return;
#endif
    fseek(fp, 0, SEEK_SET);
    fread(magic, 4, 1, fp);
    if (strcmp(magic, "dict") == 0) {
        fread(&version, 4, 1, fp);
        if (version == 0) {
            fseek(fp, 0x40, SEEK_SET);
            fread(&id, 1, 1, fp);
            if (id >= MUL_CHI_JPN && id <= MUL_GER_CHI) {
                memset(name, 0, sizeof(name));
                switch (id) {
                case MUL_CHI_JPN:
                    strcpy(name, "汉日词典");
                    break;
                case MUL_JPN_CHI:
                    strcpy(name, "日汉词典");
                    break;
                case MUL_CHI_KOR:
                    strcpy(name, "汉韩词典");
                    break;
                case MUL_KOR_CHI:
                    strcpy(name, "韩汉词典");
                    break;
                case MUL_CHI_RUS:
                    strcpy(name, "汉俄词典");
                    break;
                case MUL_RUS_CHI:
                    strcpy(name, "俄汉词典");
                    break;
                case MUL_CHI_FRE:
                    strcpy(name, "汉法词典");
                    break;
                case MUL_FRE_CHI:
                    strcpy(name, "法汉词典");
                    break;
                case MUL_CHI_GER:
                    strcpy(name, "汉德词典");
                    break;
                case MUL_GER_CHI:
                    strcpy(name, "德汉词典");
                    break;
                default:
                    fclose(fp);
                    return;
                }
                QString caption = QTextCodec::codecForName("gbk")->toUnicode(name);
                QString path(file);
                CInputWnd *w = new CInputWnd(0, "Initial", Qt::WType_TopLevel | Qt::WStyle_Dialog, TRUE);
                w->show(path, id, caption);
            } else {
                fclose(fp);
            }
        }
    }
}

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
    InitGlobalDir();
    qInstallMsgHandler(MessageOutput);
    a.setDefaultCodec(QTextCodec::codecForName("gbk"));
    QTranslator tReadAfter(0);
    QTranslator tCapture(0);
    tReadAfter.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libreadafter.so.qm");
    tCapture.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libCaptureWord.so.qm");
    a.installTranslator(&tReadAfter);
    a.installTranslator(&tCapture);
    if (InitDataEngeine() == 0)
        UnInitDataEngeine();
    int ret;
    if (argc == 2) {
        char *arg = argv[1];
        if (strcmp(arg, "-EXT") == 0) {
            CExtMsg ext;
            ext.m_bUnused = TRUE;
            printf("longman waiting for query message....\n");
            ret = a.exec();
        } else {
            ShowFile(arg);
            ret = a.exec();
        }
    } else {
        static CDictListWnd w(0, "Catalog", Qt::WType_TopLevel | Qt::WStyle_Dialog, TRUE);
        w.show();
        ret = a.exec();
    }
    UnInitDataEngeine();
    return ret;
}
