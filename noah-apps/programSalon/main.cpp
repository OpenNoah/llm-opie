// programSalon (编程天地)
#include <qpe/applnk.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>

#include <qcstring.h>
#include <qfile.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qtranslator.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "nk2config.h"
#include "nk2messagebox.h"
#include "programsalon.h"
#include "pscbrowser.h"
#include "psmainwnd.h"
#include "psreader.h"
#include "pstbrowser.h"

#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
extern bool noahReturnIsEnter;          // libqpe: Return is the device's OK key
#endif

#define GBK_QSTRING(s) QTextCodec::codecForName("GBK")->toUnicode(s)

QString PICS_PATH = QString(getenv("OPIEDIR")) + "/pics/np1000/programSalon/";
QString CONFIG_PATH = "/mnt/Settings/programSalon/";
QString CONFIG_NAME = "psconfig.conf";
QString DEFAULT_DIR = GBK_QSTRING("/mnt/UsrDisk/学习/编程天地/");
#ifdef NOAH_HOST_PORT
QString TEMP_DIR = noahUnpackBase("/tmp/programSalon/");        // begins with this process's number
#else
QString TEMP_DIR = "/tmp/programSalon/";
#endif
QString HEAD_LEAD_FILENAME = DEFAULT_DIR + GBK_QSTRING("使用向导.nwf");
QString GUIDE_FILENAME = DEFAULT_DIR + GBK_QSTRING("趣味导学.nwf");
QString DissertationIT_FILE = DEFAULT_DIR + GBK_QSTRING("专题IT.htm");
QString gs_projectExt = ".bdp";
QString gs_pstExt = ".pst";
QString gs_pscExt = ".psc";
QString BUTTON_STYLE = "macstylebutton";

class PSInit
{
public:
    PSInit()
    {
        createDefautDir();
        loadConfig();
    }
    ~PSInit()
    {
        saveConfig();
#ifdef NOAH_HOST_PORT
        noahRemoveAll(TEMP_DIR);        // the pictures of texts; the vendor leaves them
#endif
    }
};

static PSInit s_init;

void execNEPlayer(const char *path)
{
#ifdef NOAH_HOST_PORT           // also without the desktop
    AppLnk player(QPEApplication::qpeDir() + "apps2/undisplay/neplayer.desktop");
    if (player.isValid())
        Global::terminate(&player);
    if (noahCanExecute("neplayer"))
        noahLaunch("neplayer", GBK_QSTRING(path));
    return;
#endif
    AppLnk lnk(QPEApplication::qpeDir() + "apps2/undisplay/" + "neplayer.desktop");
    if (lnk.isValid()) {
        Global::terminate(&lnk);
        QString cmd = QString("%1######%2").arg(lnk.exec()).arg(GBK_QSTRING(path));
        Global::xxExecute(cmd, QString::null);
    } else {
        char buf[CMD_SIZE];
        memset(buf, 0, 500);
        sprintf(buf, "neplayer######%s", path);
        Global::xxExecute(GBK_QSTRING(buf), QString::null);
    }
}

static inline void vl_warn_exit(int code)
{
    puts("WARING!!!");
    puts("NO COPYRIGTH BY NOAH (www.noahedu.com) FROM 2007 TO 2010");
    puts("PLEASE CALL FANYOOU,A SKYPE ACCOUNT,YOU WILL GET SOME HELP.");
    puts("BY FANYOOU@126.COM SKYPE:FANYOOU");
    puts("2007-07-18");
    exit(code);
}

void execIE(const char *path)
{
#ifdef NOAH_HOST_PORT
    if (!noahLaunch("konqueror", GBK_QSTRING(path)))
        noahNotSupported();
#else
    AppLnk lnk(QPEApplication::qpeDir() + "apps2/nettrial/" + "01konqbrowser.desktop");
    if (lnk.isValid()) {
        Global::terminate(&lnk);
        QString cmd = QString("%1######%2").arg(lnk.exec()).arg(GBK_QSTRING(path));
        Global::xxExecute(cmd, QString::null);
    } else {
        char buf[CMD_SIZE];
        memset(buf, 0, 500);
        sprintf(buf, "konqueror######%s", path);
        Global::xxExecute(GBK_QSTRING(buf), QString::null);
    }
#endif
}

void loadConfig()
{
    QString file = CONFIG_PATH + CONFIG_NAME;
    NK2Config config(file);
    config.setGroup("OPTION");
    g_iPlayHead = config.readNumEntry("PlayHead", 1);
}

void saveConfig()
{
    QString file = CONFIG_PATH + CONFIG_NAME;
    NK2Config config(file);
    config.setGroup("OPTION");
    config.writeEntry("PlayHead", g_iPlayHead);
    config.write(QString::null);
}

// The name of a file as the user knows it: 本地磁盘\\...
QString logicDiskFileName(QString &name)
{
    static const char usrDisk[] = "/mnt/UsrDisk";
    static const char mmc[] = "/mnt/mmc";
    QString s = name;
    if (s.left(12) == usrDisk)
        s.replace(0, 12, GBK_QSTRING("本地磁盘"));
    else if (s.left(8) == mmc)
        s.replace(0, 8, GBK_QSTRING("存储卡"));
    s.replace(QRegExp("/"), "\\");
    return s;
}

void createDefautDir()
{
#ifdef NOAH_HOST_PORT
    noahMakeDirs(DEFAULT_DIR);
    noahMakeDirs("/tmp/programSalon");
    noahMakeDirs(CONFIG_PATH);
#else
    QCString dir = QTextCodec::codecForName("GBK")->fromUnicode(DEFAULT_DIR);
    char buf[CMD_SIZE];
    sprintf(buf, "test -d %s || mkdir -p %s", dir.data(), dir.data());
    system(buf);
    dir = QTextCodec::codecForName("GBK")->fromUnicode(TEMP_DIR);
    sprintf(buf, "test -d %s || mkdir -p %s", dir.data(), dir.data());
    system(buf);
    dir = QTextCodec::codecForName("GBK")->fromUnicode(CONFIG_PATH);
    sprintf(buf, "test -d %s || mkdir -p %s", dir.data(), dir.data());
    system(buf);
#endif
}

// The check at the start: the kernel's call 4322 has to turn the first table into the second.
// Compared through a pointer, as with vl_check_expect[i] gcc puts the table into .rodata.
static char vl_check_src[] =
    "\xe9\xa6\x75\x73\x00\xba\x1e\xb6\xf8\x8b\x8b\xd2"
    "\xa6\xce\x8a\x47\xd3\x95\x95\xff\x55\x41\x38\xf5"
    "\x94\x01\x89\xda\xdb\xaa\x01\x79\xd4\xc2\x05\xcc"
    "\xf4\x55\x71\x13\xbd\x7f\x38\x59\x55\x4a\x3f\xaa";
static char vl_check_expect[] =
    "\x2b\x39\xd9\x1b\x6b\x83\xe2\x06\x04\x43\x4a\x73"
    "\x74\xd4\x79\xe8\xd5\x7d\x29\xb1\xf0\x34\x9b\x67"
    "\xe5\xcb\xd4\xf7\x81\x12\xb6\x2c\x4b\x90\x47\x37"
    "\x94\xa9\x3d\x98\x6c\x87\x0d\x60\xdc\x06\x49\xb2";

int isExistsSDCard()
{
#ifdef NOAH_HOST_PORT           // a directory here
    return 1;
#endif
    FILE *f = fopen("/proc/jz/mmc", "rb");
    if (!f) {
        puts("open '/proc/jz/mmc'file fail ");
        return 0;
    }
    char buf[8];
    if (fread(buf, 1, 6, f) != 6) {
        fclose(f);
        return 0;
    }
    buf[6] = 0;
    // vendor: the file stays open
    return strcmp(buf, "INSERT") == 0;
}

int main(int argc, char **argv)
{
#ifdef NOAH_HOST_PORT
    noahReturnIsEnter = true;
#else
    char buf[56];
    int code;
    memcpy(buf, vl_check_src, 48);
    if (syscall(4322, buf, 48, 0) != 0) {
        puts("decode bad");
        code = 2;
        goto bad;
    }
    const char *e;
    e = vl_check_expect;
    int i;
    for (i = 0; i < 48; i++)
        if (buf[i] != e[i])
            break;
    if (i < 48) {
        puts("cmp bad");
        code = 1;
bad:
        vl_warn_exit(code);
    }
    puts("cmp ok");
#endif

    QPEApplication app(argc, argv, QApplication::GuiClient);
    if (QString(QTextCodec::locale()).contains("zh_CN"))
        app.setDefaultCodec(QTextCodec::codecForName("GBK"));

    QTranslator trans(0);
    trans.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/ide_zh_CN.qm",
               QString::null, QString::null, QString::null);
    app.installTranslator(&trans);
    QTranslator transUi(0);
    transUi.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libnmui.qm",
                 QString::null, QString::null, QString::null);
    app.installTranslator(&transUi);

    PSMainWnd wnd(0, "vlmainwnd");
    qApp->setMainWidget(&wnd);
    wnd.showMaximized();
    if (app.argc() >= 2) {
        QString file = GBK_QSTRING(app.argv()[1]);
        if (!QFile::exists(file)) {
            file = logicDiskFileName(file);
            NK2MessageBox::setCloseTime(5000);
            NK2MessageBox::warning(&wnd, "", GBK_QSTRING("“") + file + GBK_QSTRING("”文件不存在"));
            NK2MessageBox::setCloseTime(2000);
        } else {
            int pos = file.findRev('.');
            if (pos != -1) {
                QString ext = file.right(file.length() - pos);
                if (ext == gs_pstExt) {
                    PSTReader *reader = new PSTReader(file);
                    if (reader->isValid() == 0) {
                        PSTBrowser *browser = new PSTBrowser(reader, &wnd, "vlfilebrowser");
                        browser->exec(true);
                        delete browser;
                    }
                    delete reader;
                } else if (ext == gs_pscExt) {
                    PSCReader *reader = new PSCReader(file);
                    if (reader->isValid() == 0) {
                        PSCBrowser *browser = new PSCBrowser(reader, &wnd, "vlfilebrowser");
                        browser->exec(true);
                        delete browser;
                    }
                    delete reader;
                } else if (ext == gs_projectExt) {
                    execIDE(app.argv()[1], 0);
                } else {
                    for (int i = 0; IDE_EXT_NAME[i]; i++) {
                        if (ext == IDE_EXT_NAME[i]) {
                            execIDE(app.argv()[1], 4);
                            break;
                        }
                    }
                }
            }
        }
    } else {
        if (g_iPlayHead && QFile::exists(HEAD_LEAD_FILENAME)) {
#ifdef NOAH_HOST_PORT           // in a window of its own
            if (noahLaunch("neplayer", HEAD_LEAD_FILENAME) == 0)
                qWarning("no neplayer");
#else
            wnd.setDisabled(TRUE);
            if (fork() == 0) {
                QCString file = QTextCodec::codecForName("GBK")->fromUnicode(HEAD_LEAD_FILENAME);
                execlp("neplayer", "neplayer", file.data(), (char *)0);
                exit(1);
            }
            wait(0);
            app.processEvents();
            wnd.setDisabled(FALSE);
#endif
        }
    }
    if (!wnd.isVisible())
        wnd.showMaximized();
    return app.exec();
}
