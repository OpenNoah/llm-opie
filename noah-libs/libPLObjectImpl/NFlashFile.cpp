#include "NFlash.h"
#include <limits.h>
#include <qfile.h>
#include <qobject.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <stdio.h>
#include <stdlib.h>
#include "md5.h"
#include "nwe.h"
extern "C" {
#include "noahplay.h"
}

/* 32 bits as in noahplay.h. RE: the vendor's type is unsigned long, the name of NoahFread says so. */
#if ULONG_MAX == 0xffffffffUL
typedef unsigned long DWORD;
#else
typedef unsigned int DWORD;
#endif

int NoahFread(DWORD pos, unsigned char *buf, DWORD len, DWORD *done, void *file);

/* RE: vendor: the decrypted lesson is written to /tmp, all of them are removed with any object's
   creation, destruction and before the next one is written. */
#define REMOVE_DECRYPTED "rm /tmp/*.twe -f"

#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#include <qpe/noahrootfs.h>
#include <qdir.h>
void noahRemoveLessons()
{
    const QStringList files = QDir("/tmp").entryList("*.twe", QDir::Files);
    for (QStringList::ConstIterator it = files.begin(); it != files.end(); ++it)
        noahRemove("/tmp/" + *it);
}
#define system(command) noahRemoveLessons()
#define fopen(name, mode) fopen(NOAH_PATH_C(name), mode)
#endif

QString NFlashFile::getName()
{
    QString name;

    name = getFilePath();

    int length = name.length();
    int pos = -1;
    int start;

    do {
        start = pos + 1;
        pos = name.find(QRegExp("[/]"), start);
    } while (pos != -1);
    name = name.mid(start, length);
    pos = name.find(QRegExp("[.]"), 0);
    name = name.mid(0, pos);
    return name;
}

List<Group> *NFlashFile::getGroups()
{
    if (!QFile::exists(getFilePath()))
        return new List<Group>;

    ResourceDAO *dao = gDAOFactory->createProductResourceDAO();
    List<Group> *groups = dao->getGroups(this);

    delete dao;
    return groups;
}

QString NFlashFile::getHeadword(int index)
{
    printf("NFlashFile::getHeadword and index=%d\n", index);

    QString head;
    QString newPath;
    QString path;

    path = getFilePath();
    newPath = NewPath(getFilePath() + getFileMd5());
    if (!DecodeFile(path, newPath))
        return head;
    if (m_count <= 0 || index >= m_count)
        return head;

    int size = m_table[index * 6 + 1];
    int offset = m_table[index * 6];
    char *text = (char *)malloc(size + 1);

    memset(text, 0, size + 1);
    if (AnasyleFile(newPath, offset, text, size)) {
        head = QTextCodec::codecForName("gbk")->toUnicode(text);
        head = head.replace(QRegExp(QObject::tr("｀")), "`");
        head = head.replace(QRegExp(QObject::tr("～")), "~");
        head = head.replace(QRegExp(QObject::tr("１")), "1");
        head = head.replace(QRegExp(QObject::tr("！")), "!");
        head = head.replace(QRegExp(QObject::tr("２")), "2");
        head = head.replace(QRegExp(QObject::tr("＠")), "@");
        head = head.replace(QRegExp(QObject::tr("３")), "3");
        head = head.replace(QRegExp(QObject::tr("＃")), "#");
        head = head.replace(QRegExp(QObject::tr("４")), "4");
        head = head.replace(QRegExp(QObject::tr("￥")), "$");
        head = head.replace(QRegExp(QObject::tr("５")), "5");
        head = head.replace(QRegExp(QObject::tr("％")), "%");
        head = head.replace(QRegExp(QObject::tr("６")), "6");
        head = head.replace(QRegExp(QObject::tr("…")), "^");
        head = head.replace(QRegExp(QObject::tr("７")), "7");
        head = head.replace(QRegExp(QObject::tr("＆")), "&");
        head = head.replace(QRegExp(QObject::tr("８")), "8");
        head = head.replace(QRegExp(QObject::tr("×")), "*");
        head = head.replace(QRegExp(QObject::tr("９")), "9");
        head = head.replace(QRegExp(QObject::tr("（")), "(");
        head = head.replace(QRegExp(QObject::tr("０")), "0");
        head = head.replace(QRegExp(QObject::tr("）")), ")");
        head = head.replace(QRegExp(QObject::tr("－")), "-");
        head = head.replace(QRegExp(QObject::tr("—")), "_");
        head = head.replace(QRegExp(QObject::tr("＝")), "=");
        head = head.replace(QRegExp(QObject::tr("＋")), "+");
        head = head.replace(QRegExp(QObject::tr("［")), "[");
        head = head.replace(QRegExp(QObject::tr("｛")), "2");
        head = head.replace(QRegExp(QObject::tr("］")), "]");
        head = head.replace(QRegExp(QObject::tr("｝")), "2");
        head = head.replace(QRegExp(QObject::tr("、")), ",");
        head = head.replace(QRegExp(QObject::tr("＼")), "2");
        head = head.replace(QRegExp(QObject::tr("；")), ";");
        head = head.replace(QRegExp(QObject::tr("：")), ";");
        head = head.replace(QRegExp(QObject::tr("＂")), "\"");
        head = head.replace(QRegExp(QObject::tr("‘")), "'");
        head = head.replace(QRegExp(QObject::tr("’")), "'");
        head = head.replace(QRegExp(QObject::tr("，")), ",");
        head = head.replace(QRegExp(QObject::tr("＜")), "<");
        head = head.replace(QRegExp(QObject::tr("。")), ".");
        head = head.replace(QRegExp(QObject::tr("＞")), ">");
        head = head.replace(QRegExp(QObject::tr("／")), "/");
        head = head.replace(QRegExp(QObject::tr("？")), "?");
        head = head.replace(QRegExp(QObject::tr("△")), "*");
        head = head.replace(QRegExp(QObject::tr("^\\*")), "");
        head = head.replace(QRegExp(QObject::tr("^\\~")), "");
        head = head.replace(QRegExp(QObject::tr("^\\!")), "");
        head = head.replace(QRegExp(QObject::tr("^\\@")), "");
        head = head.replace(QRegExp(QObject::tr("^\\#")), "");
        head = head.replace(QRegExp(QObject::tr("^\\$")), "");
        head = head.replace(QRegExp(QObject::tr("^\\%")), "");
        head = head.replace(QRegExp(QObject::tr("^\\^")), "");
        head = head.replace(QRegExp(QObject::tr("^\\&")), "");
        head = head.replace(QRegExp(QObject::tr("^\\?")), "");
        head = head.replace(QRegExp(QObject::tr("^\\`")), "");
    }
    printf("pHead=%s\n", (const char *)head.local8Bit());
    free(text);
    return head;
}

QByteArray *NFlashFile::getPronunciation(int index)
{
    printf("NFlashFile::getPronunciation and index=%d\n", index);

    QString newPath;
    QString path;

    path = getFilePath();
    newPath = NewPath(getFilePath() + getFileMd5());
    if (!DecodeFile(path, newPath))
        return 0;
    if (m_count <= 0 || index >= m_count)
        return 0;

    int size = m_table[index * 6 + 5];
    int offset = m_table[index * 6 + 4];
    char *data = (char *)malloc(size);
    QByteArray *sound = 0;

    memset(data, 0, size);
    if (AnasyleFile(newPath, offset, data, size)) {
        sound = new QByteArray(size);
        sound->duplicate(data, size);
        printf("getPronunciation ok\n");
    }
    free(data);
    return sound;
}

/* RE: vendor: the text is read without a byte for its end. */
QString NFlashFile::getExplain(int index)
{
    printf("NFlashFile::getExplain and index=%d\n", index);

    QString explain;
    QString newPath;
    QString path;

    path = getFilePath();
    newPath = NewPath(getFilePath() + getFileMd5());
    if (!DecodeFile(path, newPath))
        return explain;
    if (m_count <= 0 || index >= m_count)
        return explain;

    int size = m_table[index * 6 + 3];
    int offset = m_table[index * 6 + 2];
#ifdef NOAH_HOST_PORT      /* with an end */
    char *text = (char *)malloc(size + 1);

    memset(text, 0, size + 1);
#else
    char *text = (char *)malloc(size);

    memset(text, 0, size);
#endif
    if (AnasyleFile(newPath, offset, text, size))
        explain = QTextCodec::codecForName("gbk")->toUnicode(text);
    printf("pExplain=%s\n", (const char *)explain.local8Bit());
    free(text);
    return explain;
}

int NFlashFile::getWordCount()
{
    QString newPath;
    QString path;

    path = getFilePath();
    newPath = NewPath(getFilePath() + getFileMd5());
    if (!DecodeFile(path, newPath))
        return 0;
    return m_count;
}

QString NFlashFile::getFilePath()
{
    QString path;
    NFlashFileListItem *item = ((NFlashFileList *)m_package)->getItem(m_index);

    if (item) {
        path = item->filePath();
        delete item;
    }
    return path;
}

QString NFlashFile::getFileMd5()
{
    QString md5;
    NFlashFileListItem *item = ((NFlashFileList *)m_package)->getItem(m_index);

    if (item) {
        md5 = item->md5();
        delete item;
    }
    return md5;
}

/* The decrypted file: the MD5 of the lesson's path and date */
QString NFlashFile::NewPath(QString text)
{
    QString path;
    char hex[38] = "";
    char buf[500];
    MD5_CTX md5;

    memset(buf, 0, sizeof(buf));
    strcpy(buf, QTextCodec::codecForName("gbk")->fromUnicode(text));
    MD5Init(&md5);
    MD5Update(&md5, (unsigned char *)buf, sizeof(buf));
    MD5Final(&md5);
    for (int i = 0; i < 16; i++)
        sprintf(hex + i * 2, "%02x", md5.digest[i]);
    memset(buf, 0, sizeof(buf));
    strcpy(buf, "/tmp/");
    strcat(buf, hex);
    strcat(buf, ".twe");
    path = QTextCodec::codecForName("gbk")->toUnicode(buf);
    return path;
}

int NFlashFile::DecodeFile(QString path, QString newPath)
{
    unsigned int done = 0;
    QString unused;
    char name[500];

#ifdef NOAH_HOST_PORT      /* another object has removed the file: the words would be empty */
    if (m_count > 0 && QFile::exists(newPath))
#else
    if (m_count > 0)
#endif
        return 1;
    memset(name, 0, sizeof(name));
    strcpy(name, QTextCodec::codecForName("gbk")->fromUnicode(path));

    FILE *fp = fopen(name, "rb");

    if (fp == NULL) {
        printf("ERROR: [%s] open error!\n", name);
        return 0;
    }
    fseek(fp, 0, SEEK_END);

    unsigned long size = ftell(fp);
    unsigned char *data = new unsigned char[size + 1];

    memset(data, 0, size + 1);
    if (createNePlay((NOAH_READ)NoahFread, size, 0, fp) != 0) {
        if (noah_decrypt(0, size, data, &done) != 0) {
            if (!WriteFile(newPath, data, size)) {
                printf("DecodeFile::WriteFile error!\n");
                delete[] data;
                fclose(fp);
                return 0;
            }
            memset(m_table, 0, sizeof(m_table));
            m_count = anasyleNoahNwe(data, m_table, NFLASH_ITEMS);
            delete[] data;
            fclose(fp);
            return 1;
        } else {
            printf("anasyleNoahNwe error!\n");
            delete[] data;
            fclose(fp);
            return 0;
        }
    } else {
        printf("createNePlay error!\n");
        delete[] data;
        fclose(fp);
        return 0;
    }
}

/* RE: vendor: goes on after both errors: fseek(NULL), and a second fclose() and the freed memory as result */
void NFlashFile::ReadFile(QString path, unsigned char **data, unsigned long *size)
{
    char name[500];

    memset(name, 0, sizeof(name));
    strcpy(name, QTextCodec::codecForName("gbk")->fromUnicode(path));

    FILE *fp = fopen(name, "rb");

    if (fp == NULL) {
        printf("ERROR: [%s] open for read error!\n", name);
        *data = 0;
        *size = 0;
#ifndef __mips__
        return;
#endif
    }
    fseek(fp, 0, SEEK_END);

    unsigned long length = ftell(fp);

    rewind(fp);

    unsigned char *buf = new unsigned char[length + 1];

    memset(buf, 0, length + 1);
    if (fread(buf, length, 1, fp) == 0) {
        printf("NFlashFile::ReadFile error\n");
        fclose(fp);
#ifdef NOAH_HOST_PORT
        delete[] buf;
        *data = 0;
        *size = 0;
        return;
#endif
        delete buf;
        *data = 0;
        *size = 0;
#ifndef __mips__
        return;
#endif
    }
    fclose(fp);
    *data = buf;
    *size = length + 1;
    printf("MSG:[%s] open for read end!\n", name);
}

int NFlashFile::WriteFile(QString path, unsigned char *data, unsigned long size)
{
    char name[500];

    system(REMOVE_DECRYPTED);
    memset(name, 0, sizeof(name));
    strcpy(name, QTextCodec::codecForName("gbk")->fromUnicode(path));

    FILE *fp = fopen(name, "wb");

    if (fp == NULL) {
        printf("ERROR: %s open for write error!\n", name);
        return 0;
    }
    if (fwrite(data, size, 1, fp) == 0) {
        printf("ERROR: %s open for write error!\n", name);
        fclose(fp);
        return 0;
    }
    fclose(fp);
    printf("[%s]open for write end!\n", name);
    return 1;
}

/* Reads a part of the decrypted file.
   RE: vendor: goes on after a failed seek; fseek(NULL) cannot happen. */
int NFlashFile::AnasyleFile(QString path, int offset, char *data, int size)
{
    char name[500];

    memset(name, 0, sizeof(name));
    strcpy(name, QTextCodec::codecForName("gbk")->fromUnicode(path));

    FILE *fp = fopen(name, "rb");

    if (fp == NULL) {
        printf("ERROR: [%s] open for read error!\n", name);
        return 0;
    }
    if (fseek(fp, offset, SEEK_SET) != 0)
        perror("NFlashFile::AnasyleFile");
    if (fread(data, size, 1, fp) != 1) {
        printf("AnasyleFile error\n");
        fclose(fp);
        return 0;
    }
    fclose(fp);
    return 1;
}

bool NFlashFile::inherits(const char *name) const
{
    return strcmp(name, "NFlashFile") == 0 || Category::inherits(name);
}

NFlashFile::NFlashFile(int index, Package *package)
{
    m_id = -1;
    m_index = index;
    m_package = package;
    m_count = 0;
    system(REMOVE_DECRYPTED);
}

NFlashFile::NFlashFile(int id, int index, Package *package)
{
    m_id = id;
    m_index = index;
    m_package = package;
    m_count = 0;
    system(REMOVE_DECRYPTED);
}

NFlashFile::~NFlashFile()
{
    system(REMOVE_DECRYPTED);
}

bool NFlashFile::FileExist(QString path)
{
    QFile file(path);

    return file.exists();
}

/* The read function for noahplay.c */
int NoahFread(DWORD pos, unsigned char *buf, DWORD len, DWORD *done, void *file)
{
    FILE *fp = (FILE *)file;

    fseek(fp, pos, SEEK_SET);
    return *done = fread(buf, 1, len, fp);
}

int NFlashFile::getIndex()
{
    return m_index;
}

Package *NFlashFile::ownerPackage()
{
    return m_package;
}

int NFlashFile::getID()
{
    return m_id;
}
