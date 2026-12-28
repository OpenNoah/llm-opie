#include "SqliteDAO.h"
#include "SqliteDBManager.h"
#include <stdio.h>

void SqliteTransactionalDAO::rollbackTransaction(QCString name)
{
    char *sql = sqlite3_mprintf("ROLLBACK TRANSACTION %q", (const char *)name);

    int rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);

    sqlite3_free(sql);
    if (rc != SQLITE_OK) {
        printf(" sqlite3_errmsg:%s\n", sqlite3_errmsg(SqliteDBManager::createInstance()->Handle()));
        printf("rollback_trans error! error code = %d\n", rc);
    }
}

void SqliteTransactionalDAO::beginTransaction(QCString name)
{
    char *sql = sqlite3_mprintf("BEGIN TRANSACTION %q", (const char *)name);

    printf("%s\n", sql);
    SqliteDBManager::createInstance()->open();

    int rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);

    sqlite3_free(sql);
    if (rc != SQLITE_OK) {
        printf(" sqlite3_errmsg:%s\n", sqlite3_errmsg(SqliteDBManager::createInstance()->Handle()));
        printf("rollback_trans error! error code = %d\n", rc);
    }
}

void SqliteTransactionalDAO::commitTransaction(QCString name)
{
    char *sql = sqlite3_mprintf("COMMIT TRANSACTION %q", (const char *)name);

    int rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);

    sqlite3_free(sql);
    if (rc != SQLITE_OK) {
        printf(" sqlite3_errmsg:%s\n", sqlite3_errmsg(SqliteDBManager::createInstance()->Handle()));
        printf("rollback_trans error! error code = %d\n", rc);
    }
}
