// The calls into libqview.so: the search, the lists of wrong and of favourite questions, one question or paper by its number.
#include "qview.h"

#include <ctype.h>
#include <dlfcn.h>
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/syscall.h>
#include <unistd.h>

#include <qdir.h>
#include <qstringlist.h>
#include <qtextcodec.h>
#include <qpeapplication.h>

#include "../../noah-apps/nk2public/src/tqcrypt.h"
#include "cbtsearchthread.h"
#include "cmsgwindow.h"
#include "cresultwindow.h"
#include "crubriclistwindow.h"
#include "csearchresult.h"
#include "csearchthread.h"
#include "qvreadzip.h"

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

int gs_loadZip(const char *file)
{
    if (gs_zipFileList) {
        if (strcmp(gs_zipFileList->zipFileName(), file) == 0)
            return 1;
        if (gs_zipFileList) {
            delete gs_zipFileList;
            gs_zipFileList = NULL;
        }
    }
    gs_zipFileList = new CReadZip(file);
    if (gs_zipFileList->init())
        return 1;
    delete gs_zipFileList;
    gs_zipFileList = NULL;
    return 0;
}

int gs_nFontSize = 16;
int qv_g_QuoterType;
QString OPIEDIR = "";
QString QV_ICONPATH = "";
QString QV_DATAPATH = "";
CReadZip *gs_zipFileList;
void *m_libHandle;
SearchQuestion *(*BTCreate)();
void (*BTDestroy)(SearchQuestion *);
SearchQuestion *g_sqSearch;

// Sets the paths when the library is loaded, and frees what the searches leave when it is unloaded
static struct Setup
{
    Setup()
    {
        OPIEDIR = QPEApplication::qpeDir();
        QV_ICONPATH = OPIEDIR + "pics/np1000/noahask/";
        QV_DATAPATH = QTextCodec::codecForName("GBK")->toUnicode("/mnt/UsrDisk/搜学/数理化搜学/");
        gs_zipFileList = NULL;
        g_rlResult.setAutoDelete(true);
        g_psrList.setAutoDelete(true);
    }

    ~Setup()
    {
        if (gs_zipFileList) {
            delete gs_zipFileList;
            gs_zipFileList = NULL;
        }
        if (g_sqSearch) {
            BTDestroy(g_sqSearch);
            g_sqSearch = NULL;
        }
        if (m_libHandle) {
            dlclose(m_libHandle);
            m_libHandle = NULL;
        }
    }
} setup;

extern "C" {

int NK2_Get_Registered_Info(char *info)
{
    return CRegister::get_registered_info(info);
}

}

static inline void warnExit(int code)
{
    puts("WARING!!!");
    puts("NO COPYRIGTH BY NOAH (www.noahedu.com) FROM 2007 TO 2010");
    puts("PLEASE CALL FANYOOU,A SKYPE ACCOUNT,YOU WILL GET SOME HELP.");
    puts("BY FANYOOU@126.COM SKYPE:FANYOOU");
    puts("2007-07-18");
    exit(code);
}

// The first number of a version
int getMajor(const char *version)
{
    if (!version)
        return 0;
    const char *p = version;
    for (; *p; p++) {
        int c = *p;
        if (c >= '0' && c <= '9')
            break;
    }
    return atoi(p);
}

extern "C" {

int NK2_IsRegister(QString &zip)
{
    if (!gs_loadZip(zip.latin1())) {
        printf("Error: load package failed\n");
        return 1;
    }
    return CRegister::isRegisted(gs_zipFileList);
}

int NK2_DoRegister(QString &zip, QWidget *parent)
{
    if (!gs_loadZip(zip.latin1())) {
        printf("Error: load package failed\n");
        return 1;
    }
    return CRegister::doRegister(gs_zipFileList, parent);
}

void NK2_QV_SetQutorType(int type)
{
    qv_g_QuoterType = type;
    if (type == 0)
        QV_DATAPATH = QTextCodec::codecForName("GBK")->toUnicode("/mnt/UsrDisk/搜学/数理化搜学/");
    else
        QV_DATAPATH = QTextCodec::codecForName("GBK")->toUnicode("/mnt/UsrDisk/搜学/史地政生/");
}

}

void QView::Review(QWidget *parent)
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
    CReviewWindow w(parent, "libqview_reviewwindow");
    w.setCaption(CReviewWindow::tr("错题回顾"));
    w.showMaximized();
    w.exec();
}

extern "C" void NK2_Favorite(QWidget *parent)
{
    QView::Favorite(parent);
}

void QView::Favorite(QWidget *parent)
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
    CFavoriteWindow w(parent, "libqview_favoritewindow");
    w.setCaption(CFavoriteWindow::tr("我的收藏夹"));
    w.showMaximized();
    w.exec();
}

extern "C" {

void NK2_Review(QWidget *parent)
{
    QView::Review(parent);
}

int NK2_TasteExam(QString &zip, QWidget *parent)
{
    if (!gs_loadZip(zip.latin1())) {
        CMsgWindow w(QObject::tr("加载试题包文件失败"), 2000, NULL);
        w.exec();
        return 1;
    }
    return CRegister::canDoExamOrNot(gs_zipFileList, parent);
}

// count questions of the pack from the number order on
void NK2_SearchByOrderID(int order, int count, QString &zip)
{
    QDir dir(QV_DATAPATH);
    if (!dir.exists()) {
        QDir disk(QString::fromLocal8Bit("/mnt/UsrDisk/"));
        disk.mkdir(QString::fromLocal8Bit("搜学"));
        QDir folder(QString::fromLocal8Bit("/mnt/UsrDisk/搜学/"));
        folder.mkdir(QString::fromLocal8Bit("数理化搜学"));
        folder.mkdir(QString::fromLocal8Bit("史地政生"));
    }
    if (order <= 0 || count <= 0) {
        CMsgWindow w(QObject::tr("查询参数不正确"), 2000, NULL);
        w.exec();
        return;
    }
    g_rlResult.clear();
    g_TotalCount = 0;
    if (!gs_loadZip(zip.local8Bit())) {
        CMsgWindow w(QObject::tr("加载试题包文件失败"), 2000, NULL);
        w.exec();
        return;
    }
    int indexOffset = 0, indexSize = 0, dataOffset = 0, dataSize = 0;
    if (gs_zipFileList->search_file("topic.math/sort_id.index", &indexOffset, &indexSize) != 0) {
        CMsgWindow w(QObject::tr("试题包未包含sort_id.index文件"), 2000, NULL);
        w.exec();
        return;
    }
    if (gs_zipFileList->search_file("topic.math/data", &dataOffset, &dataSize) != 0) {
        CMsgWindow w(QObject::tr("试题包未包含data文件"), 2000, NULL);
        w.exec();
        return;
    }
    FILE *f = fopen(zip.local8Bit(), "rb");
    if (f) {
        fseek(f, indexOffset, SEEK_SET);
        int n;
        fread(&n, 4, 1, f);
        int *offsets = new int[n];
        int *sizes = new int[n];
        for (int i = 0; i < n; i++) {
            fread(&offsets[i], 4, 1, f);
            fread(&sizes[i], 4, 1, f);
        }
        for (int i = order - 1; i < n && count != g_TotalCount; i++) {
            g_TotalCount++;
            g_rlResult.append(new CRubricIndex(zip.local8Bit(), offsets[i] + dataOffset, sizes[i]));
        }
        delete[] offsets;
        delete[] sizes;
        fclose(f);
    } else {
        CMsgWindow w(QObject::tr("打开试题包文件失败"), 2000, NULL);
        w.exec();
        return;
    }
    if (g_rlResult.count() > 0) {
        CResultWindow w(NULL, NULL, "libqview_resultwindow");
        w.showMaximized();
        w.exec();
    } else {
        CMsgWindow w(QObject::tr("未找到相应试题"), 2000, NULL);
        w.exec();
        return;
    }
}

// The question with this number
void NK2_SearchByID(QString &id, QString &zip)
{
    QDir dir(QV_DATAPATH);
    if (!dir.exists()) {
        QDir disk(QString::fromLocal8Bit("/mnt/UsrDisk/"));
        disk.mkdir(QString::fromLocal8Bit("搜学"));
        QDir folder(QString::fromLocal8Bit("/mnt/UsrDisk/搜学/"));
        folder.mkdir(QString::fromLocal8Bit("数理化搜学"));
        folder.mkdir(QString::fromLocal8Bit("史地政生"));
    }
    g_rlResult.clear();
    g_TotalCount = 0;
    if (!gs_loadZip(zip.local8Bit())) {
        CMsgWindow w(QObject::tr("加载试题包文件失败"), 2000, NULL);
        w.exec();
        return;
    }
    int indexOffset = 0, indexSize = 0, dataOffset = 0, dataSize = 0;
    if (gs_zipFileList->search_file("topic.math/sort_id.index", &indexOffset, &indexSize) != 0) {
        CMsgWindow w(QObject::tr("试题包未包含sort_id.index文件"), 2000, NULL);
        w.exec();
        return;
    }
    if (gs_zipFileList->search_file("topic.math/data", &dataOffset, &dataSize) != 0) {
        CMsgWindow w(QObject::tr("试题包未包含data文件"), 2000, NULL);
        w.exec();
        return;
    }
    FILE *f = fopen(zip.local8Bit(), "rb");
    if (f) {
        fseek(f, indexOffset, SEEK_SET);
        int n;
        fread(&n, 4, 1, f);
        int *offsets = new int[n];
        int *sizes = new int[n];
        for (int i = 0; i < n; i++) {
            fread(&offsets[i], 4, 1, f);
            fread(&sizes[i], 4, 1, f);
        }
        int low = 0, high = n - 1;
        while (low <= high) {
            int middle = (low + high) / 2;
            fseek(f, offsets[middle] + dataOffset, SEEK_SET);
            char *buf = new char[sizes[middle] + 1];
            memset(buf, 0, sizes[middle] + 1);
            fread(buf, 1, sizes[middle], f);
            decrypt_one_tq((unsigned char *)buf, offsets[middle], sizes[middle]);
            QString text = QTextCodec::codecForName("GBK")->toUnicode(buf, sizes[middle]);
            int from = text.find("qid");
            from = text.find('"', from);
            int to = text.find('"', from + 1);
            QString found = text.mid(from + 1, to - from - 1);
            if (id == found) {
                // RE: vendor: buf is not freed here
                g_TotalCount = 1;
                g_rlResult.append(new CRubricIndex(zip.local8Bit(), offsets[middle] + dataOffset, sizes[middle]));
                break;
            }
            if (id < found)
                high = middle - 1;
            else
                low = middle + 1;
            delete[] buf;
        }
        delete[] offsets;
        delete[] sizes;
        fclose(f);
    } else {
        CMsgWindow w(QObject::tr("打开试题包文件失败"), 2000, NULL);
        w.exec();
        return;
    }
    if (g_rlResult.count() > 0) {
        CResultWindow w(NULL, NULL, "libqview_resultwindow");
        w.showMaximized();
        w.exec();
    } else {
        CMsgWindow w(QObject::tr("未找到相应试题"), 2000, NULL);
        w.exec();
        return;
    }
}

}

// The places of the parts of a pack that say what it is: lines "name=value"
void parseInfoCfg(TPackageInfoCfg *cfg, const char *text, int size)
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

// option 0 and 1: the text of the questions, others: knowledge point or paper
void QView::Search(QStringList *packages, QString &keyword, int option, int level, QWidget *parent)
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
    QDir dir(QV_DATAPATH);
    if (!dir.exists()) {
        QDir disk(QString::fromLocal8Bit("/mnt/UsrDisk/"));
        disk.mkdir(QString::fromLocal8Bit("搜学"));
        QDir folder(QString::fromLocal8Bit("/mnt/UsrDisk/搜学/"));
        folder.mkdir(QString::fromLocal8Bit("数理化搜学"));
        folder.mkdir(QString::fromLocal8Bit("史地政生"));
    }
    TPackageInfoCfg cfg;
    if (packages->count() > 0) {
        if (!gs_loadZip(packages->first().local8Bit())) {
            CMsgWindow w(QObject::tr("加载试题包文件失败"), 2000, parent);
            w.exec();
            return;
        }
        if (qv_g_QuoterType == 0) {
            int r = CRegister::package_register(gs_zipFileList, false, true, parent);
            if (r != 0 && r != 4 && r != 6) {
                CMsgWindow w(QObject::tr("试题包文件已损坏"), 2000, parent);
                w.exec();
                return;
            }
        }
        int offset = gs_zipFileList->m_info[0];
        int size = gs_zipFileList->m_info[1];
        FILE *f = fopen(gs_zipFileList->zipFileName(), "rb");
        if (f) {
            fseek(f, offset, SEEK_SET);
            char text[2049];
            size = fread(text, 1, size > 2048 ? 2048 : size, f);
            text[size] = 0;
            fclose(f);
            parseInfoCfg(&cfg, text, size);
        }
    } else {
        CMsgWindow w(QObject::tr("无试题包可进行搜索"), 2000, parent);
        w.show();
        w.exec();
        return;
    }
    g_sKeyword = keyword;
    g_nLevel = level;
    g_nOption = option;
    g_slPackage = *packages;
    if (option == 0 || option == 1) {
        if (m_libHandle) {
            if (g_sqSearch) {
                BTDestroy(g_sqSearch);
                g_sqSearch = NULL;
            }
            dlclose(m_libHandle);
            m_libHandle = NULL;
        }
        if (getMajor(cfg.version.latin1()) < 2)
            m_libHandle = dlopen("libbtsoft.so", RTLD_LAZY);
        else
            m_libHandle = dlopen("libbtsoft.2.0.0.so", RTLD_LAZY);
        if (m_libHandle) {
            BTCreate = (SearchQuestion *(*)())dlsym(m_libHandle, "create");
            BTDestroy = (void (*)(SearchQuestion *))dlsym(m_libHandle, "destroy");
            CBTSearchThread w(parent);
            w.show();
            w.start();
            w.exec(false);
        } else {
            BTCreate = NULL;
            BTDestroy = NULL;
            CMsgWindow w(QObject::tr("题库与引擎版本不兼容"), 2000, parent);
            w.exec();
        }
    } else {
        CSearchThread w(parent);
        w.show();
        w.start();
        w.exec(false);
    }
}

extern "C" {

void NK2_Search(QStringList *packages, QString &keyword, int option, int level, QWidget *parent)
{
    QView::Search(packages, keyword, option, level, parent);
}

// The questions with these numbers, with any signs between them
void NK2_SearchByIDs(QString &ids, QString &zip)
{
    QDir dir(QV_DATAPATH);
    if (!dir.exists()) {
        QDir disk(QString::fromLocal8Bit("/mnt/UsrDisk/"));
        disk.mkdir(QString::fromLocal8Bit("搜学"));
        QDir folder(QString::fromLocal8Bit("/mnt/UsrDisk/搜学/"));
        folder.mkdir(QString::fromLocal8Bit("数理化搜学"));
        folder.mkdir(QString::fromLocal8Bit("史地政生"));
    }
    g_rlResult.clear();
    g_TotalCount = 0;
    if (!gs_loadZip(zip.local8Bit())) {
        CMsgWindow w(QObject::tr("加载试题包文件失败"), 2000, NULL);
        w.exec();
        return;
    }
    int indexOffset = 0, indexSize = 0, dataOffset = 0, dataSize = 0;
    if (gs_zipFileList->search_file("topic.math/sort_id.index", &indexOffset, &indexSize) != 0) {
        CMsgWindow w(QObject::tr("试题包未包含sort_id.index文件"), 2000, NULL);
        w.exec();
        return;
    }
    if (gs_zipFileList->search_file("topic.math/data", &dataOffset, &dataSize) != 0) {
        CMsgWindow w(QObject::tr("试题包未包含data文件"), 2000, NULL);
        w.exec();
        return;
    }
    FILE *f = fopen(zip.local8Bit(), "rb");
    if (f) {
        fseek(f, indexOffset, SEEK_SET);
        int n;
        fread(&n, 4, 1, f);
        int *offsets = new int[n];
        int *sizes = new int[n];
        for (int i = 0; i < n; i++) {
            fread(&offsets[i], 4, 1, f);
            fread(&sizes[i], 4, 1, f);
        }
        QString id;
        int i = -1;
        do {
            id = QString::null;
            for (i++; i < ids.length() && ids.at(i) >= '0' && ids.at(i) <= '9'; i++)
                id += ids.at(i);
            if (id != QString::null && id != "") {
                int low = 0, high = n - 1;
                while (low <= high) {
                    int middle = (low + high) / 2;
                    fseek(f, offsets[middle] + dataOffset, SEEK_SET);
                    char *buf = new char[sizes[middle] + 1];
                    memset(buf, 0, sizes[middle] + 1);
                    fread(buf, 1, sizes[middle], f);
                    decrypt_one_tq((unsigned char *)buf, offsets[middle], sizes[middle]);
                    QString text = QTextCodec::codecForName("GBK")->toUnicode(buf, sizes[middle]);
                    int from = text.find("qid");
                    from = text.find('"', from);
                    int to = text.find('"', from + 1);
                    QString found = text.mid(from + 1, to - from - 1);
                    if (id == found) {
                        // RE: vendor: buf is not freed here
                        g_TotalCount++;
                        g_rlResult.append(new CRubricIndex(zip.local8Bit(), offsets[middle] + dataOffset, sizes[middle]));
                        break;
                    }
                    if (id < found)
                        high = middle - 1;
                    else
                        low = middle + 1;
                    delete[] buf;
                }
            }
        } while (i < ids.length());
        delete[] offsets;
        delete[] sizes;
        fclose(f);
    } else {
        CMsgWindow w(QObject::tr("打开试题包文件失败"), 2000, NULL);
        w.exec();
        return;
    }
    if (g_rlResult.count() > 0) {
        CResultWindow w(NULL, NULL, "libqview_resultwindow");
        w.showMaximized();
        w.exec();
    } else {
        CMsgWindow w(QObject::tr("未找到相应试题"), 2000, NULL);
        w.exec();
        return;
    }
}

}
