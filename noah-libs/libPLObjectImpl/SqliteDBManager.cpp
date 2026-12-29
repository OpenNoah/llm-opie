#include "SqliteDBManager.h"
#include <qapplication.h>
#include <stdio.h>
#include <qpe/noahrootfs.h>

SqliteDBManager *SqliteDBManager::DBManager = 0;

SqliteDBManager *SqliteDBManager::createInstance()
{
    if (DBManager == 0)
        DBManager = new SqliteDBManager;
    return DBManager;
}

SqliteDBManager::SqliteDBManager() : m_db(0), m_open(FALSE), m_quit(FALSE)
{
    connect(qApp, SIGNAL(aboutToQuit()), this, SLOT(aboutToClose()));
}

SqliteDBManager::~SqliteDBManager()
{
}

bool SqliteDBManager::open()
{
    if (!m_open) {
        if (sqlite3_open(NOAH_PATH_C("/opt/QtPalmtop/Settings/PocketListening.db"), &m_db) == SQLITE_OK) {
            printf("sqlite3_open ok\n");
            m_open = CreateTable();
            printf("openflag after Init = %d\n", m_open);
        } else {
            printf("Can't open database\n");
        }
    }
    return m_open;
}

void SqliteDBManager::aboutToClose()
{
    m_quit = TRUE;
    close();
}

/* Closes only when the program ends: all others who call it leave the database open. */
void SqliteDBManager::close()
{
    if (m_quit) {
        if (m_db) {
            if (sqlite3_close(m_db) != SQLITE_OK)
                printf("Can't close database\n");
            delete this;
            DBManager = 0;
        }
    }
}

/* RE: vendor: the text of a failed command is not freed. */
bool SqliteDBManager::CreateTable()
{
    char *sql = sqlite3_mprintf("BEGIN IMMEDIATE TRANSACTION Trans_CreateTable");
    int rc = sqlite3_exec(m_db, sql, 0, 0, 0);

    sqlite3_free(sql);
    if (rc != SQLITE_OK) {
        printf(" sqlite3_errmsg:%s\n", sqlite3_errmsg(m_db));
        printf("create table error! error code = %d\n", rc);
        return FALSE;
    }

    sql = sqlite3_mprintf("CREATE TABLE IF NOT EXISTS %q(%q INTEGER PRIMARY KEY,%q INTEGER,%q VARCHAR(255) NOT NULL,"
                          "%q VARCHAR(255) NOT NULL,%q VARCHAR(255) NOT NULL)",
                          T_WELCOMES, C_WELCOMENO, C_TYPENO, C_TEXT, C_SOUNDPATH, C_EMOTIONPATH);
    rc = sqlite3_exec(m_db, sql, 0, 0, 0);
    if (rc != SQLITE_OK) {
        printf("ceate table Welcomes error!\n");
        rollback_trans("Trans_CreateTable");
        return FALSE;
    }
    sqlite3_free(sql);

    sql = sqlite3_mprintf("CREATE TABLE IF NOT EXISTS %q(%q INTEGER PRIMARY KEY,%q VARCHAR(20) NOT NULL UNIQUE,"
                          "%q INTEGER NOT NULL)",
                          T_ACCOUNTS, C_ACCOUNTNO, C_ACCOUNTNAME, C_LEVEL);
    rc = sqlite3_exec(m_db, sql, 0, 0, 0);
    if (rc != SQLITE_OK) {
        printf("ceate table Accounts error!\n");
        rollback_trans("Trans_CreateTable");
        return FALSE;
    }
    sqlite3_free(sql);

    sql = sqlite3_mprintf("CREATE TABLE IF NOT EXISTS %q(%q INTEGER PRIMARY KEY,%q INTEGER NOT NULL,%q DATE NOT NULL,"
                          "UNIQUE(%q,%q))",
                          T_STAMPS, C_HISTORYNO, C_ACCOUNTNO, C_STAMPDATE, C_ACCOUNTNO, C_STAMPDATE);
    rc = sqlite3_exec(m_db, sql, 0, 0, 0);
    if (rc != SQLITE_OK) {
        printf("ceate table StampHistory error!\n");
        rollback_trans("Trans_CreateTable");
        return FALSE;
    }
    sqlite3_free(sql);

    sql = sqlite3_mprintf("CREATE TABLE IF NOT EXISTS %q(%q INTEGER PRIMARY KEY,%q INTEGER NOT NULL UNIQUE,"
                          "%q VARCHAR(20) NOT NULL,%q VARCHAR(20) NOT NULL,%q VARCHAR(255) NOT NULL,%q INTEGER,"
                          "%q INTEGER,%q INTEGER,%q INTEGER)",
                          T_PACKAGES, C_SOURCEBAGNO, C_BAGMID, C_BAGVERSION, C_BAGNAME, C_BAGPATH, C_TYPECOUNT,
                          C_GROUPCOUNT, C_DIVISIONCOUNT, C_WORDCOUNT);
    rc = sqlite3_exec(m_db, sql, 0, 0, 0);
    if (rc != SQLITE_OK) {
        printf("ceate table SourceBag error!\n");
        rollback_trans("Trans_CreateTable");
        return FALSE;
    }
    sqlite3_free(sql);

    sql = sqlite3_mprintf("CREATE TABLE IF NOT EXISTS %q(%q INTEGER PRIMARY KEY,%q INTEGER NOT NULL,"
                          "%q INTEGER NOT NULL,%q VARCHAR(20) NOT NULL,%q INTEGER)",
                          T_CATEGORIES, C_WORDTYPENO, C_TYPEINDEX, C_SOURCEBAGNO, C_TYPENAME, C_GROUPCOUNT);
    rc = sqlite3_exec(m_db, sql, 0, 0, 0);
    if (rc != SQLITE_OK) {
        printf("ceate table WordType error!\n");
        rollback_trans("Trans_CreateTable");
        return FALSE;
    }
    sqlite3_free(sql);

    sql = sqlite3_mprintf("CREATE TABLE IF NOT EXISTS %q(%q INTEGER PRIMARY KEY,%q INTEGER NOT NULL,"
                          "%q INTEGER NOT NULL,%q VARCHAR(20) NOT NULL,%q INTEGER)",
                          T_GROUPS, C_WORDGROUPNO, C_GROUPINDEX, C_WORDTYPENO, C_GROUPNAME, C_DIVISIONCOUNT);
    rc = sqlite3_exec(m_db, sql, 0, 0, 0);
    if (rc != SQLITE_OK) {
        printf("ceate table WordGroup error!\n");
        rollback_trans("Trans_CreateTable");
        return FALSE;
    }
    sqlite3_free(sql);

    sql = sqlite3_mprintf("CREATE TABLE IF NOT EXISTS %q(%q INTEGER PRIMARY KEY,%q INTEGER NOT NULL,"
                          "%q INTEGER NOT NULL,%q INTEGER)",
                          T_DIVISIONS, C_WORDDIVISIONNO, C_DIVISIONINDEX, C_WORDGROUPNO, C_WORDCOUNT);
    rc = sqlite3_exec(m_db, sql, 0, 0, 0);
    if (rc != SQLITE_OK) {
        printf("ceate table WordDivision error!\n");
        rollback_trans("Trans_CreateTable");
        return FALSE;
    }
    sqlite3_free(sql);

    sql = sqlite3_mprintf("CREATE TABLE IF NOT EXISTS %q(%q INTEGER PRIMARY KEY,%q INTEGER NOT NULL,"
                          "%q INTEGER NOT NULL)",
                          T_WORDS, C_WORDNO, C_WORDDIVISIONNO, C_WORDINDEX);
    rc = sqlite3_exec(m_db, sql, 0, 0, 0);
    if (rc != SQLITE_OK) {
        printf("ceate table Words error!\n");
        rollback_trans("Trans_CreateTable");
        return FALSE;
    }
    sqlite3_free(sql);

    sql = sqlite3_mprintf("CREATE TABLE IF NOT EXISTS %q(%q INTEGER PRIMARY KEY,%q INTEGER NOT NULL,"
                          "%q INTEGER NOT NULL,%q INTEGER,%q DATETIME,%q INTEGER,UNIQUE(%q,%q))",
                          T_EXERCISES, C_EXERCISENO, C_WORDNO, C_ACCOUNTNO, C_STATUS, C_EXERCISEDATE, C_TIMEUSED,
                          C_ACCOUNTNO, C_WORDNO);
    rc = sqlite3_exec(m_db, sql, 0, 0, 0);
    if (rc != SQLITE_OK) {
        printf("ceate table ExerciseBook error!\n");
        rollback_trans("Trans_CreateTable");
        return FALSE;
    }
    sqlite3_free(sql);

    sql = sqlite3_mprintf("CREATE TABLE IF NOT EXISTS %q(%q INTEGER PRIMARY KEY,%q INTEGER NOT NULL,"
                          "%q INTEGER NOT NULL,%q INTEGER NOT NULL)",
                          T_PICTURES, C_PICTURENO, C_SOURCEBAGNO, C_PICINDEX, C_MODEL);
    rc = sqlite3_exec(m_db, sql, 0, 0, 0);
    if (rc != SQLITE_OK) {
        printf("ceate table Pictures error!\n");
        rollback_trans("Trans_CreateTable");
        return FALSE;
    }
    sqlite3_free(sql);

    sql = sqlite3_mprintf("CREATE TABLE IF NOT EXISTS %q(%q INTEGER PRIMARY KEY,%q INTEGER NOT NULL,"
                          "%q INTEGER NOT NULL,%q INTEGER NOT NULL,%q INTEGER NOT NULL,UNIQUE(%q,%q))",
                          T_LEVELS, C_AGLEVELNO, C_ACCOUNTNO, C_WORDGROUPNO, C_LEVEL, C_RISE, C_ACCOUNTNO,
                          C_WORDGROUPNO);
    rc = sqlite3_exec(m_db, sql, 0, 0, 0);
    if (rc != SQLITE_OK) {
        printf("ceate table AccountGroupLevel error!\n");
        rollback_trans("Trans_CreateTable");
        return FALSE;
    }
    sqlite3_free(sql);

    sql = sqlite3_mprintf("COMMIT TRANSACTION Trans_CreateTable");
    rc = sqlite3_exec(m_db, sql, 0, 0, 0);
    sqlite3_free(sql);
    if (rc != SQLITE_OK) {
        printf(" sqlite3_errmsg:%s\n", sqlite3_errmsg(m_db));
        printf("carete table error! error code = %d\n", rc);
        return FALSE;
    }
    return TRUE;
}

void SqliteDBManager::rollback_trans(const char *name)
{
    char *sql = sqlite3_mprintf("ROLLBACK TRANSACTION %q", name);
    int rc = sqlite3_exec(m_db, sql, 0, 0, 0);

    sqlite3_free(sql);
    if (rc != SQLITE_OK) {
        printf(" sqlite3_errmsg:%s\n", sqlite3_errmsg(m_db));
        printf("rollback_trans error! error code = %d\n", rc);
    }
}

void SqliteDBManager::Init()
{
}

sqlite3 *SqliteDBManager::Handle()
{
    return m_db;
}
