// libdesktopsearch.so (np1501): the calls that other programs use. np1501/notes/60-system-programs.md
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/vfs.h>
#include <qapplication.h>
#include <qtextcodec.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qtextstream.h>
#include <qpe/qpeapplication.h>
#include <qpe/config.h>
#include <qpe/applnk.h>
#include <qpe/global.h>
#include <SearchEngine.h>
#include "nsldsearch.h"
#include "dstypemanager.h"
#include "dssortscan.h"
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#include <qpe/noahrootfs.h>
#endif

void NSLD_Search_classType(QStringList &types)
{
    types.clear();
    QStringList dirs;
    dirs.clear();
    if (NSLD_Search_judgeSD()) {
        dirs.append(DS_DIR_USRDISK);
        dirs.append(DS_DIR_SD);
    } else
        dirs.append(DS_DIR_USRDISK);
    for (QStringList::Iterator it = dirs.begin(); it != dirs.end(); it++) {
        QFile file(QTextCodec::codecForName("gbk")->toUnicode(*it) + "type.dat");
        if (file.exists()) {
            if (!file.open(IO_ReadOnly)) {
                puts("read file first failed~");
                return;
            }
            QTextStream ts(&file);
            while (!ts.atEnd()) {
                QString line = ts.readLine().stripWhiteSpace();
                int pos = line.find("<br>");
                QString name = line.left(pos);
                QString date = line.right(line.length() - pos - 4);
                if (NSLD_Search_compare(types, name) == -1)
                    types.append(name);
            }
            file.close();
        } else
            puts("no class type~");
    }
}

void NSLD_Search_classFileList(const QString &type, QStringList &files)
{
    files.clear();
    QStringList dirs;
    dirs.clear();
    if (NSLD_Search_judgeSD()) {
        dirs.append(DS_DIR_USRDISK);
        dirs.append(DS_DIR_SD);
    } else
        dirs.append(DS_DIR_USRDISK);
    for (QStringList::Iterator it = dirs.begin(); it != dirs.end(); ++it) {
        QFile file(QTextCodec::codecForName("gbk")->toUnicode(*it) + type + ".dat");
        if (file.exists()) {
            if (!file.open(IO_ReadOnly)) {
                puts("read file failed~");
                return;
            }
            QTextStream ts(&file);
            while (!ts.atEnd())
                files.append(ts.readLine().stripWhiteSpace());
            file.close();
        } else
            puts("someType is not exists~");
    }
}

int NSLD_Search_compare(const QStringList &list, const QString &s)
{
#ifdef NOAH_HOST_PORT           // the callers only want to know if it is there: no sorted copy each time
    return list.findIndex(s);
#else
    QStringList l = list;
    QString str = s;
    l.sort();
    int high = l.count() - 1;
    int low = 0;
    while (low <= high) {
        int mid = (high + low) / 2;
        if (l[mid] == str)
            return mid;
        if (l[mid] > str)
            high = mid - 1;
        else
            low = mid + 1;
    }
    return -1;
#endif
}

int NSLD_Search_execAPP(const QString &file)
{
    QString path = file;
    QFileInfo fi(path);
    QString ext = fi.extension(FALSE);
    QString dir = getenv("OPIEDIR");
    Config cfg(dir + "/apps/resourcemanager.app", Config::File);
    cfg.setGroup("MineType");
    QString app = cfg.readEntryDirect(ext.lower());
    if (app.isNull() || app.isEmpty())
        return 1;
    AppLnk lnk(QPEApplication::qpeDir() + app);
    if (lnk.isValid()) {
        Global::terminate(&lnk);
#ifdef NOAH_HOST_PORT           // also without the desktop
        if (!noahLaunch(lnk.exec(), path))
            noahNotSupported();
        return 0;
#endif
        QString cmd = QString("%1######%2").arg(lnk.exec()).arg(path);
        Global::xxExecute(QTextCodec::codecForName("gbk")->toUnicode((const char *)cmd.local8Bit()));
        return 0;
    }
    return -1;
}

void NSLD_Search_showInterface(QWidget *parent)
{
    QTextCodec *old = qApp->defaultCodec();
    qApp->setDefaultCodec(QTextCodec::codecForName("gbk"));
    DSTypeManager *w = new DSTypeManager(parent, "typemanager");
    if (w) {
        w->showMaximized();
        w->exec(FALSE);
        qApp->setDefaultCodec(old);
    } else
        printf("分配内存有误");
}

void NSLD_Search_showCatalog(void (*fn)(const QStringList &), QWidget *parent)
{
    QTextCodec *old = qApp->defaultCodec();
    qApp->setDefaultCodec(QTextCodec::codecForName("gbk"));
    DSSortScan *w = new DSSortScan(fn, parent);
    if (w) {
        w->showMaximized();
        w->exec(FALSE);
        qApp->setDefaultCodec(old);
    } else
        printf("分配内存有误");
}

bool NSLD_Search_judgeSD()
{
#ifdef NOAH_HOST_PORT           // no card here
    return false;
#else
    char buf[7];
    FILE *fp = fopen("/proc/jz/mmc", "rb");
    if (!fp) {
        puts("error: open '/proc/jz/mmc'file fail ");
        return false;
    }
    if (fread(buf, 1, 6, fp) != 6) {
        puts("error: read sd file fail");
        fclose(fp);
        return false;
    }
    fclose(fp);
    buf[6] = 0;
    return strcmp(buf, "INSERT") == 0;
#endif
}

unsigned int GetDiskFreeSize(const char *path)
{
    struct statfs fs;
#ifdef NOAH_HOST_PORT           // vendor: 32 bits, wrong from 4 GB on
    if (statfs(NOAH_PATH_C(path), &fs) != 0)
        return 0;
    const double size = (double)fs.f_bsize * fs.f_bfree;
    return size > 0x7fffffff ? 0x7fffffff : (unsigned int)size;
#else
    int n = 0;

    sync();
    system("cat /proc/jz/ssfdc");
    if (statfs(path, &fs) == 0)
        n = fs.f_bsize * fs.f_bfree;       // RE: 32 bits, wrong from 4 GB on
    return n;
#endif
}

int get_file_size(const char *file)
{
    struct stat st;
#ifdef NOAH_HOST_PORT
    if (stat(NOAH_PATH_C(file), &st) == -1)
#else
    if (stat(file, &st) == -1)
#endif
        return -1;
    return st.st_size;
}
