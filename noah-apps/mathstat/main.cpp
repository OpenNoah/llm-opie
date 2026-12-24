// bin/mathstat, 数学统计: the statistics table of libdms as a program of its own.
//
//   mathstat             empty table
//   mathstat FILE        open FILE (*.dst)
//   mathstat X FILE      the same; the first argument is not used
//
// Reconstructed from bin/mathstat.

#include <iostream>     // RE: not used; before the Qt headers, or .text differs
#include <qpe/qpeapplication.h>
#include <qtranslator.h>
#include <qtextcodec.h>
#include "dmspublic.h"
#include "dmsstattable.h"

int main(int argc, char **argv)
{
    QPEApplication app(argc, argv);
    app.setDefaultCodec(QTextCodec::codecForName("GBK"));

    QTranslator *translator = new QTranslator(qApp);
    QString path = QPEApplication::qpeDir() + "i18n/" + QTextCodec::locale() + "/libnmui.qm";
    if (translator->load(path)) {
        qDebug((path + " installed====").latin1());
        app.installTranslator(translator);
    } else {
        qDebug((path + "!!!!!!!!!").latin1());
        delete translator;
    }

    QString fileName = "";
    if (argc == 2)
        fileName = argv[1];
    else if (argc == 3)
        fileName = argv[2];

    int ret;
    DMSStatTable *w = new DMSStatTable(0, "DMSStatTable");
    if (w) {
        if (fileName != "")
            w->ReadDataFromFile(fileName);
        app.setMainWidget(w);
        w->showMaximized();
        w->showTable(false);
        ret = app.exec();
        delete w;
        return ret;
    }
    return -1;
}
