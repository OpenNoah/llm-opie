// gbcplayer: gnuboy 1.0.3 with a window of its own. Started by gameplatform with the path of a game.
#include <qpe/qpeapplication.h>
#include <qobjectlist.h>
#include <stdio.h>
#include "gamewnd.h"

extern "C" int gnuboy_main(int argc, char **argv);

static int unused1;
static int unused2;

int main(int argc, char **argv)
{
    QPEApplication app(argc, argv);
    QString file(argv[1]);
    CGameWnd wnd(file.latin1());
    app.setMainWidget(&wnd);
    wnd.showFullScreen();
    QPEApplication::grabKeyboard();
    app.processEvents();
    fprintf(stderr, "qpe_run\n");
    unused1 = 0;
    unused2 = 0;
    gnuboy_main(argc, argv);
    fprintf(stderr, "qpe_exit\n");
    QPEApplication::grabKeyboard();
    qApp->processEvents();
    QPEApplication::ungrabKeyboard();
    QApplication::exit(0);
    return 0;
}
