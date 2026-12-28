// The functions of the library for other programs, and what its parts share (libtutorship.so).
#include "tutorship.h"

#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <vector>

#include <qapplication.h>
#include <qdir.h>
#include <qdom.h>
#include <qtextcodec.h>

#include <qpeapplication.h>

#define private public
#include "../libprecise/readzip.h"
#undef private
#include "cstkplistwindow.h"
#include "cstmsgwindow.h"
#include "stkp.h"
#include "stkpsearchresult.h"
#include "stkpseniorsearch.h"
#include "stwaitdialog.h"

static const char KP_FILE_EXT[] = "tutorship_ext.xml";
static const char KP_FILE[] = "tutorship.xml";

#ifdef __mips__
// The check at the start, the same as in the VL* programs: the kernel's call 4322 has to turn checkSrc into checkExpect.
// These bytes are fixed; the call does not read them from the machine
static char checkSrc[] =
    "\xe9\xa6\x75\x73\x00\xba\x1e\xb6\xf8\x8b\x8b\xd2"
    "\xa6\xce\x8a\x47\xd3\x95\x95\xff\x55\x41\x38\xf5"
    "\x94\x01\x89\xda\xdb\xaa\x01\x79\xd4\xc2\x05\xcc"
    "\xf4\x55\x71\x13\xbd\x7f\x38\x59\x55\x4a\x3f\xaa";
static char checkExpect[] =
    "\x2b\x39\xd9\x1b\x6b\x83\xe2\x06\x04\x43\x4a\x73"
    "\x74\xd4\x79\xe8\xd5\x7d\x29\xb1\xf0\x34\x9b\x67"
    "\xe5\xcb\xd4\xf7\x81\x12\xb6\x2c\x4b\x90\x47\x37"
    "\x94\xa9\x3d\x98\x6c\x87\x0d\x60\xdc\x06\x49\xb2";
#endif

class QTutorship
{
public:
    static void tutorship(const char *file, QWidget *parent);
    static void KPSearch(QString keyword, const char *file, QWidget *parent);
};

int st_g_QuoterType;
QString OPIEDIR = "";
QString ST_ICONPATH = "";
QString ST_DATAPATH = "";
CReadZip *st_gs_zipFileList;
TPackageInfoCfg g_pkgCfg;

// Sets the paths when the library is loaded
static struct Setup
{
    Setup()
    {
        OPIEDIR = QPEApplication::qpeDir();
        ST_ICONPATH = OPIEDIR + "pics/np1000/noahask/";
        ST_DATAPATH = QTextCodec::codecForName("GBK")->toUnicode("/mnt/UsrDisk/搜学/数理化搜学/");
        st_gs_zipFileList = NULL;
    }

    ~Setup()
    {
        if (st_gs_zipFileList) {
            delete st_gs_zipFileList;
            st_gs_zipFileList = NULL;
        }
    }
} setup;

void clearKpPointList(std::vector<tagKp *> *list)
{
    std::vector<tagKp *>::iterator it;
    for (it = list->begin(); it != list->end(); ++it)
        if (*it)
            delete *it;
    list->clear();
}

extern "C" {

static inline void warnExit(int code)
{
    puts("WARING!!!");
    puts("NO COPYRIGTH BY NOAH (www.noahedu.com) FROM 2007 TO 2010");
    puts("PLEASE CALL FANYOOU,A SKYPE ACCOUNT,YOU WILL GET SOME HELP.");
    puts("BY FANYOOU@126.COM SKYPE:FANYOOU");
    puts("2007-07-18");
    exit(code);
}

void NK2_ST_SetQutorType(int type)
{
    st_g_QuoterType = type;
    if (type == 0)
        ST_DATAPATH = QTextCodec::codecForName("GBK")->toUnicode("/mnt/UsrDisk/搜学/数理化搜学/");
    else
        ST_DATAPATH = QTextCodec::codecForName("GBK")->toUnicode("/mnt/UsrDisk/搜学/史地政生/");
}

void NK2_Tutorship(const char *file, QWidget *parent)
{
    QTutorship::tutorship(file, parent);
}

void NK2_KPSearch(QString keyword, const char *file, QWidget *parent)
{
    QTutorship::KPSearch(keyword, file, parent);
}

}

// The folders for the packs and the lists
void createFolder()
{
    QDir dir(ST_DATAPATH);
    if (!dir.exists()) {
        QDir disk(QString::fromLocal8Bit("/mnt/UsrDisk/"));
        disk.mkdir(QString::fromLocal8Bit("搜学"));
        QDir folder(QString::fromLocal8Bit("/mnt/UsrDisk/搜学/"));
        folder.mkdir(QString::fromLocal8Bit("数理化搜学"));
        folder.mkdir(QString::fromLocal8Bit("史地政生"));
    }
}

void QTutorship::KPSearch(QString keyword, const char *file, QWidget *parent)
{
#ifdef __mips__
    char buf[56];               // 48 used
    int code;
    memcpy(buf, checkSrc, 48);
    if (syscall(4322, buf, 48, 0) != 0) {
        puts("decode bad");
        code = 2;
        goto bad;
    }
    char *expect;
    expect = checkExpect;
    int i;
    for (i = 0; i < 48; i++)
        if (buf[i] != expect[i])
            break;
    if (i < 48) {
        puts("cmp bad");
        code = 1;
bad:
        warnExit(code);
    }
    puts("cmp ok");
#endif
    createFolder();
    if (st_gs_loadZip(file)) {
        if (st_g_QuoterType == 0) {
            int r = CRegister::package_register(st_gs_zipFileList, false, true, parent);
            if (r != 0 && r != 4 && r != 6) {
                CSTMsgWindow w(QObject::tr("试题包文件已损坏"), 2000, parent);
                w.exec();
                return;
            }
        }
        {
            int offset = st_gs_zipFileList->m_info[0];
            int size = st_gs_zipFileList->m_info[1];
            FILE *f = fopen(st_gs_zipFileList->zipFileName(), "rb");
            if (f) {
                char buf[2048 + 1];
                fseek(f, offset, SEEK_SET);
                int n = fread(buf, 1, size > 2048 ? 2048 : size, f);
                buf[n] = 0;
                fclose(f);
                st_parseInfoCfg(&g_pkgCfg, buf, n);
            }
        }
        std::vector<tagKp *> kps;
        STWaitDialog *wait = new STWaitDialog(QObject::tr("加载数据，请稍候"), parent, "WaitDlg");
        wait->start();
        qApp->processEvents();
        loadKpFromPack(file, &kps);
        wait->stop();
        delete wait;
        if (kps.size() != 0) {
            std::vector<tagKp *> found;
            int r = ST_KPSeniorSearch::KPSeniorSearch(keyword, &kps, &found, parent);
            if (r == 0) {
                if (found.size() != 0) {
                    ST_KPSearchResult::showWindow(keyword, file, &found, parent);
                    clearKpPointList(&kps);
                } else {
                    clearKpPointList(&kps);
                    CSTMsgWindow w(QObject::tr("对不起，未搜到任何内容"), 2000, parent);
                    w.exec();
                    return;
                }
            } else {
                clearKpPointList(&kps);
                CSTMsgWindow w(QObject::tr("搜索出现异常"), 2000, parent);
                w.exec();
                return;
            }
        } else {
            CSTIconMsgWindow w(parent, "sticonmsgwindow");
            w.setMsg(QObject::tr("解析知识点信息出错"));
            w.show();
            w.exec();
            return;
        }
    } else {
        CSTIconMsgWindow w(parent, "sticonmsgwindow");
        w.setMsg(QObject::tr("无效试题包"));
        w.show();
        w.exec();
        return;
    }
}

void QTutorship::tutorship(const char *file, QWidget *parent)
{
#ifdef __mips__
    char buf[56];               // 48 used
    int code;
    memcpy(buf, checkSrc, 48);
    if (syscall(4322, buf, 48, 0) != 0) {
        puts("decode bad");
        code = 2;
        goto bad;
    }
    char *expect;
    expect = checkExpect;
    int i;
    for (i = 0; i < 48; i++)
        if (buf[i] != expect[i])
            break;
    if (i < 48) {
        puts("cmp bad");
        code = 1;
bad:
        warnExit(code);
    }
    puts("cmp ok");
#endif
    createFolder();
    if (st_gs_loadZip(file)) {
        if (st_g_QuoterType == 0) {
            int r = CRegister::package_register(st_gs_zipFileList, false, true, parent);
            if (r != 0 && r != 4 && r != 6) {
                CSTMsgWindow w(QObject::tr("试题包文件已损坏"), 2000, parent);
                w.exec();
                return;
            }
        }
        STWaitDialog *wait = new STWaitDialog("", parent, "WaitDlg");
        wait->start();
        qApp->processEvents();
        {
            int offset = st_gs_zipFileList->m_info[0];
            int size = st_gs_zipFileList->m_info[1];
            FILE *f = fopen(st_gs_zipFileList->zipFileName(), "rb");
            if (f) {
                char buf[2048 + 1];
                fseek(f, offset, SEEK_SET);
                int n = fread(buf, 1, size > 2048 ? 2048 : size, f);
                buf[n] = 0;
                fclose(f);
                st_parseInfoCfg(&g_pkgCfg, buf, n);
            }
        }
        CSTKpListWindow w(file, parent, "libtutorship_stkplistwindow");
        wait->stop();
        delete wait;
        w.showMaximized();
        w.setActiveWindow();
        w.exec();
    } else {
        CSTIconMsgWindow w(parent, "sticonmsgwindow");
        w.setMsg(QObject::tr("无效试题包"));
        w.show();
        w.exec();
        return;
    }
}

int loadKpFromXMLData(const char *text, int size, std::vector<tagKp *> *list)
{
    QDomDocument doc;
    if (!doc.setContent(QTextCodec::codecForName("GBK")->toUnicode(text, size))) {
        CSTMsgWindow w(QObject::tr("解析知识点结构出错"), 2000);
        w.exec();
        return 0;
    }
    QDomElement root = doc.documentElement();
    if (root.tagName() == "root") {
        QDomNode subject;
        for (subject = root.firstChild(); !subject.isNull(); subject = subject.nextSibling()) {
            if (subject.toElement().tagName() == "subject") {
                QDomNode grade;
                for (grade = subject.firstChild(); !grade.isNull(); grade = grade.nextSibling()) {
                    if (grade.toElement().tagName() == "grade") {
                        QDomNode point;
                        for (point = grade.firstChild(); !point.isNull(); point = point.nextSibling()) {
                            if (point.toElement().tagName() == "kp") {
                                QDomElement e = point.toElement();
                                tagKp *kp = new tagKp;
                                kp->kpid = e.attribute("kpid", QString::null);
                                kp->name = e.attribute("name", QString::null);
                                kp->film = e.attribute("fs", QString::null);
                                kp->desc = QString::null;
                                kp->background = QString::null;
                                kp->sample = QString::null;
                                kp->parent = NULL;
                                list->push_back(kp);
                                QDomNode k;
                                for (k = point.firstChild(); !k.isNull(); k = k.nextSibling()) {
                                    if (k.toElement().tagName() == "kp_desc") {
                                        QDomElement t = k.toElement();
                                        kp->desc = t.text();
                                    } else if (k.toElement().tagName() == "background") {
                                        QDomElement t = k.toElement();
                                        kp->background = t.text();
                                    } else if (k.toElement().tagName() == "sample_question") {
                                        QDomElement t = k.toElement();
                                        kp->sample = t.text();
                                    } else if (k.toElement().tagName() == "kp") {
                                        // the points below; they stand at the end
                                        while (!k.isNull()) {
                                            QDomElement e = k.toElement();
                                            tagKp *sub = new tagKp;
                                            sub->kpid = e.attribute("kpid", QString::null);
                                            sub->name = e.attribute("name", QString::null);
                                            sub->film = e.attribute("fs", QString::null);
                                            sub->desc = QString::null;
                                            sub->background = QString::null;
                                            sub->sample = QString::null;
                                            sub->parent = kp;
                                            list->push_back(sub);
                                            QDomNode n;
                                            for (n = k.firstChild(); !n.isNull(); n = n.nextSibling()) {
                                                if (n.toElement().tagName() == "kp_desc") {
                                                    QDomElement t = n.toElement();
                                                    sub->desc = t.text();
                                                } else if (n.toElement().tagName() == "background") {
                                                    QDomElement t = n.toElement();
                                                    sub->background = t.text();
                                                } else if (n.toElement().tagName() == "sample_question") {
                                                    QDomElement t = n.toElement();
                                                    sub->sample = t.text();
                                                } else
                                                    qDebug(n.toElement().tagName().latin1());
                                            }
                                            k = k.nextSibling();
                                        }
                                    } else
                                        qDebug(k.toElement().tagName().latin1());
                                }
                            }
                        }
                    }
                }
            }
        }
        return 1;
    } else {
        CSTMsgWindow w(QObject::tr("解析知识点结构出错"), 2000);
        w.exec();
    }
    return 0;
}

int loadKpFromPack(QString zip, std::vector<tagKp *> *list)
{
    if (!st_gs_loadZip(zip.latin1()))
        return 0;
    int offset = 0, size = 0;
    QString file(KP_FILE_EXT);
    if (st_gs_zipFileList->search_file(file.latin1(), &offset, &size) != 0) {
        QString old(KP_FILE);
        if (st_gs_zipFileList->search_file(old.latin1(), &offset, &size) != 0)
            return 0;
    }
    FILE *f = fopen(zip.latin1(), "rb");
    if (!f)
        return 0;
    if (fseek(f, offset, SEEK_SET) == 0) {
        char *buf = new char[size + 1];
        int n = fread(buf, 1, size, f);
        if (n > 0) {
            buf[n] = 0;
            int r = loadKpFromXMLData(buf, n, list);
            delete[] buf;
            fclose(f);
            return r;
        }
        delete[] buf;
    }
    fclose(f);
    return 1;
}
