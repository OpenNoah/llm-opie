#include <qapplication.h>
#include <qcstring.h>
#include <qdatetime.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qfontmetrics.h>
#include <qpainter.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qpe/applnk.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "avt.h"
#include "avtglobal.h"
#include "nk2pub.h"
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#endif

static const char SUB[] = "<sub>";
static const char SUB_END[] = "</sub>";
static const char SUP[] = "<sup>";
static const char SUP_END[] = "</sup>";
static const char USR_DISK[] = "/mnt/UsrDisk";
static const char CARD[] = "/mnt/mmc";

QString PICS_PATH = QString(getenv("OPIEDIR")) + "/pics/np1000/AVTeach/";
QString CONFIG_PATH("/mnt/Settings/AVTeach/");
QString PKG_CONFIG_NAME("pkgconfig.conf");
QString DEFAULT_DIR = QTextCodec::codecForName("GBK")->toUnicode("/mnt/UsrDisk/视频/");
QString DEFAULT_CARD_DIR = QTextCodec::codecForName("GBK")->toUnicode("/mnt/mmc/视频/");
#ifdef NOAH_HOST_PORT
QString TEMP_DIR = noahUnpackBase("/tmp/AVTeach/");     // this process's own; the start of the names
#else
QString TEMP_DIR("/tmp/AVTeach/");
#endif

static const char *gs_strSubjectNameCN[] = {
    "语文", "数学", "英语", "物理", "化学", "历史", "地理", "政治", "生物", "其它", 0
};
static const char *gs_strSubjectNameEN[] = {
    "chinese", "math", "english", "physics", "chymistry", "history", "geography", "polity", "biology", "other", 0
};
static const char *gs_strTextPackageExt[] = {
    ".atc", ".atm", ".ate", ".atp", ".ath", ".xxx", ".xxx", ".xxx", ".xxx", ".xxx", 0
};
static const char *gs_strAviPackageExt[] = {
    "*.avx;*.avy", "*.avx;*.avy", "*.avx;*.avy", "*.avx;*.avy", "*.avx;*.avy",
    "*.avx;*.avy", "*.avx;*.avy", "*.avx;*.avy", "*.avx;*.avy", "*.avx;*.avy", 0
};

static int gs_iCurrentSubject = SUBJECTS;

static class AVTDirCreator
{
public:
    AVTDirCreator() { createDefautDir(); }
} gs_dirCreator;

static inline uint validSubject(int subject)
{
    if (subject < 0)
        return 0;
    if (subject >= SUBJECTS)
        return (SUBJECTS - 1);
    return subject;
}

const char *GetSubjectName_CN(int subject)
{
    return gs_strSubjectNameCN[validSubject(subject)];
}

const char *GetSubjectName_EN(int subject)
{
    return gs_strSubjectNameEN[validSubject(subject)];
}

const char *AVT_GetTextPackageExt(int subject)
{
    subject = validSubject(subject);
    printf("text package:gs_strTextPackageExt[%d]=%s\n", subject, gs_strTextPackageExt[subject]);
    return gs_strTextPackageExt[subject];
}

const char *AVT_GetAviPackageExt(int subject)
{
    return gs_strAviPackageExt[validSubject(subject)];
}

void SetCurrentSubjectID(int subject)
{
    if (subject < 0)
        return;
    if (subject >= SUBJECTS)
        return;
    gs_iCurrentSubject = subject;
}

int GetCurrentSubjectID()
{
    return gs_iCurrentSubject;
}

QString GetConfigDir()
{
    QString dir = CONFIG_PATH;
    dir += QTextCodec::codecForName("GBK")->toUnicode(GetSubjectName_EN(gs_iCurrentSubject));
    dir += QString("/");
    return dir;
}

QString GetDefaultDir()
{
    QString dir = DEFAULT_DIR;
    dir += QTextCodec::codecForName("GBK")->toUnicode(GetSubjectName_CN(gs_iCurrentSubject));
    dir += QString("/");
    return dir;
}

QString GetTempDir()
{
    return TEMP_DIR;
}

void createDefautDir()
{
#ifdef NOAH_HOST_PORT
    for (int i = 0; i < SUBJECTS; i++) {
        noahMakeDirs(DEFAULT_DIR + QTextCodec::codecForName("GBK")->toUnicode(GetSubjectName_CN(i)));
        noahMakeDirs(CONFIG_PATH + GetSubjectName_EN(i));
    }
    noahMakeDirs("/tmp/AVTeach");
#else
    QCString name;
    char cmd[500];
    for (int i = 0; i < SUBJECTS; i++) {
        QString dir = DEFAULT_DIR;
        dir += QTextCodec::codecForName("GBK")->toUnicode(GetSubjectName_CN(i));
        name = QTextCodec::codecForName("GBK")->fromUnicode(dir);
        sprintf(cmd, "test -d %s || mkdir -p %s", (const char *)name, (const char *)name);
        system(cmd);
    }
    name = QTextCodec::codecForName("GBK")->fromUnicode(TEMP_DIR);
    sprintf(cmd, "test -d %s || mkdir -p %s", (const char *)name, (const char *)name);
    system(cmd);
    for (int i = 0; i < SUBJECTS; i++) {
        QString dir = CONFIG_PATH;
        dir += QTextCodec::codecForName("GBK")->toUnicode(GetSubjectName_EN(i));
        name = QTextCodec::codecForName("GBK")->fromUnicode(dir);
        sprintf(cmd, "test -d %s || mkdir -p %s", (const char *)name, (const char *)name);
        system(cmd);
    }
#endif
}

/* The path as the user knows it: "本地磁盘\..." */
QString GetDisplayPath(const QString &path)
{
    QString s = path;
    if (s.left(12) == USR_DISK)
        s.replace(0, 12, QTextCodec::codecForName("GBK")->toUnicode("本地磁盘"));
    else if (s.left(8) == CARD)
        s.replace(0, 8, QTextCodec::codecForName("GBK")->toUnicode("存储卡"));
    s.replace(QRegExp("/"), "\\");
    return s;
}

bool IsCardInsert()
{
    FILE *f = fopen("/proc/jz/mmc", "rb");
    if (!f) {
        printf("open '/proc/jz/mmc'file fail \n");
        return false;
    }
    char s[7];
    if (fread(s, 1, 6, f) != 6) {               // Vendor bug: else the file stays open
        fclose(f);
        return false;
    }
#ifndef __mips__
    fclose(f);
#endif
    s[6] = 0;
    return strcmp(s, "INSERT") == 0;
}

void avtEmpty1()
{
}

void avtEmpty2()
{
}

QString GetOnlyOneFileName()
{
    QString fileName = TEMP_DIR;
    QDateTime now = QDateTime::currentDateTime();
    QString s;
    fileName = fileName + s.sprintf("%04d%02d%02d%02d%02d%02d%03d-", now.date().year(), now.date().month(),
                                    now.date().day(), now.time().hour(), now.time().minute(), now.time().second(),
                                    now.time().msec());
    for (;;) {
        s = fileName + QString::number((ulong)((uint)rand() * 1000000000));
        if (!QFile::exists(s) || !QFileInfo(s).isFile())
            break;
    }
    fileName = s;
    return fileName;
}

void RunNEPlayer(const char *fileName)
{
#ifdef NOAH_HOST_PORT
    if (!noahLaunch("neplayer", QTextCodec::codecForName("GBK")->toUnicode(fileName)))
        noahNotSupported();
#else
    AppLnk lnk(QPEApplication::qpeDir() + "apps2/undisplay/" + "neplayer.desktop");
    if (lnk.isValid()) {
        Global::terminate(&lnk);
        QString cmd = QString("%1######%2").arg(QString(lnk.exec())).arg(QTextCodec::codecForName("GBK")->toUnicode(fileName));
        Global::xxExecute(cmd);
    } else {
        char cmd[500];
        memset(cmd, 0, 500);
        sprintf(cmd, "neplayer######%s", fileName);
        Global::xxExecute(QTextCodec::codecForName("GBK")->toUnicode(cmd));
    }
#endif
}

void RunBrowser(const char *url)
{
#ifdef NOAH_HOST_PORT
    if (!noahLaunch("konqueror", QTextCodec::codecForName("GBK")->toUnicode(url)))
        noahNotSupported();
#else
    AppLnk lnk(QPEApplication::qpeDir() + "apps2/nettrial/" + "01konqbrowser.desktop");
    if (lnk.isValid()) {
        Global::terminate(&lnk);
        QString cmd = QString("%1######%2").arg(QString(lnk.exec())).arg(QTextCodec::codecForName("GBK")->toUnicode(url));
        Global::xxExecute(cmd);
    } else {
        char cmd[500];
        memset(cmd, 0, 500);
        sprintf(cmd, "konqueror######%s", url);
        Global::xxExecute(QTextCodec::codecForName("GBK")->toUnicode(cmd));
    }
#endif
}

/* A text as a picture with room above or below it: Qt's rich text has no sub and sup */
QString st_string2img(QString str, QString dir, int up)
{
    QString text = str;
    text.replace(QRegExp("<br/>"), QString::null);
    text.replace(QRegExp("&nbsp"), QString::null);
    text.replace(QRegExp(";"), QString::null);
    if (text.stripWhiteSpace() == QString::null || text.stripWhiteSpace() == "")
        return QString::null;
    int h = QApplication::fontMetrics().height();
    int w = QApplication::fontMetrics().width(text);
    QPixmap pixmap(w, h + 4);
    if (!qApp->activeWindow())
        pixmap.fill(QColor(240, 243, 248));
    else
        pixmap.fill(qApp->activeWindow()->colorGroup().background());
    QPainter p(&pixmap);
    QFont font = p.font();
    font.setPointSize(12);
    p.setFont(font);
    if (!qApp->activeWindow())
        p.setPen(QColor(0, 0, 0));
    else
        p.setPen(qApp->activeWindow()->colorGroup().foreground());
    if (!up)
        p.drawText(0, 0, pixmap.width(), pixmap.height(), Qt::AlignBottom | Qt::AlignHCenter, text);
    else
        p.drawText(0, 0, pixmap.width(), pixmap.height(), Qt::AlignTop | Qt::AlignHCenter, text);
    QString fileName = GetOnlyOneFileName();
    pixmap.save(fileName, "PNG");
    QString html("<img src = \"");
    html = html + fileName + "\" />";
    return html;
}

QString TextToHtml(const char *text)
{
    QString html = QString::null;
    if (!text)
        return html;
    html = QTextCodec::codecForName("GBK")->toUnicode(text);

    int start, end;
    start = html.find(QChar(0x11), 0);
    while (start != -1) {
        end = html.find(QChar(0x11), start + 1);
        if (end == -1)
            break;
        QString str = html.mid(start + 1, end - start - 1);
        long addr = str.toLong();
        QString name = GetOnlyOneFileName();
        switch (AVT_OutputFileByAddr(addr, QTextCodec::codecForName("GBK")->fromUnicode(name))) {
        case 1:
        case 2:
        case 17:
        case 18:
            str = "<img src = \"" + name + "\" />";
            break;
        case 5:
        case 15:
            str = " <a href=\"NEP:" + name + "\">" + "<img src = \"" + PICS_PATH + "play.png\" />" + "</a>";
            break;
        case 16:
            str = " <a href=\"LRC:" + name + "\">" + "<img src = \"" + PICS_PATH + "play.png\" />" + "</a>";
            break;
        default:
            str = "";
            break;
        }
        html.replace(start, end - start + 1, str);
        start = html.find(QChar(0x11), 0);
    }

    start = html.find(QChar(0x11), 0);
    while (start != -1) {
        end = html.find(QChar(0x11), start + 1);
        if (end == -1)
            break;
        QString str = html.mid(start + 1, end - start - 1);
        str.toLong();
        str = "<font color=\"#0000FF\">color</font>";
        html.replace(start, end - start + 1, str);
        start = html.find(QChar(0x11), 0);
    }

    start = html.find(QRegExp(SUB));
    while (start != -1) {
        end = html.find(SUB_END, start + 1);
        if (end == -1)
            break;
        QString str = html.mid(start + QString(SUB).length(), end - start - QString(SUB).length());
        QString img = st_string2img(str, TEMP_DIR, 0);
        html.replace(start, end - start + QString(SUB_END).length(), img);
        start = html.find(QRegExp(SUB), start + img.length());
    }

    start = html.find(QRegExp(SUP));
    while (start != -1) {
        end = html.find(SUP_END, start + 1);
        if (end == -1)
            break;
        QString str = html.mid(start + QString(SUP).length(), end - start - QString(SUP).length());
        QString img = st_string2img(str, TEMP_DIR, 1);
        html.replace(start, end - start + QString(SUP_END).length(), img);
        start = html.find(QRegExp(SUP), start + img.length());
    }

    html.replace(QRegExp("\r"), "<br/>");
    html.replace(QRegExp("<udot>"), "<a href =\"dot\">");
    html.replace(QRegExp("</udot>"), "</a>");
    return html;
}
