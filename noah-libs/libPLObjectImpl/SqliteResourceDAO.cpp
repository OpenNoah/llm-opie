#include "SqliteDAO.h"
#include "SqliteDBManager.h"
#include "NFlash.h"
#include "PLObjectImpl.h"
#include <pthread.h>
#include <qapplication.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/* Packages are added and removed in a thread of its own, the caller handles events meanwhile. */
static bool s_removing;
static pthread_t s_removeThread;
static bool s_adding;
static pthread_t s_addThread;

struct RemoveArg {
    SqliteResourceDAO *dao;
    Package *package;
    bool result;
};

struct AddArg {
    Package *package;
    bool result;
};

/* The lines of the vendor's file */
#define TRACE(line) printf("00000000   %s,LINE %d \n", __PRETTY_FUNCTION__, line)
#define TRACE_SQL(line, sql) printf("00000000   %s,LINE %d ::strmstr=%s\n", __PRETTY_FUNCTION__, line, sql)

List<Package> *SqliteResourceDAO::getPackages()
{
    QString name;
    QString version;
    QString path;
    int rows = 0;
    int cols = 0;
    char **result;
    char *sql = sqlite3_mprintf("SELECT %q,%q,%q,%q,%q FROM %q", C_SOURCEBAGNO, C_BAGMID, C_BAGNAME, C_BAGVERSION, C_BAGPATH,
                                T_PACKAGES);

    SqliteDBManager::createInstance()->open();

    int rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);

    sqlite3_free(sql);
    if (rc != SQLITE_OK || rows <= 0) {
        printf("getPackages error\n");
        sqlite3_free_table(result);
        SqliteDBManager::createInstance()->close();
        return 0;
    }

    List<Package> *packages = new List<Package>;

    for (int i = 0; i < rows; i++) {
        int id = atoi(result[(i + 1) * cols]);
        int mid = atoi(result[(i + 1) * cols + 1]);

        name = QString::fromUtf8(result[(i + 1) * cols + 2]);
        version = QString::fromUtf8(result[(i + 1) * cols + 3]);
        path = QString::fromUtf8(result[(i + 1) * cols + 4]);
        if (mid == -1)
            packages->append(new NFlashFileList(id));
        else
            packages->append(new PackageImpl(id, name, mid, version, path));
    }
    sqlite3_free_table(result);
    SqliteDBManager::createInstance()->close();
    return packages;
}

/* The package with the number `mid` */
Package *SqliteResourceDAO::getPackage(int bagMID)
{
    QString name;
    QString version;
    QString path;
    int rows = 0;
    int cols = 0;
    char **result;
    char *sql = sqlite3_mprintf("SELECT %q,%q,%q,%q,%q FROM %q WHERE %q=%d", C_SOURCEBAGNO, C_BAGMID, C_BAGNAME, C_BAGVERSION,
                                C_BAGPATH, T_PACKAGES, C_BAGMID, bagMID);

    SqliteDBManager::createInstance()->open();

    int rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);

    sqlite3_free(sql);
    if (rc != SQLITE_OK || rows <= 0) {
        printf("getPackage error\n");
        sqlite3_free_table(result);
        SqliteDBManager::createInstance()->close();
        return 0;
    }

    Package *package = 0;
    int id = atoi(result[cols]);
    int mid = atoi(result[cols + 1]);

    name = QString::fromUtf8(result[cols + 2]);
    version = QString::fromUtf8(result[cols + 3]);
    path = QString::fromUtf8(result[cols + 4]);
    if (mid == -1)
        package = new NFlashFileList(id);
    else
        package = new PackageImpl(id, name, mid, version, path);
    sqlite3_free_table(result);
    SqliteDBManager::createInstance()->close();
    return package;
}

List<Category> *SqliteResourceDAO::getCategories(Package *package)
{
    printf("in SqliteResourceDAO::getCategories\n");

    QString name;
    int rows = 0;
    int cols = 0;
    char **result;

    if (package->inherits("PackageImpl")) {
        printf("PackageImpl operation...\n");

        char *sql = sqlite3_mprintf("SELECT %q,%q,%q FROM %q WHERE %q=%d", C_WORDTYPENO, C_TYPEINDEX, C_TYPENAME, T_CATEGORIES,
                                    C_SOURCEBAGNO, package->getID());

        SqliteDBManager::createInstance()->open();

        int rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);

        sqlite3_free(sql);
        if (rc != SQLITE_OK || rows <= 0) {
            printf("rc=%d,nrow=%d\n", rc, rows);
            printf("getCategories error0\n");
            sqlite3_free_table(result);
            SqliteDBManager::createInstance()->close();
            return 0;
        }

        List<Category> *list = new List<Category>;

        for (int i = 0; i < rows; i++) {
            int id = atoi(result[(i + 1) * cols]);
            int index = atoi(result[(i + 1) * cols + 1]);

            name = QString::fromUtf8(result[(i + 1) * cols + 2]);
            list->append(new CategoryImpl(id, name, index, package));
        }
        sqlite3_free_table(result);
        SqliteDBManager::createInstance()->close();
        return list;
    } else if (package->inherits("NFlashFileList")) {
        printf("NFlashFileList operation...\n");

        char *sql = sqlite3_mprintf("SELECT %q,%q,%q FROM %q WHERE %q=%d", C_WORDTYPENO, C_TYPEINDEX, C_TYPENAME, T_CATEGORIES,
                                    C_SOURCEBAGNO, package->getID());

        SqliteDBManager::createInstance()->open();

        int rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);

        sqlite3_free(sql);
        if (rc != SQLITE_OK || rows <= 0) {
            printf("getCategories error1\n");
            sqlite3_free_table(result);
            SqliteDBManager::createInstance()->close();
            return 0;
        }

        List<Category> *list = new List<Category>;

        for (int i = 0; i < rows; i++) {
            int id = atoi(result[(i + 1) * cols]);
            int index = atoi(result[(i + 1) * cols + 1]);

            name = QString::fromUtf8(result[(i + 1) * cols + 2]);
            list->append(new NFlashFile(id, index, package));
        }
        sqlite3_free_table(result);
        SqliteDBManager::createInstance()->close();
        return list;
    }
    return 0;
}

List<Group> *SqliteResourceDAO::getGroups(Category *category)
{
    printf("in SqliteResourceDAO::getGroups\n");

    QString name;
    int rows = 0;
    int cols = 0;
    char **result;

    if (category->inherits("CategoryImpl")) {
        char *sql = sqlite3_mprintf("SELECT %q,%q,%q FROM %q WHERE %q=%d", C_WORDGROUPNO, C_GROUPINDEX, C_GROUPNAME, T_GROUPS,
                                    C_WORDTYPENO, category->getID());

        SqliteDBManager::createInstance()->open();

        int rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);

        sqlite3_free(sql);
        if (rc != SQLITE_OK || rows <= 0) {
            printf("getGroups error0\n");
            sqlite3_free_table(result);
            SqliteDBManager::createInstance()->close();
            return 0;
        }

        List<Group> *list = new List<Group>;

        for (int i = 0; i < rows; i++) {
            int id = atoi(result[(i + 1) * cols]);
            int index = atoi(result[(i + 1) * cols + 1]);

            name = QString::fromUtf8(result[(i + 1) * cols + 2]);
            list->append(new GroupImpl(id, name, index, category));
        }
        sqlite3_free_table(result);
        SqliteDBManager::createInstance()->close();
        return list;
    } else if (category->inherits("NFlashFile")) {
        char *sql = sqlite3_mprintf("SELECT %q,%q,%q FROM %q WHERE %q=%d", C_WORDGROUPNO, C_GROUPINDEX, C_GROUPNAME, T_GROUPS,
                                    C_WORDTYPENO, category->getID());

        SqliteDBManager::createInstance()->open();

        int rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);

        sqlite3_free(sql);
        if (rc != SQLITE_OK || rows <= 0) {
            printf("rc=%d,nrow=%d\n", rc, rows);
            printf("getGroups error1\n");
            sqlite3_free_table(result);
            SqliteDBManager::createInstance()->close();
            return 0;
        }

        List<Group> *list = new List<Group>;

        for (int i = 0; i < rows; i++) {
            int id = atoi(result[(i + 1) * cols]);
            int index = atoi(result[(i + 1) * cols + 1]);

            name = QString::fromUtf8(result[(i + 1) * cols + 2]);
            list->append(new NFlashWordGroup(id, index, category));
        }
        sqlite3_free_table(result);
        SqliteDBManager::createInstance()->close();
        return list;
    }
    return 0;
}

bool addPackageThreadWorker(Package *package);
bool removePackageThreadWorker(SqliteResourceDAO *dao, Package *package);

void *addPackageThread(void *data)
{
    TRACE(489);

    AddArg *arg = (AddArg *)data;
    Package *package = arg->package;

    TRACE(492);
    arg->result = addPackageThreadWorker(package);
    TRACE(494);
    s_adding = FALSE;
    return 0;
}

void rollback_trans(const char *name);

bool addPackageThreadWorker(Package *package)
{
    int rows = 0;
    int cols = 0;
    char **result;

    TRACE(227);

    char *sql = sqlite3_mprintf("BEGIN IMMEDIATE TRANSACTION Trans_addPackage");

    TRACE_SQL(230, sql);
    SqliteDBManager::createInstance()->open();

    int rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);

    sqlite3_free(sql);
    if (rc != SQLITE_OK) {
        printf(" sqlite3_errmsg:%s\n", sqlite3_errmsg(SqliteDBManager::createInstance()->Handle()));
        printf("add package error! error code = %d\n", rc);
        SqliteDBManager::createInstance()->close();
        return FALSE;
    }
    TRACE(249);
    sql = sqlite3_mprintf("INSERT INTO %q(%q,%q,%q,%q) VALUES(%d,'%q','%q','%q')", T_PACKAGES, C_BAGMID, C_BAGVERSION, C_BAGNAME,
                          C_BAGPATH, package->getMID(), (const char *)package->getVersion().utf8(),
                          (const char *)package->getName().utf8(), (const char *)package->getPath().utf8());
    printf("%s\n", sql);
    rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
    sqlite3_free(sql);
    if (rc != SQLITE_OK) {
        printf(" sqlite3_errmsg:%s\n", sqlite3_errmsg(SqliteDBManager::createInstance()->Handle()));
        printf("add package error! error code = %d\n", rc);
        rollback_trans("Trans_addPackage");
        SqliteDBManager::createInstance()->close();
        return FALSE;
    }
    sql = sqlite3_mprintf("SELECT %q FROM %q WHERE %q=%d", C_SOURCEBAGNO, T_PACKAGES, C_BAGMID, package->getMID());
    TRACE_SQL(282, sql);
    rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);
    sqlite3_free(sql);
    if (rc != SQLITE_OK || rows == 0) {
        printf("get newpackageNo error!\n");
        sqlite3_free_table(result);
        rollback_trans("Trans_addPackage");
        SqliteDBManager::createInstance()->close();
        return FALSE;
    }

    int packageNo = atoi(result[cols]);

    sqlite3_free_table(result);
    TRACE(300);

    List<Category> *categories = package->getCategories();

    for (Category *category = categories->list->first(); category; category = categories->list->next()) {
        sql = sqlite3_mprintf("INSERT INTO %q(%q,%q,%q) VALUES(%d,%d,'%q')", T_CATEGORIES, C_TYPEINDEX, C_SOURCEBAGNO, C_TYPENAME,
                              category->getIndex(), packageNo, (const char *)category->getName().utf8());
        printf("%s\n", sql);
        rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
        sqlite3_free(sql);
        if (rc != SQLITE_OK) {
            printf("add Category error!\n");
            rollback_trans("Trans_addPackage");
            SqliteDBManager::createInstance()->close();
            return FALSE;
        }
        sql = sqlite3_mprintf("SELECT %q FROM %q WHERE %q=%d and %q=%d", C_WORDTYPENO, T_CATEGORIES, C_SOURCEBAGNO, packageNo,
                              C_TYPEINDEX, category->getIndex());
        printf("%s\n", sql);
        rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);
        sqlite3_free(sql);
        if (rc != SQLITE_OK || rows == 0) {
            printf("get newcategoryNo error!\n");
            sqlite3_free_table(result);
            rollback_trans("Trans_addPackage");
            SqliteDBManager::createInstance()->close();
            return FALSE;
        }

        int categoryNo = atoi(result[cols]);

        sqlite3_free_table(result);
        TRACE(346);

        List<Group> *groups = category->getGroups();

        for (Group *group = groups->list->first(); group; group = groups->list->next()) {
            sql = sqlite3_mprintf("INSERT INTO %q(%q,%q,%q) VALUES(%d,%d,'%q')", T_GROUPS, C_GROUPINDEX, C_WORDTYPENO, C_GROUPNAME,
                                  group->getIndex(), categoryNo, (const char *)group->getName().utf8());
            printf("%s\n", sql);
            rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
            sqlite3_free(sql);
            if (rc != SQLITE_OK) {
                printf("add Group error!\n");
                rollback_trans("Trans_addPackage");
                SqliteDBManager::createInstance()->close();
                return FALSE;
            }
            sql = sqlite3_mprintf("SELECT %q FROM %q WHERE %q=%d and %q=%d", C_WORDGROUPNO, T_GROUPS, C_WORDTYPENO, categoryNo,
                                  C_GROUPINDEX, group->getIndex());
            printf("%s\n", sql);
            rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);
            sqlite3_free(sql);
            if (rc != SQLITE_OK || rows == 0) {
                printf("get newgroupNo error!\n");
                sqlite3_free_table(result);
                rollback_trans("Trans_addPackage");
                SqliteDBManager::createInstance()->close();
                return FALSE;
            }

            int groupNo = atoi(result[cols]);

            sqlite3_free_table(result);

            List<Division> *divisions = group->getDivisions();

            for (Division *division = divisions->list->first(); division; division = divisions->list->next()) {
                sql = sqlite3_mprintf("INSERT INTO %q(%q,%q) VALUES(%d,%d)", T_DIVISIONS, C_DIVISIONINDEX, C_WORDGROUPNO,
                                      division->getIndex(), groupNo);
                rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
                sqlite3_free(sql);
                if (rc != SQLITE_OK) {
                    printf("add Division error!\n");
                    rollback_trans("Trans_addPackage");
                    SqliteDBManager::createInstance()->close();
                    return FALSE;
                }
                sql = sqlite3_mprintf("SELECT %q FROM %q WHERE %q=%d and %q=%d", C_WORDDIVISIONNO, T_DIVISIONS,
                                      C_WORDGROUPNO, groupNo, C_DIVISIONINDEX, division->getIndex());
                rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);
                sqlite3_free(sql);
                if (rc != SQLITE_OK || rows == 0) {
                    printf("get newdivisionNo error!\n");
                    sqlite3_free_table(result);
                    rollback_trans("Trans_addPackage");
                    SqliteDBManager::createInstance()->close();
                    return FALSE;
                }

                int divisionNo = atoi(result[cols]);

                sqlite3_free_table(result);

                List<Word> *words = division->getWords();

                for (Word *word = words->list->first(); word; word = words->list->next()) {
                    sql = sqlite3_mprintf("INSERT INTO %q(%q,%q) VALUES(%d,%d)", T_WORDS, C_WORDINDEX, C_WORDDIVISIONNO,
                                          word->getIndex(), divisionNo);
                    rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
                    sqlite3_free(sql);
                    if (rc != SQLITE_OK) {
                        printf("add Word error!\n");
                        rollback_trans("Trans_addPackage");
                        SqliteDBManager::createInstance()->close();
                        return FALSE;
                    }
                }
            }
        }
    }
    TRACE(461);
    sql = sqlite3_mprintf("COMMIT TRANSACTION Trans_addPackage");
    rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
    sqlite3_free(sql);
    if (rc != SQLITE_OK) {
        printf(" sqlite3_errmsg:%s\n", sqlite3_errmsg(SqliteDBManager::createInstance()->Handle()));
        printf("add package error! error code = %d\n", rc);
        SqliteDBManager::createInstance()->close();
        return FALSE;
    }
    SqliteDBManager::createInstance()->close();
    return TRUE;
}

bool SqliteResourceDAO::updatePackage(Package *package)
{
    char *sql = sqlite3_mprintf("UPDATE %q SET %q=%d,%q='%q',%q='%q' WHERE %q=%d", T_PACKAGES, C_BAGMID, package->getMID(),
                                C_BAGVERSION, (const char *)package->getVersion().utf8(),
                                C_BAGNAME, (const char *)package->getName().utf8(), C_SOURCEBAGNO, package->getID());

    SqliteDBManager::createInstance()->open();

    int rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);

    sqlite3_free(sql);
    if (rc != SQLITE_OK) {
        printf("update account error!\n");
        SqliteDBManager::createInstance()->close();
        return FALSE;
    }

    List<Category> *categories = package->getCategories();

    for (Category *category = categories->list->first(); category; category = categories->list->next()) {
        sql = sqlite3_mprintf("UPDATE %q SET %q=%d,%q=%d,%q='%q' WHERE %q=%d", T_CATEGORIES, C_TYPEINDEX, category->getIndex(),
                              C_SOURCEBAGNO, package->getID(), C_TYPENAME, (const char *)category->getName().utf8(),
                              C_WORDTYPENO, category->getID());
        rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
        sqlite3_free(sql);
        if (rc != SQLITE_OK) {
            printf("update Category error!\n");
            SqliteDBManager::createInstance()->close();
            return FALSE;
        }

        List<Group> *groups = category->getGroups();

        for (Group *group = groups->list->first(); group; group = groups->list->next()) {
            sql = sqlite3_mprintf("UPDATE %q SET %q=%d,%q=%d,%q='%q' WHERE %q=%d", T_GROUPS, C_GROUPINDEX, group->getIndex(),
                                  C_WORDTYPENO, category->getID(), C_GROUPNAME, (const char *)group->getName().utf8(),
                                  C_WORDGROUPNO, group->getID());
            rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
            sqlite3_free(sql);
            if (rc != SQLITE_OK) {
                printf("update Group error!\n");
                SqliteDBManager::createInstance()->close();
                return FALSE;
            }

            List<Division> *divisions = group->getDivisions();

            for (Division *division = divisions->list->first(); division; division = divisions->list->next()) {
                sql = sqlite3_mprintf("UPDATE %q SET %q=%d,%q=%d WHERE %q=%d", T_DIVISIONS, C_DIVISIONINDEX, division->getIndex(),
                                      C_WORDGROUPNO, group->getID(), C_WORDDIVISIONNO, division->getID());
                rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
                sqlite3_free(sql);
                if (rc != SQLITE_OK) {
                    printf("update Division error!\n");
                    SqliteDBManager::createInstance()->close();
                    return FALSE;
                }

                List<Word> *words = division->getWords();

                for (Word *word = words->list->first(); word; word = words->list->next()) {
                    sql = sqlite3_mprintf("UPDATE %q SET %q=%d,%q=%d WHERE %q=%d", T_WORDS, C_WORDINDEX, word->getIndex(),
                                          C_WORDDIVISIONNO, division->getID(), C_WORDNO, word->getID());
                    rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
                    sqlite3_free(sql);
                    if (rc != SQLITE_OK) {
                        printf("update Word error!\n");
                        SqliteDBManager::createInstance()->close();
                        return FALSE;
                    }
                }
            }
        }
    }
    SqliteDBManager::createInstance()->close();
    return TRUE;
}

QString SqliteResourceDAO::getPackageVersion(int id)
{
    QString version;
    int rows = 0;
    int cols = 0;
    char **result;
    char *sql = sqlite3_mprintf("SELECT %q FROM %q WHERE %q=%d", C_BAGVERSION, T_PACKAGES, C_BAGMID, id);

    SqliteDBManager::createInstance()->open();

    int rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);

    sqlite3_free(sql);
    if (rc == SQLITE_OK && rows > 0)
        version = QString::fromUtf8(result[cols]);
    else
        printf("getPackageVersion error or full\n");
    sqlite3_free_table(result);
    SqliteDBManager::createInstance()->close();
    return version;
}

bool SqliteResourceDAO::updatePackageVersion(Package *package)
{
    char *sql = sqlite3_mprintf("UPDATE %q SET %q='%q' WHERE %q=%d", T_PACKAGES, C_BAGVERSION,
                                (const char *)package->getVersion().utf8(), C_BAGMID, package->getMID());

    SqliteDBManager::createInstance()->open();

    int rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);

    sqlite3_free(sql);
    if (rc != SQLITE_OK) {
        printf("update account error!\n");
        SqliteDBManager::createInstance()->close();
        return FALSE;
    }
    return TRUE;
}

List<Division> *SqliteResourceDAO::getDivisions(Group *group)
{
    int rows = 0;
    int cols = 0;
    char **result;

    if (group->inherits("GroupImpl")) {
        char *sql = sqlite3_mprintf("SELECT %q,%q FROM %q WHERE %q=%d", C_WORDDIVISIONNO, C_DIVISIONINDEX, T_DIVISIONS,
                                    C_WORDGROUPNO, group->getID());

        SqliteDBManager::createInstance()->open();

        int rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);

        sqlite3_free(sql);
        if (rc != SQLITE_OK || rows <= 0) {
            printf("getDivisions error0\n");
            sqlite3_free_table(result);
            SqliteDBManager::createInstance()->close();
            return 0;
        }

        List<Division> *list = new List<Division>;

        for (int i = 0; i < rows; i++) {
            int id = atoi(result[(i + 1) * cols]);
            int index = atoi(result[(i + 1) * cols + 1]);

            list->append(new DivisionImpl(id, index, group));
        }
        sqlite3_free_table(result);
        SqliteDBManager::createInstance()->close();
        return list;
    } else if (group->inherits("NFlashWordGroup")) {
        char *sql = sqlite3_mprintf("SELECT %q,%q FROM %q WHERE %q=%d", C_WORDDIVISIONNO, C_DIVISIONINDEX, T_DIVISIONS,
                                    C_WORDGROUPNO, group->getID());

        SqliteDBManager::createInstance()->open();

        int rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);

        sqlite3_free(sql);
        if (rc != SQLITE_OK || rows <= 0) {
            printf("getDivisions error1\n");
            sqlite3_free_table(result);
            SqliteDBManager::createInstance()->close();
            return 0;
        }

        List<Division> *list = new List<Division>;

        for (int i = 0; i < rows; i++) {
            int id = atoi(result[(i + 1) * cols]);
            int index = atoi(result[(i + 1) * cols + 1]);

            list->append(new NFlashWordDivision(id, index, group));
        }
        sqlite3_free_table(result);
        SqliteDBManager::createInstance()->close();
        return list;
    }
    return 0;
}

List<Word> *SqliteResourceDAO::getWords(Division *division)
{
    int rows = 0;
    int cols = 0;
    char **result;

    if (division->inherits("DivisionImpl")) {
        char *sql = sqlite3_mprintf("SELECT %q,%q FROM %q WHERE %q=%d", C_WORDNO, C_WORDINDEX, T_WORDS, C_WORDDIVISIONNO,
                                    division->getID());

        SqliteDBManager::createInstance()->open();

        int rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);

        sqlite3_free(sql);
        if (rc != SQLITE_OK || rows <= 0) {
            printf("getWords error\n");
            sqlite3_free_table(result);
            SqliteDBManager::createInstance()->close();
            return 0;
        }

        List<Word> *list = new List<Word>;

        for (int i = 0; i < rows; i++) {
            int id = atoi(result[(i + 1) * cols]);
            int index = atoi(result[(i + 1) * cols + 1]);

            list->append(new WordImpl(id, index, division));
        }
        sqlite3_free_table(result);
        SqliteDBManager::createInstance()->close();
        return list;
    } else if (division->inherits("NFlashWordDivision")) {
        char *sql = sqlite3_mprintf("SELECT %q,%q FROM %q WHERE %q=%d", C_WORDNO, C_WORDINDEX, T_WORDS, C_WORDDIVISIONNO,
                                    division->getID());

        SqliteDBManager::createInstance()->open();

        int rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);

        sqlite3_free(sql);
        if (rc != SQLITE_OK || rows <= 0) {
            printf("getWords error\n");
            sqlite3_free_table(result);
            SqliteDBManager::createInstance()->close();
            return 0;
        }

        List<Word> *list = new List<Word>;

        for (int i = 0; i < rows; i++) {
            int id = atoi(result[(i + 1) * cols]);
            int index = atoi(result[(i + 1) * cols + 1]);

            list->append(new NFlashWord(id, index, division));
        }
        sqlite3_free_table(result);
        SqliteDBManager::createInstance()->close();
        return list;
    }
    return 0;
}

void *removePackageThread(void *data)
{
    RemoveArg *arg = (RemoveArg *)data;

    arg->result = removePackageThreadWorker(arg->dao, arg->package);
    s_removing = FALSE;
    return 0;
}

/* RE: vendor: the lists and the package are deleted only after errors; without categories there is
   no BEGIN and the COMMIT fails. */
bool removePackageThreadWorker(SqliteResourceDAO *dao, Package *package)
{
    if (package->inherits("PackageImpl")) {
        Package *old = dao->getPackage(package->getMID());

        if (old == 0) {
            printf("package do not exist in database\n");
            return FALSE;
        }

        char *sql;
        int rc;
        List<Category> *categories = dao->getCategories(old);

        if (categories == 0) {
            printf("null list of Category error!\n");
        } else {
            sql = sqlite3_mprintf("BEGIN IMMEDIATE TRANSACTION Trans_removePackage");
            SqliteDBManager::createInstance()->open();
            rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
            sqlite3_free(sql);
            if (rc != SQLITE_OK) {
                printf(" sqlite3_errmsg:%s\n", sqlite3_errmsg(SqliteDBManager::createInstance()->Handle()));
                printf("remove package error! error code = %d\n", rc);
                SqliteDBManager::createInstance()->close();
                return FALSE;
            }
            for (Category *category = categories->list->first(); category; category = categories->list->next()) {
                List<Group> *groups = dao->getGroups(category);

                if (groups == 0) {
                    printf("null list of Group!\n");
                } else {
                    for (Group *group = groups->list->first(); group; group = groups->list->next()) {
                        List<Division> *divisions = dao->getDivisions(group);

                        if (divisions == 0) {
                            printf("null list of Division!\n");
                        } else {
                            for (Division *division = divisions->list->first(); division; division = divisions->list->next()) {
                                List<Word> *words = dao->getWords(division);

                                if (words == 0) {
                                    printf("null list of Word!\n");
                                } else {
                                    for (Word *word = words->list->first(); word; word = words->list->next()) {
                                        sql = sqlite3_mprintf("DELETE FROM %q WHERE %q=%d", T_EXERCISES, C_WORDNO, word->getID());
                                        rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
                                        sqlite3_free(sql);
                                        if (rc != SQLITE_OK) {
                                            printf("del Word error!\n");
                                            categories->list->clear();
                                            delete categories;
                                            groups->list->clear();
                                            delete groups;
                                            divisions->list->clear();
                                            delete divisions;
                                            words->list->clear();
                                            delete words;
                                            rollback_trans("Trans_removePackage");
                                            SqliteDBManager::createInstance()->close();
                                            return FALSE;
                                        }
                                        sql = sqlite3_mprintf("DELETE FROM %q WHERE %q=%d", T_WORDS, C_WORDNO, word->getID());
                                        rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
                                        sqlite3_free(sql);
                                        if (rc != SQLITE_OK) {
                                            printf("del Word error!\n");
                                            categories->list->clear();
                                            delete categories;
                                            groups->list->clear();
                                            delete groups;
                                            divisions->list->clear();
                                            delete divisions;
                                            words->list->clear();
                                            delete words;
                                            rollback_trans("Trans_removePackage");
                                            SqliteDBManager::createInstance()->close();
                                            return FALSE;
                                        }
                                    }
                                }
                                sql = sqlite3_mprintf("DELETE FROM %q WHERE %q=%d", T_DIVISIONS, C_WORDDIVISIONNO, division->getID());
                                rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
                                sqlite3_free(sql);
                                if (rc != SQLITE_OK) {
                                    printf("del Division error!\n");
                                    categories->list->clear();
                                    delete categories;
                                    groups->list->clear();
                                    delete groups;
                                    divisions->list->clear();
                                    delete divisions;
                                    rollback_trans("Trans_removePackage");
                                    SqliteDBManager::createInstance()->close();
                                    return FALSE;
                                }
                            }
                        }
                        sql = sqlite3_mprintf("DELETE FROM %q WHERE %q=%d", T_LEVELS, C_WORDGROUPNO, group->getID());
                        rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
                        sqlite3_free(sql);
                        if (rc != SQLITE_OK) {
                            printf("del Group error!\n");
                            categories->list->clear();
                            delete categories;
                            groups->list->clear();
                            delete groups;
                            rollback_trans("Trans_removePackage");
                            SqliteDBManager::createInstance()->close();
                            return FALSE;
                        }
                        sql = sqlite3_mprintf("DELETE FROM %q WHERE %q=%d", T_GROUPS, C_WORDGROUPNO, group->getID());
                        rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
                        sqlite3_free(sql);
                        if (rc != SQLITE_OK) {
                            printf("del Group error!\n");
                            categories->list->clear();
                            delete categories;
                            groups->list->clear();
                            delete groups;
                            rollback_trans("Trans_removePackage");
                            SqliteDBManager::createInstance()->close();
                            return FALSE;
                        }
                    }
                }
                sql = sqlite3_mprintf("DELETE FROM %q WHERE %q=%d", T_CATEGORIES, C_WORDTYPENO, category->getID());
                rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
                sqlite3_free(sql);
                if (rc != SQLITE_OK) {
                    printf("del Category error!\n");
                    categories->list->clear();
                    delete categories;
                    rollback_trans("Trans_removePackage");
                    SqliteDBManager::createInstance()->close();
                    return FALSE;
                }
            }
        }
        sql = sqlite3_mprintf("DELETE FROM %q WHERE %q=%d", T_PACKAGES, C_SOURCEBAGNO, old->getID());
        rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
        sqlite3_free(sql);
        if (rc != SQLITE_OK) {
            printf("del package error!\n");
            delete old;
            rollback_trans("Trans_removePackage");
            SqliteDBManager::createInstance()->close();
            return FALSE;
        }
        sql = sqlite3_mprintf("COMMIT TRANSACTION Trans_removePackage");
        rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
        sqlite3_free(sql);
        if (rc != SQLITE_OK) {
            printf(" sqlite3_errmsg:%s\n", sqlite3_errmsg(SqliteDBManager::createInstance()->Handle()));
            printf("remove package error! error code = %d\n", rc);
            SqliteDBManager::createInstance()->close();
            return FALSE;
        }
        SqliteDBManager::createInstance()->close();
        return TRUE;
    } else if (package->inherits("NFlashFileList")) {
        Package *old = dao->getPackage(package->getMID());

        if (old == 0) {
            printf("package do not exist in database\n");
            return FALSE;
        }

        char *sql;
        int rc;
        List<Category> *categories = dao->getCategories(old);

        if (categories == 0) {
            printf("null list of Category!\n");
        } else {
            sql = sqlite3_mprintf("BEGIN IMMEDIATE TRANSACTION Trans_removePackage");
            SqliteDBManager::createInstance()->open();
            rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
            sqlite3_free(sql);
            if (rc != SQLITE_OK) {
                printf(" sqlite3_errmsg:%s\n", sqlite3_errmsg(SqliteDBManager::createInstance()->Handle()));
                printf("remove package error! error code = %d\n", rc);
                SqliteDBManager::createInstance()->close();
                return FALSE;
            }
            for (Category *category = categories->list->first(); category; category = categories->list->next()) {
                List<Group> *groups = dao->getGroups(category);

                if (groups == 0) {
                    printf("null list of Group!\n");
                } else {
                    for (Group *group = groups->list->first(); group; group = groups->list->next()) {
                        List<Division> *divisions = dao->getDivisions(group);

                        if (divisions == 0) {
                            printf("null list of Division!\n");
                        } else {
                            for (Division *division = divisions->list->first(); division; division = divisions->list->next()) {
                                List<Word> *words = dao->getWords(division);

                                if (words == 0) {
                                    printf("null list of Word!\n");
                                } else {
                                    for (Word *word = words->list->first(); word; word = words->list->next()) {
                                        sql = sqlite3_mprintf("DELETE FROM %q WHERE %q=%d", T_EXERCISES, C_WORDNO, word->getID());
                                        rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
                                        sqlite3_free(sql);
                                        if (rc != SQLITE_OK) {
                                            /* RE: vendor: no rollback here */
                                            printf("del Word error!\n");
                                            categories->list->clear();
                                            delete categories;
                                            groups->list->clear();
                                            delete groups;
                                            divisions->list->clear();
                                            delete divisions;
                                            words->list->clear();
                                            delete words;
                                            SqliteDBManager::createInstance()->close();
                                            return FALSE;
                                        }
                                        SqliteDBManager::createInstance()->close();
                                        sql = sqlite3_mprintf("DELETE FROM %q WHERE %q=%d", T_WORDS, C_WORDNO, word->getID());
                                        rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
                                        sqlite3_free(sql);
                                        if (rc != SQLITE_OK) {
                                            printf("del Word error!\n");
                                            categories->list->clear();
                                            delete categories;
                                            groups->list->clear();
                                            delete groups;
                                            divisions->list->clear();
                                            delete divisions;
                                            words->list->clear();
                                            delete words;
                                            rollback_trans("Trans_removePackage");
                                            SqliteDBManager::createInstance()->close();
                                            return FALSE;
                                        }
                                    }
                                }
                                sql = sqlite3_mprintf("DELETE FROM %q WHERE %q=%d", T_DIVISIONS, C_WORDDIVISIONNO, division->getID());
                                rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
                                sqlite3_free(sql);
                                if (rc != SQLITE_OK) {
                                    printf("del Division error!\n");
                                    categories->list->clear();
                                    delete categories;
                                    groups->list->clear();
                                    delete groups;
                                    divisions->list->clear();
                                    delete divisions;
                                    rollback_trans("Trans_removePackage");
                                    SqliteDBManager::createInstance()->close();
                                    return FALSE;
                                }
                            }
                        }
                        sql = sqlite3_mprintf("DELETE FROM %q WHERE %q=%d", T_LEVELS, C_WORDGROUPNO, group->getID());
                        rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
                        sqlite3_free(sql);
                        if (rc != SQLITE_OK) {
                            printf("del Group error!\n");
                            categories->list->clear();
                            delete categories;
                            groups->list->clear();
                            delete groups;
                            rollback_trans("Trans_removePackage");
                            SqliteDBManager::createInstance()->close();
                            return FALSE;
                        }
                        sql = sqlite3_mprintf("DELETE FROM %q WHERE %q=%d", T_GROUPS, C_WORDGROUPNO, group->getID());
                        rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
                        sqlite3_free(sql);
                        if (rc != SQLITE_OK) {
                            printf("del Group error!\n");
                            categories->list->clear();
                            delete categories;
                            groups->list->clear();
                            delete groups;
                            rollback_trans("Trans_removePackage");
                            SqliteDBManager::createInstance()->close();
                            return FALSE;
                        }
                    }
                }
                sql = sqlite3_mprintf("DELETE FROM %q WHERE %q=%d", T_CATEGORIES, C_WORDTYPENO, category->getID());
                rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
                sqlite3_free(sql);
                if (rc != SQLITE_OK) {
                    printf("del Category error!\n");
                    categories->list->clear();
                    delete categories;
                    rollback_trans("Trans_removePackage");
                    SqliteDBManager::createInstance()->close();
                    return FALSE;
                }
            }
        }
        sql = sqlite3_mprintf("DELETE FROM %q WHERE %q=%d", T_PACKAGES, C_SOURCEBAGNO, old->getID());
        rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
        sqlite3_free(sql);
        if (rc != SQLITE_OK) {
            printf("del package error!\n");
            delete old;
            rollback_trans("Trans_removePackage");
            SqliteDBManager::createInstance()->close();
            return FALSE;
        }
        sql = sqlite3_mprintf("COMMIT TRANSACTION Trans_removePackage");
        rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
        sqlite3_free(sql);
        if (rc != SQLITE_OK) {
            printf(" sqlite3_errmsg:%s\n", sqlite3_errmsg(SqliteDBManager::createInstance()->Handle()));
            printf("remove package error! error code = %d\n", rc);
            SqliteDBManager::createInstance()->close();
            return FALSE;
        }
        SqliteDBManager::createInstance()->close();
        return TRUE;
    }
    return FALSE;
}

SqliteResourceDAO::SqliteResourceDAO()
{
}

SqliteResourceDAO::~SqliteResourceDAO()
{
}

void rollback_trans(const char *name)
{
    char *sql = sqlite3_mprintf("ROLLBACK TRANSACTION %q", name);
    int rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);

    sqlite3_free(sql);
    if (rc != SQLITE_OK) {
        printf(" sqlite3_errmsg:%s\n", sqlite3_errmsg(SqliteDBManager::createInstance()->Handle()));
        printf("rollback_trans error! error code = %d\n", rc);
    }
}

bool SqliteResourceDAO::addPackage(Package *package)
{
    AddArg arg;

    TRACE(1576);
    s_adding = TRUE;
    arg.package = package;
    TRACE(1582);
    pthread_create(&s_addThread, 0, addPackageThread, &arg);
    pthread_detach(s_addThread);
    TRACE(1585);
    while (s_adding) {
        qApp->processEvents();
        usleep(200000);
    }
    return arg.result;
}

bool SqliteResourceDAO::removePackage(Package *package)
{
    RemoveArg arg;

    s_removing = TRUE;
    arg.package = package;
    arg.dao = this;
    pthread_create(&s_removeThread, 0, removePackageThread, &arg);
    pthread_detach(s_removeThread);
    while (s_removing) {
        qApp->processEvents();
        usleep(200000);
    }
    return arg.result;
}
