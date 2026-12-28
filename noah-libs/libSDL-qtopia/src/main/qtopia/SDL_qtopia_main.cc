
/* Include the SDL main definition header */
#include "SDL_main.h"
#include <stdlib.h>
#include <unistd.h>
#ifdef main
#undef main
#endif
#ifdef QWS
#include <qpe/qpeapplication.h>
#include <qapplication.h>
#include <qpe/qpeapplication.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <qtextcodec.h>
#include "libpassword.h"

// Workaround for OPIE to remove taskbar icon. Also fixes
// some issues in Qtopia where there are left-over qcop files in /tmp/.
// I'm guessing this will also clean up the taskbar in the Sharp version
// of Qtopia.
static inline void cleanupQCop() {
  QString appname(qApp->argv()[0]);
  int slash = appname.findRev("/");
  if(slash != -1) {  appname = appname.mid(slash+1); }
  QString cmd = QPEApplication::qpeDir() + "bin/qcop QPE/System 'closing(QString)' '"+appname+"'";
  system(cmd.latin1());
  cmd = "/tmp/qcop-msg-"+appname;
  unlink(cmd.latin1());
}

static QPEApplication *app;
#endif

extern int SDL_main(int argc, char *argv[]);

int main(int argc, char *argv[])
{
#ifdef QWS
  // This initializes the Qtopia application. It needs to be done here
  // because it parses command line options.
  app = new QPEApplication(argc, argv);
  // vendor: the text of the password window is GB2312
  QTextCodec *codec = app->defaultCodec();
  app->setDefaultCodec(QTextCodec::codecForName("gb2312"));
  printf(" ----SDL_main ------111 %s \n ", argv[0]);
  // vendor: sfcplayer is started by its launcher, which has asked already
  if (strcmp(argv[0], "sfcplayer") != 0) {
    printf(" ----SDL_main ------22222 %s \n ", argv[0]);
    if (!judgePassword(GamePassword, 0)) {
      printf(" ----SDL_main ------33333 %s \n ", argv[0]);
      return 0;
    }
  }
  app->setDefaultCodec(codec);
  printf(" ----SDL_main ------44444 %s \n ", argv[0]);
  QWidget dummy(0, 0, Qt::WStyle_Customize);
  app->showMainWidget(&dummy);
  dummy.setBackgroundColor(Qt::black);
  dummy.showFullScreen();
  atexit(cleanupQCop);
#endif
  // Exit here because if return is used, the application
  // doesn't seem to quit correctly.
  exit(SDL_main(argc, argv));
}
