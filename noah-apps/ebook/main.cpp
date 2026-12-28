/*
 * main.cpp: ebook, the reader of .txt and .noh books. Shows the list of books, or opens
 * the book named by the first argument.
 *
 * Reconstructed from the vendor binary.
 */
#include <stdlib.h>
#include <string.h>
#include <qfile.h>
#include <qmessagebox.h>
#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/qpeapplication.h>
#include "ReadOperationWnd.h"
#include "WndController.h"

int main(int argc, char **argv)
{
    QPEApplication app(argc, argv);
    QTranslator nmui(qApp);
    if (nmui.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libnmui.qm"))
        app.installTranslator(&nmui);
    QTranslator captureWord(qApp);
    if (captureWord.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libCaptureWord.so.qm"))
        app.installTranslator(&captureWord);
    QTranslator ebook(0);
    QString dir = ((QString(getenv("OPIEDIR")) += QString("/")) += QString("i18n/")) + QTextCodec::locale();
    ebook.load(dir + "/ebook.qm");
    app.installTranslator(&ebook);
    if (argc == 1) {
        WndController::Instance()->SetActiveWnd(WND_FILESELECT);
        return app.exec();
    }
    QString name = QString::fromLocal8Bit(argv[1]);
    name = name.stripWhiteSpace();
    QFile file(name);
    if (file.size() == 0) {
        QMessageBox::information(0, QObject::tr("ErrorInfo"),
                                 QObject::tr("EmptyFile") + "\n" + QObject::tr("PleaseChooseAgain"),
                                 QObject::tr("Comfirm"));
        return 0;
    }
    T_FileInfo info;
    char bookPath[256];
    char bookName[256];
    memset(&info, 0, sizeof(info));
    memset(bookPath, 0, sizeof(bookPath));
    memset(bookName, 0, sizeof(bookName));
    info.name = bookName;
    info.path = bookPath;
    memset(info.path, 0, sizeof(bookPath));
    memset(info.name, 0, sizeof(bookName));
    int i = strlen(argv[1]);
    QString path(argv[1]);
    while (i--)
        if (argv[1][i] == '/')
            break;
    strcpy(info.path, path.left(i).ascii());
    strcpy(info.name, path.right(strlen(argv[1]) - i - 1).ascii());
    ReadOperationWnd *w = (ReadOperationWnd *)WndController::Instance()->GetWnd(WND_READ);
    w->TransferFileName(&info);
    WndController::Instance()->SetActiveWndAndBackupSelf(WND_READ);
    return app.exec();
}

