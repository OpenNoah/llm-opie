#include <qpe/qpeapplication.h>
#include <qtextcodec.h>
#include <qtranslator.h>
#include <string.h>
#include "avtglobal.h"
#include "mainwnd.h"
#include "pkgselector.h"

/* The program is started through links with these names */
const char *pAVTAPPName[SUBJECTS] = {
    "AVTeachchinese", "AVTeachmath", "AVTeachenglish", "AVTeachphysics", "AVTeachchymistry"
};

int main(int argc, char *argv[])
{
    if (argc == 1) {
        for (int i = 0; i < SUBJECTS; i++) {
            if (strstr(argv[0], pAVTAPPName[i])) {
                SetCurrentSubjectID(i);
                break;
            }
        }
    } else if (argc > 1) {
        if (strstr(argv[1], "--subject=")) {
            for (int i = 0; i < SUBJECTS; i++) {
                if (strstr(argv[1], GetSubjectName_EN(i))) {
                    SetCurrentSubjectID(i);
                    break;
                }
            }
            if (argc > 2 && !strstr(argv[2], "-qws"))
                gs_strDirectOpenFileURL = QTextCodec::codecForName("GBK")->toUnicode(argv[2]);
        } else if (!strstr(argv[1], "-qws")) {
            for (int i = 0; i < SUBJECTS; i++) {
                if (strstr(argv[1], AVT_GetTextPackageExt(i))) {
                    SetCurrentSubjectID(i);
                    break;
                }
            }
            gs_strDirectOpenFileURL = QTextCodec::codecForName("GBK")->toUnicode(argv[1]);
        }
    }

    QPEApplication app(argc, argv);
    if (QString(QTextCodec::locale()).contains("zh_CN"))
        app.setDefaultCodec(QTextCodec::codecForName("GBK"));
    QTranslator translator(0);
    translator.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libCaptureWord.so.qm");
    app.installTranslator(&translator);
    if (GetCurrentSubjectID() == SUBJECTS) {
        MainWnd w;
        qApp->setMainWidget(&w);
        w.showMaximized();
        return app.exec();
    } else {
        PKGSelector w(GetCurrentSubjectID(), 0, "pkgselector");
        qApp->setMainWidget(&w);
        w.showMaximized();
        return app.exec();
    }
}
