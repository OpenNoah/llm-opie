// The settings, the directories and small functions
#include "nk2pub.h"
#include "noahrtx.h"

#include <qpe/applnk.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>

#include <qcstring.h>
#include <qregexp.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/vfs.h>

#include "nk2config.h"

#ifdef NOAH_HOST_PORT
#include <sys/stat.h>
#include <qpe/noahfileops.h>
#include <qpe/noahrootfs.h>
QString g_strNetwork;
#endif

QString PICS_PATH = QString(getenv("OPIEDIR")) + "/pics/np1000/NoahRTX/";
QString FACE_PICS_PATH = PICS_PATH + "CustomFace/";
QString CONFIG_PATH = "/mnt/Settings/NoahRTX/";
QString CONFIG_NAME = "rtxconfig.conf";
QString DEFAULT_DIR = GBK_QSTRING("/mnt/UsrDisk/娱乐/诺亚即时通/");
QString TEMP_DIR = "/tmp/NoahRTX/";
QString DATA_PATH = QString(getenv("OPIEDIR")) + "/data/NoahRTX/";
QString SOUND_PATH = DATA_PATH + "sound/";
QString BUTTON_STYLE = "macstylebutton";
QList<UI_UserInfo> g_FriendList;
UI_UserInfo g_selfInfo;
QString g_strFontName = "";
int g_iFontColor;
int g_iFontSize = 12;

class RTXInit
{
public:
    RTXInit()
    {
        createDefautDir();
        initGlobalVar();
        loadConfig();
    }
    ~RTXInit()
    {
        saveConfig();
        g_FriendList.clear();
    }
};

static RTXInit s_init;

// More than 1 MB?
bool CheckDiskFree(unsigned long size)
{
    if (size == (unsigned long)-1)
        return FALSE;
    if (size < 1024 * 1024)
        return FALSE;
    return TRUE;
}

// Nothing calls it
bool CheckDiskFree(const char *path)
{
    return CheckDiskFree(GetDiskFreeSize(path));
}

// Nothing calls it
int isExistsSDCard()
{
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

// Vendor bug: 32 bits, a disk with more than 4 GB free gives a wrong number
unsigned long GetDiskFreeSize(const char *path)
{
    struct statfs st;
#ifdef NOAH_HOST_PORT
    if (statfs(NOAH_PATH_C(path), &st) != 0)
        return (unsigned long)-1;
    return (unsigned long)st.f_bsize * st.f_bavail;
#endif
    if (statfs(path, &st) != 0)
        return (unsigned long)-1;
    return st.f_bsize * st.f_bfree;
}

void initGlobalVar()
{
    initUserInfo(g_selfInfo);
}

void createDefautDir()
{
#ifdef NOAH_HOST_PORT
    noahMakeDirs(DEFAULT_DIR);
    noahMakeDirs(CONFIG_PATH);
#else
    QCString dir = GBK_CSTRING(DEFAULT_DIR);
    char buf[CMD_SIZE];
    sprintf(buf, "test -d %s || mkdir -p %s", dir.data(), dir.data());
    system(buf);
    dir = GBK_CSTRING(TEMP_DIR);
    sprintf(buf, "test -d %s || mkdir -p %s", dir.data(), dir.data());
    system(buf);
    dir = GBK_CSTRING(CONFIG_PATH);
    sprintf(buf, "test -d %s || mkdir -p %s", dir.data(), dir.data());
    system(buf);
#endif
}

QString FileSizeToStr(unsigned long size)
{
    QString s;
    if (size < 1024) {
        s = QString("%1 B").arg(size);
    } else if (size < 1024 * 1024) {
        unsigned long kb = size >> 10;
        unsigned long rest = (size & 0x3ff) * 100 >> 10;
        s = QString("%1.%2 KB").arg(kb).arg(rest);
    } else if (size < 1024 * 1024 * 1024) {
        unsigned long mb = size >> 20;
        unsigned long rest = (size & 0xfffff) * 100 >> 20;
        s = QString("%1.%2 MB").arg(mb).arg(rest);
    } else {
        unsigned long gb = size >> 30;
        unsigned long rest = (unsigned long)((double)(size & 0x3fffffff) / (1024.0 * 1024 * 1024 / 100));
        printf("%ld, %ld, %ld\n", size, gb, rest);
        s = QString("%1.%2 GB").arg(gb).arg(rest);
    }
    return s;
}

// The name of a file as the user knows it: 本地磁盘\\... Nothing calls it.
QString logicDiskFileName(QString &name)
{
    QString s = name;
    if (s.left(12) == "/mnt/UsrDisk")
        s.replace(0, 12, GBK_QSTRING("本地磁盘"));
    else if (s.left(8) == "/mnt/mmc")
        s.replace(0, 8, GBK_QSTRING("存储卡"));
    s.replace(QRegExp("/"), "\\");
    return s;
}

// Vendor bug: strcpy() of the texts, whose length in the file is not checked
#ifdef __mips__
#define SET_TEXT(member, s) strcpy(g_selfInfo.member, GBK_CSTRING(s))
#else
#define SET_TEXT(member, s) \
    strncpy(g_selfInfo.member, GBK_CSTRING(s), sizeof(g_selfInfo.member) - 1)
#endif

void loadConfig()
{
    QString file = CONFIG_PATH + CONFIG_NAME;
    NK2Config config(file);
    config.setGroup("LOGIN");
    g_iDefaultState = config.readNumEntry("defaultstate", 0);
    config.setGroup("USERINFO");
    g_selfInfo.id = 0;
    g_selfInfo.state = (UI_UserState)g_iDefaultState;
    g_selfInfo.head = config.readNumEntry("headid", 0);
    g_selfInfo.sex = config.readNumEntry("sexid", 0);
    g_selfInfo.year = config.readNumEntry("birthdayy", 1982);
    g_selfInfo.month = config.readNumEntry("birthdaym", 1);
    g_selfInfo.day = config.readNumEntry("birthdayd", 1);
    QString s;
    s = config.readEntry("name", "");
    SET_TEXT(name, s);
    s = config.readEntry("university", "");
    SET_TEXT(university, s);
    s = config.readEntry("interest", "");
    SET_TEXT(interest, s);
    s = config.readEntry("remark", "");
    SET_TEXT(remark, s);
    config.setGroup("SOUND");
    g_iMessageSound = config.readNumEntry("message", 1);
    config.setGroup("FONT");
    g_strFontName = config.readEntry("fontname", "HF_Song");
    g_iFontSize = config.readNumEntry("fontsize", 12);
    g_iFontColor = config.readNumEntry("fontcolor", 0);
#ifdef NOAH_HOST_PORT
    config.setGroup("HOST");
    g_strNetwork = config.readEntry("network", "");
#endif
}

void saveConfig()
{
    QString file = CONFIG_PATH + CONFIG_NAME;
    NK2Config config(file);
    config.setGroup("USERINFO");
    config.writeEntry("headid", g_selfInfo.head);
    config.writeEntry("state", g_selfInfo.state);       // nothing reads it
    config.writeEntry("sexid", g_selfInfo.sex);
    config.writeEntry("birthdayy", g_selfInfo.year);
    config.writeEntry("birthdaym", g_selfInfo.month);
    config.writeEntry("birthdayd", g_selfInfo.day);
    QString s;
    s = GBK_QSTRING(g_selfInfo.name);
    config.writeEntry("name", s);
    s = GBK_QSTRING(g_selfInfo.university);
    config.writeEntry("university", s);
    s = GBK_QSTRING(g_selfInfo.interest);
    config.writeEntry("interest", s);
    s = GBK_QSTRING(g_selfInfo.remark);
    config.writeEntry("remark", s);
    config.setGroup("LOGIN");
    config.writeEntry("defaultstate", g_iDefaultState);
    config.setGroup("SOUND");
    config.writeEntry("message", g_iMessageSound);
    config.setGroup("FONT");
    config.writeEntry("fontname", g_strFontName);
    config.writeEntry("fontsize", g_iFontSize);
    config.writeEntry("fontcolor", g_iFontColor);
#ifdef NOAH_HOST_PORT           // the card is nobody else's business
    config.setGroup("HOST");
    config.writeEntry("network", g_strNetwork);
    mode_t mask = umask(077);
    config.write(QString::null);
    umask(mask);
    QCString host = GBK_CSTRING(file);
    chmod(NOAH_PATH_C(host.data()), 0600);
#else
    config.write(QString::null);
#endif
}

// Starts the browser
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

// Starts the player. Nothing calls it.
void execNEPlayer(const char *path)
{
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
