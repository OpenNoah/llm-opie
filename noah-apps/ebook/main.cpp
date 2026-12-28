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

#ifdef NOAH_HOST_PORT
extern bool noahReturnIsEnter;          // libqpe: Return is the device's OK key
#endif

#ifdef NOAH_HOST_PORT
// The windows are deleted when their events are done, not in one of them
static int ebRun(QPEApplication &app)
{
    int r = app.exec();
    delete WndController::Instance();
    return r;
}
#else
#define ebRun(app) app.exec()
#endif

int main(int argc, char **argv)
{
#ifdef NOAH_HOST_PORT
    noahReturnIsEnter = true;
#endif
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
        return ebRun(app);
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
#ifndef __mips__
    if (strlen(argv[1]) > 255)
        return 1;
#endif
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
#ifdef NOAH_HOST_PORT             // the list is a window of its own here
    WndController::Instance()->GetWnd(WND_FILESELECT)->hide();
#endif
    WndController::Instance()->SetActiveWndAndBackupSelf(WND_READ);
    return ebRun(app);
}

