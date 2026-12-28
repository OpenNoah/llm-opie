#include <stdlib.h>
#include <string.h>
#include <qdatetime.h>
#include <qdir.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qtextcodec.h>
#include <qtextstream.h>

#include "nk2pub.h"
#include "programsalon.h"
#include "psreader.h"
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#include <qpe/noahrootfs.h>
#endif

// The texts for isValid(); nobody uses them.
static const char *s_errorTexts[] __attribute__((used)) = { "正常", "数据包文件不存在", "数据包格式错误", "未知错误" };

static QString s_infoName = "config.txt";
static QString s_iconName = "icon.png";

#define GBK(s) QTextCodec::codecForName("GBK")->fromUnicode(s).data()

PSTReader::PSTReader(const QString &path)
    : PSReader(path)
{
}

PSCReader::PSCReader(const QString &path)
    : PSReader(path)
{
}

PSReader::PSReader(const QString &path)
    : ISOReader(path)
{
    m_name = "";
    m_id = "";
    readPackageInfo();
}

void PSReader::readPackageInfo()
{
    if (m_error != 0)
        return;
    if (!m_mounted) {
        mount();
        if (m_error != 0)
            return;
    }
    QString dir = m_mountPoint;
    if (QFile::exists(dir + "/" + s_infoName)) {
        QFile f(dir + "/" + s_infoName);
        if (f.open(IO_ReadOnly)) {
            QTextStream ts(&f);
            QString line;
            while (!ts.atEnd()) {
                line = ts.readLine();
                int i = line.find(':');
                if (i != -1) {
                    QString key = line.left(i);
                    QString value = line.right(line.length() - i - 1);
                    if (key == QTextCodec::codecForName("GBK")->toUnicode("名称"))
                        m_name = value;
                    else if (key == QTextCodec::codecForName("GBK")->toUnicode("标识"))
                        m_id = value;
                }
            }
            f.close();
        }
    }
    if (QFile::exists(dir + "/" + s_iconName))
        m_icon.load(dir + "/" + s_iconName);
}

ISOReader::ISOReader(const QString &path)
{
    m_error = 0;
    m_fileName = path;
    m_mounted = false;
    m_mountPoint = "";
    m_file = 0;
    createNode();
    mount();
    if (m_mounted)
#ifdef NOAH_HOST_PORT
        m_file = fopen(NOAH_PATH_C(GBK(m_fileName)), "rb");
#else
        m_file = fopen(GBK(m_fileName), "rb");
#endif
}

void ISOReader::mount()
{
    static const char mmc[] = "/mnt/mmc";
    if (m_mounted)
        return;
    if (m_mountPoint == "")
        createNode();
    if (m_error != 0)
        return;
    if (!isExistsSDCard() && m_fileName.contains(mmc) > 0) {
        m_error = 1;
        return;
    }
    if (QFile::exists(m_fileName)) {
#ifdef NOAH_HOST_PORT           // unpacked: mounting takes root
        noahMakeDirs(m_mountPoint);
        m_mounted = noahUnpackIso(m_fileName, m_mountPoint) == 0;
        m_error = m_mounted ? 0 : 2;
#else
        char buf[CMD_SIZE];
        sprintf(buf, "test -d %s || mkdir -p %s", GBK(m_mountPoint), GBK(m_mountPoint));
        system(buf);
        sprintf(buf, "mount -t iso9660 -o iocharset=cp936 \"%s\" %s -o loop ", GBK(m_fileName), GBK(m_mountPoint));
        if (system(buf) != 0) {
            m_error = 2;
            m_mounted = false;
            printf("Error: mount %s on %s error\n", GBK(m_fileName), GBK(m_mountPoint));
        } else {
            m_mounted = true;
            m_error = 0;
        }
#endif
    } else {
        printf("Error: file %s not exists, mount failed\n", GBK(m_fileName));
        m_error = 1;
        m_mounted = false;
    }
}

// The folder has size and time of the file as its name
void ISOReader::createNode()
{
    QFileInfo info(m_fileName);
    if (info.exists()) {
        char name[256] = "";
        char buf[CMD_SIZE];
        sprintf(name, "%d_%02d%02d%02d%03d", info.size(), info.lastModified().time().hour(),
                info.lastModified().time().minute(), info.lastModified().time().second(),
                info.lastModified().time().msec());
        m_mountPoint = TEMP_DIR;
        m_mountPoint += QString(name);
#ifdef NOAH_HOST_PORT           // two packages of one size and time have to differ, too
        static int number;
        m_mountPoint += "_" + QString::number(++number);
        noahMakeDirs(m_mountPoint);
#else
        strcpy(name, GBK(m_mountPoint));
        QDir dir(m_mountPoint);
        if (dir.exists())
            sprintf(buf, "umount %s ", GBK(m_mountPoint));
        else
            sprintf(buf, "test -d %s || mkdir -p %s", name, name);
        system(buf);
#endif
    } else
        m_error = 1;
}

PSTReader::~PSTReader()
{
}

PSCReader::~PSCReader()
{
}

PSReader::~PSReader()
{
}

ISOReader::~ISOReader()
{
    if (m_file) {
        fclose(m_file);
        m_file = 0;
    }
    umount();
    deleteNode();
}

int PSTReader::isValid()
{
    if (m_error == 0 && id() != "PST")
        m_error = 2;
    return m_error;
}

int PSCReader::isValid()
{
    if (m_error == 0 && id() != "PSC")
        m_error = 2;
    return m_error;
}

void ISOReader::deleteNode()
{
#ifdef NOAH_HOST_PORT
    if (!m_mountPoint.isEmpty())
        noahRemove(m_mountPoint);
#else
    char buf[CMD_SIZE];
    sprintf(buf, "umount %s ", GBK(m_mountPoint));
    system(buf);
    sprintf(buf, "rm -rf %s", GBK(m_mountPoint));
    system(buf);
#endif
}

void ISOReader::umount()
{
    if (!m_mounted)
        return;
#ifdef NOAH_HOST_PORT
    noahRemoveAll(m_mountPoint + "/");
#else
    char buf[CMD_SIZE];
    sprintf(buf, "umount %s ", (const char *)QTextCodec::codecForName("GBK")->fromUnicode(m_mountPoint));
    system(buf);
#endif
    m_mounted = false;
}

void losetupLoop()
{
#ifndef NOAH_HOST_PORT
    char buf[CMD_SIZE];
    for (int i = 0; i < 8; i++) {
        sprintf(buf, "losetup -d /dev/loop%d", i);
        system(buf);
    }
#endif
}
