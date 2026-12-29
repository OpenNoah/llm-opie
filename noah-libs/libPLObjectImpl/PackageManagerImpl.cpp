#include "NFlash.h"
#include "PLEngine.h"
#include "PLObjectImpl.h"
#include "srch.h"
#include <pthread.h>
#include <qapplication.h>
#include <qfile.h>
#include <qtextcodec.h>
#include <qvaluelist.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#endif

#define PKG_LIST "/Settings/pl.pkglist.ini"
#define PKG_UDISK "/mnt/UsrDisk/"
#define PKG_MMC "/mnt/mmc/"

enum { ITEMS = 30 };            /* at most in a list of the package */

static bool searching_flag;
static pthread_t s_searchThread;
static sem_t s_sem;

static void *searchingThread(void *);

/* Looks for packages on the disks and puts them into the database. TRUE: some are there.
   RE: vendor: the size of an entry of the list is on the stack for all files found. */
bool PackageManagerImpl::renewPackages()
{
    QString builtin = QString("%1/%2").arg("/opt/QtPalmtop/data").arg("pocketlistening.plp");

    if (QFile::exists(builtin))
        newPackage(builtin);

    QStringList files;
    char cmd[255] = "";

#ifdef NOAH_HOST_PORT
    noahRemove(PKG_LIST);
#else
    sprintf(cmd, "rm %s", PKG_LIST);
    system(cmd);
#endif
    if (SRCH_EngineInit(PKG_LIST) != 0) {
        printf("SRCH_EngineInit error!\n");
        return FALSE;
    }
    searching_flag = TRUE;
    pthread_create(&s_searchThread, 0, searchingThread, 0);
    pthread_detach(s_searchThread);
    while (searching_flag) {
        qApp->processEvents();
        usleep(200000);
    }

    unsigned int count = SRCH_GetFileCount();
    SrchRecord list[count];

    memset(list, 0, count * sizeof(SrchRecord));

    unsigned int size = count;

    size = SRCH_GetFileList(0, count, list, &size);
    for (unsigned int i = 0; i < size; i++)
 {
        QString path = QTextCodec::codecForName("gbk")->toUnicode(list[i].path);

        files += path;
    }
    SRCH_EngineUnInit();

    int packages = 0;

    for (QValueList<QString>::Iterator it = files.begin(); it != files.end(); ++it) {
        QString path = *it;

        if (newPackage(path))
            packages++;
    }
    return packages > 0;
}

/* Reads the contents of a package and adds it */
bool PackageManagerImpl::newPackage(QString path)
{
    unsigned char version[3] = {0, 0, 0};
    int id;
    char name[64];
    PLItem categories[ITEMS];
    PLItem groups[ITEMS];
    PLDivision divisions[ITEMS];
    int words[ITEMS];
    unsigned int categoryCount = ITEMS;
    unsigned int groupCount = ITEMS;
    unsigned int divisionCount = ITEMS;
    unsigned int wordCount = ITEMS;

    int ret = PL_EngineInit(path.local8Bit());

    if (ret != PL_OK) {
        PL_EngineFinal();
        return FALSE;
    }
    if ( PL_GetPackageID(&id) != PL_OK ) {
        PL_EngineFinal();
        return FALSE;
    }
    if ( PL_GetPackageName(sizeof(name), name) != PL_OK ) {
        PL_EngineFinal();
        return FALSE;
    }
    if ( PL_GetPackageVersion(version) != PL_OK ) {
        PL_EngineFinal();
        return FALSE;
    }

    QString title = QTextCodec::codecForName("gbk")->toUnicode(name);
    QString text = QString("%1.%2.%3").arg(version[0]).arg(version[1]).arg(version[2]);
    Package *package = new PackageTransient(title, id, text, path);

    package->getCategories();
    if (PL_GetCategoryList(&categoryCount, categories) != PL_OK) {
        PL_EngineFinal();
        return FALSE;
    }
    for (unsigned int i = 0; i < categoryCount; i++) {
        Category *category = new CategoryTransient(QTextCodec::codecForName("gbk")->toUnicode(categories[i].name),
                                                   categories[i].index, package);

        package->getCategories()->append(category);
        groupCount = ITEMS;
        if (PL_GetGroupList(&categories[i], &groupCount, groups) != PL_OK) {
            PL_EngineFinal();
            return FALSE;
        }
        for (unsigned int j = 0; j < groupCount; j++) {
            Group *group = new GroupTransient(QTextCodec::codecForName("gbk")->toUnicode(groups[j].name), groups[j].index,
                                              category);

            category->getGroups()->append(group);
            divisionCount = ITEMS;
            if (PL_GetDivisionList(&groups[j], &divisionCount, divisions) != PL_OK) {
                PL_EngineFinal();
                return FALSE;
            }
            for (unsigned int k = 0; k < divisionCount; k++) {
                Division *division = new DivisionTransient(divisions[k].index, group);

                group->getDivisions()->append(division);
                wordCount = ITEMS;
                if (PL_GetWordIndexList(&divisions[k], &wordCount, words) != PL_OK) {
                    PL_EngineFinal();
                    return FALSE;
                }
                for (unsigned int l = 0; l < wordCount; l++) {
                    Word *word = new WordTransient(words[l], division);

                    division->getWords()->append(word);
                }
            }
        }
    }
    PL_EngineFinal();

    bool added = addPackage(package);

    delete package;
    return added;
}

/* A package with the same number is removed first if its file is gone, else the database refuses
   the new one. */
bool PackageManagerImpl::addPackage(Package *package)
{
    ResourceDAO *dao = gDAOFactory->createProductResourceDAO();
    Package *old = dao->getPackage(package->getMID());

    if (old) {
        if (!QFile::exists(old->getPath())) {
            if (!dao->removePackage(old)) {
                delete old;
                delete dao;
                return FALSE;
            }
        }
        delete old;
    }

    QString path = package->getPath();
    bool added = QFile::exists(package->getPath());

    if (added)
        added = dao->addPackage(package);
    delete dao;
    return added;
}

bool PackageManagerImpl::renewNFlashFileList()
{
    NFlashFileListTransient *list = new NFlashFileListTransient;

    if (list) {
        list->update();
        if (list->getVersion() == "1.0.0")
            addPackage(list);
        delete list;
        return TRUE;
    }
    return FALSE;
}

PackageManagerImpl::~PackageManagerImpl()
{
    sem_destroy(&s_sem);
}

PackageManagerImpl::PackageManagerImpl()
{
    sem_init(&s_sem, 0, 1);
}

static void *searchingThread(void *)
{
    printf("entering searchingThread...");
    SRCH_SetSearchFlag();
    printf("*********** PKG_UDISK = %s \n ", PKG_UDISK);
    SRCH_DoSearchByDirName(PKG_UDISK, "plp", 0);
    printf("*********** PKG_MMC = %s \n ", PKG_MMC);
    SRCH_DoSearchByDirName(PKG_MMC, "plp", 0);
    searching_flag = FALSE;
    printf("searching_flag set!\n");
    printf("leaving searchingThread... \n");
    return 0;
}

Package *PackageManagerImpl::getCurrentPackage()
{
    return 0;
}

bool PackageManagerImpl::updatePackage(Package *package)
{
    ResourceDAO *dao = gDAOFactory->createProductResourceDAO();
    bool updated = dao->updatePackage(package);

    delete dao;
    return updated;
}

bool PackageManagerImpl::removePackage(Package *package)
{
    ResourceDAO *dao = gDAOFactory->createProductResourceDAO();
    bool removed = dao->removePackage(package);

    delete dao;
    return removed;
}
