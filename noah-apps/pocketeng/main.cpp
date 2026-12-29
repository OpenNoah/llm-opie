#include <fcntl.h>
#include <qmessagebox.h>
#include <qpe/qpeapplication.h>
#include <qtextcodec.h>
#include <speakword.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "MainEntryControl.h"
#include "PLObject.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahstage.h>
#endif

int main(int argc, char **argv)
{
    QPEApplication app(argc, argv);
    app.grabKeyboard();
    app.setDefaultCodec(QTextCodec::codecForName("gbk"));
#ifdef NOAH_HOST_RESIZE
    NOAH_STAGE(320, 240)
#endif
#ifndef NOAH_HOST_PORT                  // sound is shared here
    int fd = open("/dev/dsp", O_WRONLY, 0);
    if (fd == -1) {
        QMessageBox box(QObject::tr("声音设备被占用"), QObject::tr("无法运行口袋英语。\n请关闭其他声音播放程序后再运行此程序。"),
                        QMessageBox::NoIcon, QMessageBox::Yes | QMessageBox::Default, 0, 0);
        box.exec();
        return 0;
    }
    close(fd);
#endif
    Speakword_Init("/opt/QtPalmtop/data/");
    // Their constructors set the global pointers
    SqliteDAOFactory daoFactory;
    SqliteGenericFactory genericFactory;
    AccountDAO *dao = daoFactory.createProductAccountDAO();
    if (dao == 0) {
        printf("%s,%d\n", __PRETTY_FUNCTION__, 70);
        exit(1);
    }
    List<Account> *accounts = dao->getAllAccounts();
    if (accounts == 0) {
        Account *account = dao->createAccount("default");
        if (account == 0) {
            printf("%s,%d\n", __PRETTY_FUNCTION__, 82);
            exit(1);
        }
        account->login();
        accounts = new List<Account>;
        accounts->list->append(account);
    } else {
        Account *account = accounts->list->first();
        account->login();
    }
    delete dao;
    MainEntryControl *control = new MainEntryControl;
    control->showView();
    app.exec();
    delete control;
    delete accounts;
    Speakword_Final();
    printf("end of main@%s,LINE %d\n", __PRETTY_FUNCTION__, 122);
    return 0;
}
