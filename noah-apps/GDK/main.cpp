// GDK (几何辞典): themes of geometry from packs (*.ssl), with points of knowledge, full-text search, favorites and drawings
// built up step by step. main(): the main window, for all packs or the one given on the command line.
//
// Reconstructed from the GDK binary.

#include <qpe/qpeapplication.h>
#include <qtextcodec.h>
#include "gdkpublic.h"
#include "gdkmainwindow.h"
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
extern bool noahReturnIsEnter;          // libqte
#endif

GDKMainWindow *g_pMainWindow = 0;

int main(int argc, char **argv)
{
    QPEApplication app(argc, argv, QApplication::GuiClient);
#ifdef NOAH_HOST_PORT
    noahReturnIsEnter = true;           // the PC's big key; the program knows the device's only
#endif
    app.setDefaultCodec(QTextCodec::codecForName("GBK"));
    if (app.argc() < 2)
        g_pMainWindow = new GDKMainWindow((QWidget *)0, 0);
    else
        g_pMainWindow = new GDKMainWindow(app.argv()[1], 0, 0);
    app.setMainWidget(g_pMainWindow);
    g_pMainWindow->showMaximized();
    int rc = app.exec();
    if (g_pMainWindow) {
        delete g_pMainWindow;
        g_pMainWindow = 0;
    }
#ifdef NOAH_HOST_PORT
    noahRemoveAll(gdkTmp());
#endif
    return rc;
}
