#include "NFlash.h"
#include "SqliteDAO.h"
#include "srch.h"
#include <pthread.h>
#include <qapplication.h>
#include <qobject.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define LIST_FILE "/opt/QtPalmtop/Settings/NFlashFileList.conf"

#ifdef NOAH_HOST_PORT
#include <qpe/noahrootfs.h>
#define remove(name) remove(NOAH_PATH_C(name))
void noahRemoveLessons();               /* NFlashFile.cpp */
#endif

static bool searching_flag;
static pthread_t s_searchThread;

static void *searchingThread(void *);

/* Searches the disks and compares with the last list. The version of the package in the database
   goes up by 1.0 if a file came, went or has another date, else by 0.1.
   RE: vendor: what is called md5 is the date of the file's last change. */
int NFlashFileList::update()
{
    unsigned int size;
    QString path;
    QString md5;

#ifdef NOAH_HOST_PORT
    noahRemoveLessons();
#else
    system("rm /tmp/*.twe -f");
#endif
    if (SRCH_EngineInit(LIST_FILE) != 0) {
        printf("SRCH_EngineInit error!\n");
        return 0;
    }
    if (!SRCH_CheckIniFileIsExist()) {
        searching_flag = TRUE;
        pthread_create(&s_searchThread, 0, searchingThread, 0);
        pthread_detach(s_searchThread);
        while (searching_flag) {
            qApp->processEvents();
            usleep(200000);
        }

        unsigned short count = SRCH_GetFileCount();
        SrchRecord list[(short)count];

        size = count;
        memset(list, 0, (short)count * sizeof(SrchRecord));

        unsigned short n = SRCH_GetFileList(0, count, list, &size);

        printf("PflNum2=%d\n", n);
        if (m_items)
            m_items->clear();

        for (int i = 0; i < (short)n; i++) {
            path = QTextCodec::codecForName("gbk")->toUnicode(list[i].path);
            md5 = QTextCodec::codecForName("gbk")->toUnicode(list[i].date);
            m_items->append(NFlashFileListItem(path, md5));
        }
    }

    SqliteResourceDAO *dao = new SqliteResourceDAO;
    QString version = dao->getPackageVersion(getMID());

    if (version.isEmpty()) {
        delete dao;
        SRCH_EngineUnInit();
        return 1;
    }
    m_version = version;

    QValueList<NFlashFileListItem> *old = new QValueList<NFlashFileListItem>;

    unsigned short count1 = SRCH_GetFileCount();
    SrchRecord list1[(short)count1];

    size = count1;
    memset(list1, 0, (short)count1 * sizeof(SrchRecord));

    unsigned short n1 = SRCH_GetFileList(0, count1, list1, &size);

    printf("PflNum1=%d\n", n1);
    for (int i = 0; i < (short)n1; i++) {
        path = QTextCodec::codecForName("gbk")->toUnicode(list1[i].path);
        md5 = QTextCodec::codecForName("gbk")->toUnicode(list1[i].date);
        old->append(NFlashFileListItem(path, md5));
    }
    searching_flag = TRUE;
    pthread_create(&s_searchThread, 0, searchingThread, 0);
    pthread_detach(s_searchThread);
    while (searching_flag) {
        qApp->processEvents();
        usleep(200000);
    }

    unsigned short count2 = SRCH_GetFileCount();
    SrchRecord list2[(short)count2];

    size = count2;
    memset(list2, 0, (short)count2 * sizeof(SrchRecord));

    unsigned short n2 = SRCH_GetFileList(0, count2, list2, &size);

    printf("PflNum2=%d\n", n2);
    if (m_items)
        m_items->clear();

    short num2 = n2;

    for (int i = 0; i < num2; i++) {
        path = QTextCodec::codecForName("gbk")->toUnicode(list2[i].path);
        md5 = QTextCodec::codecForName("gbk")->toUnicode(list2[i].date);
        m_items->append(NFlashFileListItem(path, md5));
    }
    SRCH_EngineUnInit();
    printf("version1=%s\n", m_version.ascii());

    bool changed = FALSE;

    if (count1 != count2) {
        changed = TRUE;
    } else if (m_items) {
        QValueList<NFlashFileListItem>::Iterator it;
        QValueList<NFlashFileListItem>::Iterator last;
        int existflag;

        printf("新列表中有新的旧文件中不存在的文件?\n");
        for (it = m_items->begin(); it != m_items->end(); ++it) {
            existflag = 0;
            for (last = old->begin(); last != old->end(); ++last) {
                if ((*last).filePath() == (*it).filePath()) {
                    existflag = 1;
                    if ((*last).md5() != (*it).md5())
                        changed = TRUE;
                    break;
                }
            }
            printf("existflag=%d\n", existflag);
            if (!existflag)
                changed = TRUE;
            if (changed)
                break;
        }
        if (!changed) {
            printf("旧文件列表中有被新文件列表删除的文件?\n");
            for (last = old->begin(); last != old->end(); ++last) {
                existflag = 0;
                for (it = m_items->begin(); it != m_items->end(); ++it) {
                    if ((*last).filePath() == (*it).filePath()) {
                        existflag = 1;
                        break;
                    }
                }
                printf("existflag=%d\n", existflag);
                if (!existflag) {
                    changed = TRUE;
                    break;
                }
            }
        }
    }
    if (changed) {
        m_version = AddVersionNo(m_version, 1, 1);
        dao->removePackage(this);
        dao->addPackage(this);
    } else {
        m_version = AddVersionNo(m_version, 0, 1);
        dao->updatePackageVersion(this);
    }
    printf("version3=%s\n", m_version.ascii());
    old->clear();
    delete old;
    delete dao;
    return 1;
}

NFlashFileList::NFlashFileList(int id) : m_id(id)
{
    unsigned int size;

    m_items = 0;
    m_version = QString("1.0.0");
    m_items = new QValueList<NFlashFileListItem>;

    QString path;
    QString md5;

    if (SRCH_EngineInit(LIST_FILE) != 0) {
        printf("SRCH_EngineInit error!\n");
        return;
    }
    if (SRCH_CheckIniFileIsExist()) {
        unsigned short count = SRCH_GetFileCount();
        SrchRecord list[(short)count];

        size = count;
        memset(list, 0, (short)count * sizeof(SrchRecord));

        unsigned short n = SRCH_GetFileList(0, count, list, &size);

        if (m_items)
            m_items->clear();
        for (int i = 0; i < (short)n; i++) {
            path = QTextCodec::codecForName("gbk")->toUnicode(list[i].path);
            md5 = QTextCodec::codecForName("gbk")->toUnicode(list[i].date);
            m_items->append(NFlashFileListItem(path, md5));
        }
    }
    SRCH_EngineUnInit();
}

NFlashFileList::NFlashFileList()
{
    unsigned int size;

    m_id = -1;
    m_version = QString("1.0.0");
    m_items = new QValueList<NFlashFileListItem>;

    QString path;
    QString md5;

    if (SRCH_EngineInit(LIST_FILE) != 0) {
        printf("SRCH_EngineInit error!\n");
        return;
    }
    if (SRCH_CheckIniFileIsExist()) {
        unsigned short count = SRCH_GetFileCount();
        SrchRecord list[(short)count];

        size = count;
        memset(list, 0, (short)count * sizeof(SrchRecord));

        unsigned short n = SRCH_GetFileList(0, count, list, &size);

        if (m_items)
            m_items->clear();
        for (int i = 0; i < (short)n; i++) {
            path = QTextCodec::codecForName("gbk")->toUnicode(list[i].path);
            md5 = QTextCodec::codecForName("gbk")->toUnicode(list[i].date);
            m_items->append(NFlashFileListItem(path, md5));
        }
    }
    SRCH_EngineUnInit();
}

NFlashFileList::~NFlashFileList()
{
    if (m_items) {
        delete m_items;
        m_items = 0;
    }
}

NFlashFileListItem *NFlashFileList::getItem(int index)
{
    if (index >= (int)m_items->count())
        return 0;
    NFlashFileListItem &item = (*m_items)[index];

    return new NFlashFileListItem(item.filePath(), item.md5());
}

/* "major.0.minor" with both numbers raised */
QString NFlashFileList::AddVersionNo(QString version, int major, int minor)
{
    QString result;
    int length = version.length();
    int pos = version.find(QRegExp("[.]"), 0);
    int first = version.mid(0, pos).toInt();

    pos = version.find(QRegExp("[.]"), pos + 1);

    int last = version.mid(pos + 1, length).toInt();

    result = QString("%1").arg(first + major) + QString(".0.") + QString("%1").arg(last + minor);
    return result;
}

bool NFlashFileList::inherits(const char *name) const
{
    return strcmp(name, "NFlashFileList") == 0 || Package::inherits(name);
}

int NFlashFileList::getItemCount()
{
    return m_items->count();
}

QString NFlashFileList::getName()
{
    return QObject::tr("同步课件");
}

static void *searchingThread(void *)
{
    printf("entering searchingThread...");
    remove(LIST_FILE);
    SRCH_SetSearchFlag();
    SRCH_DoSearchByDirName("/mnt/UsrDisk/学习/学科学习/英语/词汇同步", "nwe", 1);
    SRCH_DoSearchByDirName("/mnt/mmc/学习/学科学习/英语/词汇同步", "nwe", 1);
    searching_flag = FALSE;
    printf("searching_flag set!\n");
    printf("leaving searchingThread...");
    return 0;
}

QString NFlashFileList::getVersion()
{
    return m_version;
}

QString NFlashFileList::getPath()
{
    return LIST_FILE;
}

int NFlashFileList::getMID()
{
    return -1;
}

List<CategoryMap> *NFlashFileList::getCategoryMaps()
{
    return 0;
}

List<Category> *NFlashFileList::getCategories()
{
    ResourceDAO *dao = gDAOFactory->createProductResourceDAO();
    List<Category> *categories = dao->getCategories(this);

    delete dao;
    return categories;
}

int NFlashFileList::getID()
{
    return m_id;
}
