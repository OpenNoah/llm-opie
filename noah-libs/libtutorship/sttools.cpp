// The functions around a pack: its files, its description, texts and pictures, the list of favourites, the search (libtutorship.so).
#ifdef __mips__
#define RANDOM_PART rand() * 1000000000     // vendor: overflows
#else
#define RANDOM_PART rand()
#endif
#include "tutorship.h"

#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <qapplication.h>
#include <qdir.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qpainter.h>
#include <qregexp.h>

#include <qpeapplication.h>
#include <sqlite3.h>

#define private public
#include "../libprecise/readzip.h"
#undef private
#include "../libAskEdit/extaskedit.h"
#include "cstmsgwindow.h"
#include "cstshowfilewindow.h"
#include "cstsingleanswerwindow.h"
#include "cstviewwindow.h"
#include "cttsearchthread.h"
#include "stcplayerwindow.h"
#include "stqdate.h"

#ifdef NOAH_HOST_PORT
#define TEMP_DIR qvTmp()         // this process's own
#else
static const char TEMP_DIR[] = "/tmp/qview/";
#endif
static const char IMG_TAG[] = "<img *src= *\" */";
static const char IMG_END[] = "\"";
static const char MATH_TAG[] = "mathml *= *<math>";
static const char MATH_END[] = "</math>";
static const char SUB_TAG[] = "<sub>";
static const char SUB_END[] = "</sub>";
static const char SUP_TAG[] = "<sup>";
static const char SUP_END[] = "</sup>";
static const char FAVORITE_FILE[] = "favorite.dat";

unsigned long GetDiskFreeSize(const char *path);

void st_search(QString &zip, QString &keyword, int type, int count, QWidget *parent)
{
    QList<CRubricIndex> list;
    list.setAutoDelete(true);
    CTTSearchThread w(&list, zip, keyword, type, count, parent);
    w.show();
    w.start();
    w.exec();
    int status = w.status;
    QString text = QString::null;
    QString icon = QString::null;       // not shown
    switch (status) {
    case 10001:
        text = "试题包加载失败";
        icon = ST_ICONPATH + "SORRY.gif";
        break;
    case 10002:
        text = "索引包加载失败";
        icon = ST_ICONPATH + "SORRY.gif";
        break;
    case 10003:
        text = "试题库加载失败";
        icon = ST_ICONPATH + "SORRY.gif";
        break;
    case 10004:
        text = "试题ID号不存在";
        icon = ST_ICONPATH + "SORRY.gif";
        break;
    case 10005:
        text = "无关联练习题";
        icon = ST_ICONPATH + "SORRY.gif";
        break;
    case 10006:
        text = "检索词简单";
        icon = ST_ICONPATH + "SORRY.gif";
        break;
    case 90001:
        text = "题库与引擎版本不兼容";
        icon = ST_ICONPATH + "SORRY.gif";
        break;
    case 90002:
        text = "加载搜索函数失败";
        icon = ST_ICONPATH + "SORRY.gif";
        break;
    }
    if (list.count() == 0 && text == QString::null) {
        text = "无关联练习题";
        icon = ST_ICONPATH + "SORRY.gif";
    }
    if (list.count() == 0 && text != QString::null) {
        CSTMsgWindow m(QObject::tr(text.latin1()), 2000, parent);
        m.show();
        m.exec();
        return;
    }
    st_browse(&list, NULL);
}

QString st_converRichText(QString &text, QString &zip)
{
    QString s = text;
    int pos = s.find(QRegExp(IMG_TAG), 0);
    while (pos != -1) {
        int from = s.find('/', pos);
        int to = s.find(IMG_END, from + 1);
        if (to == -1)
            break;
        QString name = s.mid(from + 1, to - from - 1);
        qDebug("%s", name.latin1());
        QString path = st_getPhotoPath(zip, name);
        qDebug("%s", path.latin1());
        s.replace(from, to - from, path);
        pos = s.find(QRegExp(IMG_TAG), pos + path.length());
    }
    pos = s.find(QRegExp(MATH_TAG), 0);
    while (pos != -1) {
        int from = s.find('<', pos);
        int to = s.find(MATH_END, from + 1);
        if (to == -1)
            break;
        // RE: vendor: the text to take is as long as from the start of "mathml", so it ends inside or after the end tag
#ifdef __mips__
        QString math = s.mid(from, to - pos);
#else
        QString math = s.mid(from, to - from + 7);
#endif
        QString tag = ExtAskEdit::GetImage(math, TEMP_DIR);
        s.replace(pos, to - pos + QString(MATH_END).length(), tag);
        pos = s.find(QRegExp(MATH_TAG), pos + tag.length());
    }
    pos = s.find(QRegExp(SUB_TAG), 0);
    while (pos != -1) {
        int to = s.find(SUB_END, pos + 1);
        if (to == -1)
            break;
        QString sub = s.mid(pos + QString(SUB_TAG).length(), to - pos - QString(SUB_TAG).length());
        QString tag = st_string2img(sub, TEMP_DIR, 0);
        s.replace(pos, to - pos + QString(SUB_END).length(), tag);
        pos = s.find(QRegExp(SUB_TAG), pos + tag.length());
    }
    pos = s.find(QRegExp(SUP_TAG), 0);
    while (pos != -1) {
        int to = s.find(SUP_END, pos + 1);
        if (to == -1)
            break;
        QString sub = s.mid(pos + QString(SUP_TAG).length(), to - pos - QString(SUP_TAG).length());
        QString tag = st_string2img(sub, TEMP_DIR, 1);
        s.replace(pos, to - pos + QString(SUP_END).length(), tag);
        pos = s.find(QRegExp(SUP_TAG), pos + tag.length());
    }
    return s;
}

QString st_string2img(QString text, QString path, int sup)
{
    QString s = text;
    s.replace(QRegExp("<br/>"), QString::null);
    s.replace(QRegExp("&nbsp"), QString::null);
    s.replace(QRegExp(";"), QString::null);
    if (s.stripWhiteSpace() == QString::null || s.stripWhiteSpace() == "")
        return QString::null;
    int h = QApplication::fontMetrics().height();
    int w = QApplication::fontMetrics().width(s);
    QPixmap pix(w, h + 4);
    if (!qApp->activeWindow())
        pix.fill(QColor(240, 243, 248));
    else
        pix.fill(qApp->activeWindow()->colorGroup().background());
    QPainter p(&pix);
    QFont f(p.font());
    f.setPointSize(12);
    p.setFont(f);
    if (!qApp->activeWindow())
        p.setPen(QColor(0, 0, 0));
    else
        p.setPen(qApp->activeWindow()->colorGroup().foreground());
    if (sup == 0)
        p.drawText(0, 0, pix.width(), pix.height(), Qt::AlignHCenter | Qt::AlignBottom, s);
    else
        p.drawText(0, 0, pix.width(), pix.height(), Qt::AlignHCenter | Qt::AlignTop, s);
    QString file;
    QString date = STQDateTime(QDateTime::currentDateTime()).format("yyyyMMDDHHNNSS");
    while (true) {
        // RE: vendor: the product overflows
        file = path + date + "-" + QString::number((ulong)(RANDOM_PART)) + ".png";
        if (!QFile::exists(file) || !QFileInfo(file).isFile())
            break;
    }
    pix.save(file, "PNG");
    QString tag = "<img src = \"";
    tag = tag + file + "\" />";
    return tag;
}

void st_saveDB(CSTRubric *rubric, QString table)
{
    unsigned long space = GetDiskFreeSize("/mnt/UsrDisk/");
    if (space < 1024 * 1024 || space == (unsigned long)-1) {
        CSTMsgWindow w(QObject::tr("磁盘剩余空间不足"), 2000);
        w.show();
        w.exec();
        return;
    }
    st_createDB();
    CReadZip pack(rubric->file.latin1());
    if (pack.isValid()) {
        int offset = pack.m_info[0];
        int size = pack.m_info[1];
        FILE *f = fopen(rubric->file.latin1(), "rb");
        if (f) {
            char buf[2048 + 1];
            fseek(f, offset, SEEK_SET);
            int n = fread(buf, 1, size > 2048 ? 2048 : size, f);
            buf[n] = 0;
            fclose(f);
            TPackageInfoCfg cfg;
            st_parseInfoCfg(&cfg, buf, n);
            sqlite3 *db;
            if (sqlite3_open((ST_DATAPATH + FAVORITE_FILE).local8Bit(), &db) == 0) {
                char **result;
                int rows, cols;
                char *error;
                QString sql = QString("select * from %1 where pkgid = \"%2\" and qid = %3;").arg(table).arg(cfg.id).arg(rubric->id);
                if (sqlite3_get_table(db, sql.latin1(), &result, &rows, &cols, &error) != 0) {
                    CSTMsgWindow w(QObject::tr("保存信息失败"), 2000);
                    w.show();
                    w.exec();
                    sqlite3_free(error);
                } else {
                    if (rows == 0) {
                        sqlite3_free_table(result);
                        QString date = STQDate(QDate::currentDate()).toString("yyyy-mm-dd");
                        QString plain = st_convertToPlainText(rubric->text, 30);
                        char *insert = sqlite3_mprintf("insert into %s(pkgid,qid,savedate,subname,grade,content) values('%s', %s ,'%s', '%s', '%s', '%s');",
                            table.latin1(), cfg.id.latin1(), rubric->id.latin1(), date.latin1(), cfg.subject.latin1(), cfg.grade.latin1(),
                            (const char *)plain.local8Bit());
                        int r = sqlite3_get_table(db, insert, &result, &rows, &cols, &error);
                        sqlite3_free(insert);
                        if (r != 0) {
                            CSTMsgWindow w(QObject::tr("磁盘空间不足"), 2000);
                            w.show();
                            w.exec();
                            sqlite3_free(error);
                        } else if (table == "favorite") {
                            CSTMsgWindow w(QObject::tr("收藏试题成功"), 2000);
                            w.show();
                            w.exec();
                            // RE: vendor: there is no text of an error here
                            sqlite3_free(error);
                        }
                    } else {
                        if (table == "favorite") {
                            CSTMsgWindow w(QObject::tr("已收藏此试题"), 2000);
                            w.show();
                            w.exec();
                        }
                        sqlite3_free(error);
                    }
                    sqlite3_free_table(result);
                }
                sqlite3_close(db);
            } else {
                CSTMsgWindow w(QObject::tr("无法打开数据库"), 2000);
                w.show();
                w.exec();
            }
        } else {
            CSTMsgWindow w(QObject::tr("无法读取试题包信息"), 2000);
            w.show();
            w.exec();
        }
    } else {
        CSTMsgWindow w(QObject::tr("非有效试题包"), 2000);
        w.show();
        w.exec();
    }
}

void st_createDB()
{
    if (QFile::exists(ST_DATAPATH + FAVORITE_FILE))
        return;
    sqlite3 *db;
    if (sqlite3_open((ST_DATAPATH + FAVORITE_FILE).local8Bit(), &db) == 0) {
        char **result;
        int rows, cols;
        char *error;
        QString sql = "create table favorite(pkgid text, qid text, savedate text, subname text, grade text, content text);";
        if (sqlite3_get_table(db, sql.latin1(), &result, &rows, &cols, &error) != 0)
            sqlite3_free(error);
        sql = "create table review(pkgid text, qid text,  savedate text, subname text, grade text, content text);";
        if (sqlite3_get_table(db, sql.latin1(), &result, &rows, &cols, &error) != 0)
            sqlite3_free(error);
        sqlite3_free_table(result);
    }
    sqlite3_close(db);
}

void st_browse(QList<CRubricIndex> *list, QWidget *parent)
{
    qDebug("begin st_browse rubric!");
    int n = list->count();
    for (int i = 0; i < n; i++) {
        qDebug("%s, %d, %d", list->at(i)->file.latin1(), list->at(i)->offset, list->at(i)->size);
        clearTempDir(TEMP_DIR);
        CSTRubric rubric(*list->at(i));
        if (rubric.id == QString::null)
            return;
        if (rubric.answerType == 1) {
            QStringList answers;
            rubric.formatAnswer(&answers);
            if (answers.count() == 1) {
                CSTSingleAnswerWindow w(list, &rubric, answers.first(), parent, "libtutorship_stsingleanswerwindow");
                w.showMaximized();
                w.exec();
                if (!w.next && i != n - 1)
                    return;
            } else if (answers.count() > 1) {
                CSTViewWindow w(list, &rubric, parent, "libtutorship_stviewwindow");
                w.showMaximized();
                w.exec();
                if (!w.next && i != n - 1)
                    return;
            }
        } else {
            CSTViewWindow w(list, &rubric, parent, "libtutorship_stviewwindow");
            w.showMaximized();
            w.exec();
            if (!w.next && i != n - 1)
                return;
        }
    }
    CSTIconMsgWindow w(parent);
    w.setMsg(QObject::tr("请继续努力"));
    w.show();
    w.exec();
    qDebug("end st_browse rubric!");
}

void clearTempDir(QString path)
{
#ifdef NOAH_HOST_PORT
    noahRemoveAll(path);
    return;
#endif
    QDir dir(path, QString::null, QDir::IgnoreCase, QDir::All);
    if (dir.exists()) {
        QStringList list = dir.entryList(QDir::Files);
        for (QStringList::Iterator it = list.begin(); it != list.end(); ++it)
            QFile::remove(path + *it);
    }
}

void st_clearTempDir(QString path)
{
#ifdef NOAH_HOST_PORT
    noahRemoveAll(path);
    return;
#endif
    QDir dir(path, QString::null, QDir::IgnoreCase, QDir::All);
    if (dir.exists()) {
        QStringList list = dir.entryList(QDir::Files);
        for (QStringList::Iterator it = list.begin(); it != list.end(); ++it)
            QFile::remove(path + *it);
    }
}

QString st_convertToPlainText(QString &text, int max)
{
    QString plain;
    uint i = 0;
    int depth = 0;
    for (; (max == -1 || plain.length() < max) && i < text.length(); i++) {
        if (text.at(i) == '<')
            depth++;
        else if (text.at(i) == '>')
            depth--;
        else if (depth == 0)
            plain.append(text.at(i));
    }
    plain.replace(QRegExp("&lt;"), "<");
    plain.replace(QRegExp("&#60;"), "<");
    plain.replace(QRegExp("&gt;"), ">");
    plain.replace(QRegExp("&#62;"), ">");
    plain.replace(QRegExp("&quot;"), "\"");
    plain.replace(QRegExp("&nbsp;"), "");
    plain.replace(QRegExp("&apos;"), "'");
    plain.replace(QRegExp("&#8217;"), "'");
    plain.replace(QRegExp("&#8230;"), "...");
    plain.replace(QRegExp("&amp;"), "&");
    plain.replace(QRegExp("\n"), "");
    return plain;
}

void st_parseInfoCfg(TPackageInfoCfg *cfg, const char *text, int size)
{
    QString line;
    for (int i = 0; i < size; i++) {
        char c = text[i];
        if (c != '\r' && c != '\n' && c != 0)
            line = line + c;
        else {
            int at = line.find('=');
            if (at >= 0) {
                QString key = line.left(at);
                if (key == "version")
                    cfg->version = line.right(line.length() - at - 1);
                else if (key == "subject")
                    cfg->subject = line.right(line.length() - at - 1);
                else if (key == "grade")
                    cfg->grade = line.right(line.length() - at - 1);
                else if (key == "name")
                    cfg->name = line.right(line.length() - at - 1);
                else if (key == "id")
                    cfg->id = line.right(line.length() - at - 1);
                else if (key == "create")
                    cfg->create = line.right(line.length() - at - 1);
                else if (key == "total")
                    cfg->total = line.right(line.length() - at - 1).toULong();
                else if (key == "index_size")
                    cfg->indexSize = line.right(line.length() - at - 1).toULong();
                else if (key == "total_size")
                    cfg->totalSize = line.right(line.length() - at - 1).toULong();
            }
            line = QString::null;
        }
    }
}

QString st_getPhotoPath(QString &zip, QString &name)
{
    QString path = QString(TEMP_DIR) + name.right(name.length() - name.findRev('/') - 1);
    if (!st_gs_loadZip(zip.latin1())) {
        CSTMsgWindow w(QObject::tr("读取试题包中文件失败"), 2000);
        w.exec();
        return path;
    }
    int offset = 0, size = 0;
    if (st_gs_zipFileList->search_file(name.latin1(), &offset, &size) != 0) {
        CSTMsgWindow w(QObject::tr("资源包中未发现文件:\n  %1").arg(name), 2000);
        w.exec();
        return path;
    }
    FILE *f = fopen(zip.latin1(), "rb");
    if (f) {
        if (fseek(f, offset, SEEK_SET) == 0) {
            char *buf = new char[size + 1];
            int n = fread(buf, 1, size, f);
            buf[n] = 0;
            if (n > 0) {
                FILE *out = fopen(path.latin1(), "wb");
                if (out) {
                    fwrite(buf, 1, n, out);
                    fclose(out);
                }
            }
            delete[] buf;
        }
        fclose(f);
    }
    return path;
}

void st_openFileInZip(QString &zip, QString &name, QString title, QWidget *parent)
{
    if (!st_gs_loadZip(zip.latin1())) {
        CSTMsgWindow w(QObject::tr("读取试题包文件失败"), 2000);
        w.exec();
        return;
    }
    int offset = 0, size = 0;
    QString file = name.stripWhiteSpace();
    if (file.at(0) == '/')
        file = file.right(file.length() - 1);
    if (st_gs_zipFileList->search_file(file.latin1(), &offset, &size) != 0) {
        CSTMsgWindow w(QObject::tr("资源包中未发现文件:\n  %1").arg(name), 2000);
        w.exec();
        return;
    }
    int dot = file.findRev('.');
    QString ext;
    if (dot == -1) {
        CSTMsgWindow w(QObject::tr("未知文件类型：\n  %1!").arg(name), 2000);
        w.exec();
        return;
    }
    ext = file.right(file.length() - dot - 1);
    if (ext == "nwf" || ext == "nwo" || ext == "nwc" || ext == "nwe" || ext == "nwx") {
        STCPlayerWindow::play(zip.latin1(), offset, size, parent);
    } else if (ext == "swf") {
        CSTMsgWindow w(QObject::tr("该类型文件目前无法播放：\n  %1!").arg(name), 2000);
        w.exec();
    } else if (ext == "avi") {
        CSTMsgWindow w(QObject::tr("该类型文件目前无法播放：\n  %1!").arg(name), 2000);
        w.exec();
    } else if (ext == "3gp") {
        CSTMsgWindow w(QObject::tr("该类型文件目前无法播放：\n  %1!").arg(name), 2000);
        w.exec();
    } else if (ext == "mp3") {
        CSTMsgWindow w(QObject::tr("该类型文件目前无法播放：\n  %1!").arg(name), 2000);
        w.exec();
    } else if (ext == "txt") {
        CSTShowFileWindow w(zip, name, title, parent, "stshowfilewindow");
        w.showMaximized();
        w.exec();
    } else if (ext == "jpeg") {
        CSTMsgWindow w(QObject::tr("该类型文件目前无法播放：\n  %1!").arg(name), 2000);
        w.exec();
    } else {
        CSTMsgWindow w(QObject::tr("该类型文件目前无法播放：\n  %1!").arg(name), 2000);
        w.exec();
    }
}

int gs_nFontSize = 16;

int st_gs_loadZip(const char *file)
{
    if (st_gs_zipFileList) {
        if (strcmp(st_gs_zipFileList->zipFileName(), file) == 0)
            return 1;
        if (st_gs_zipFileList) {
            delete st_gs_zipFileList;
            st_gs_zipFileList = NULL;
        }
    }
    st_gs_zipFileList = new CReadZip(file);
    if (st_gs_zipFileList->init())
        return 1;
    delete st_gs_zipFileList;
    st_gs_zipFileList = NULL;
    return 0;
}
