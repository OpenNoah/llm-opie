#include "nhpackparsebase.h"
#include <qapplication.h>
#include <qdatetime.h>
#include <qdir.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qfontmetrics.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <stdio.h>
#include <stdlib.h>
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#endif

static const QString s_picPath = QString(getenv("OPIEDIR")) + "/pics/np1000/AVTeach/";

NHPackParseBase::NHPackParseBase()
{
    printf("NHPackParseBase::NHPackParseBase()\n");
    strTmpDir = "";
    strTmpDir = GetOnlyOneDirName();
    printf("===>>strTmpDir=%s\n", strTmpDir.ascii());
#ifdef NOAH_HOST_PORT
    noahMakeDirs(strTmpDir);
#else
    char s[128];
    const char *dir = strTmpDir.ascii();
    sprintf(s, "test -d %s || mkdir -p %s", dir, dir);
    system(s);
#endif
}

NHPackParseBase::~NHPackParseBase()
{
#ifdef NOAH_HOST_PORT
    noahRemove(strTmpDir);
#else
    char s[128];
    sprintf(s, "rm -rf %s", strTmpDir.ascii());
    system(s);
#endif
}

int NHPackParseBase::saveData2File(long, const char *)
{
    return -1;
}

QString NHPackParseBase::GetOnlyOneDirName()
{
    QString dirName;
#ifdef NOAH_HOST_PORT           // this process's own
    static const QString base = noahUnpackBase("/tmp/AVTeachplayer/");
    static int count;
    return base + QString::number(++count);
#endif
    for (;;) {
        QDateTime now = QDateTime::currentDateTime();
        QString s;
        dirName = "/tmp/" + s.sprintf("%04d%02d%02d%02d%02d%02d%03d", now.date().year(), now.date().month(),
                                      now.date().day(), now.time().hour(), now.time().minute(), now.time().second(),
                                      now.time().msec());
        printf("dirName=%s\n", dirName.ascii());
        QDir dir(dirName);
        if (!dir.exists())
            break;
    }
    return dirName;
}

QString NHPackParseBase::GetOnlyOneFileName()
{
    QString fileName;
    QDateTime now = QDateTime::currentDateTime();
    QString s;
    fileName = strTmpDir + "/" + s.sprintf("%04d%02d%02d%02d%02d%02d%03d-", now.date().year(), now.date().month(),
                                           now.date().day(), now.time().hour(), now.time().minute(),
                                           now.time().second(), now.time().msec());
    for (;;) {
        s = fileName + QString::number((uint)rand() * 1000000000);
        if (!QFile::exists(s) || !QFileInfo(s).isFile())
            break;
    }
    fileName = s;
    return fileName;
}

/* A text as a picture with room above or below it: Qt's rich text has no sub and sup */
QString NHPackParseBase::st_string2img(QString str, QString dir, int up)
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

QString NHPackParseBase::TextToHtml(const char *text)
{
    printf("==%s==\n", __PRETTY_FUNCTION__);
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
        switch (saveData2File(addr, name.ascii())) {
        case DATA_JPG:
        case DATA_GIF:
        case DATA_PIC:
        case DATA_PNG:
            str = "<img src = \"" + name + "\" />";
            break;
        case DATA_NEP:
        case DATA_NEP2:
            str = " <a href=\"NEP:" + name + "\">" + "<img src = \"" + s_picPath + "play.png\" />" + "</a>";
            break;
        case DATA_LRC:
            str = " <a href=\"LRC:" + name + "\">" + "<img src = \"" + s_picPath + "play.png\" />" + "</a>";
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

    start = html.find(QRegExp("<sub>"));
    while (start != -1) {
        end = html.find("</sub>", start + 1);
        if (end == -1)
            break;
        QString str = html.mid(start + QString("<sub>").length(), end - start - QString("<sub>").length());
        QString img = st_string2img(str, strTmpDir, 0);
        html.replace(start, end - start + QString("</sub>").length(), img);
        start = html.find(QRegExp("<sub>"), start + img.length());
    }

    start = html.find(QRegExp("<sup>"));
    while (start != -1) {
        end = html.find("</sup>", start + 1);
        if (end == -1)
            break;
        QString str = html.mid(start + QString("<sup>").length(), end - start - QString("<sup>").length());
        QString img = st_string2img(str, strTmpDir, 1);
        html.replace(start, end - start + QString("</sup>").length(), img);
        start = html.find(QRegExp("<sup>"), start + img.length());
    }

    html.replace(QRegExp("\r"), "<br/>");
    return html;
}
