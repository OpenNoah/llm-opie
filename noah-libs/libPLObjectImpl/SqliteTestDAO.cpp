#include "SqliteDAO.h"
#include "SqliteDBManager.h"
#include "PLObjectImpl.h"
#include <stdio.h>
#include <stdlib.h>

/* RE: vendor: without a return for an object of another class */
GroupTestLevel *SqliteTestDAO::getGroupTestLevel(Account *account, Group *group)
{
    int rows = 0;
    int cols = 0;
    char **result;

    if (group->inherits("GroupImpl")) {
        char *sql = sqlite3_mprintf("SELECT %q,%q,%q FROM %q WHERE %q=%d AND %q=%d", C_AGLEVELNO, C_LEVEL, C_RISE, T_LEVELS,
                                    C_ACCOUNTNO, account->getID(), C_WORDGROUPNO, group->getID());

        SqliteDBManager::createInstance()->open();

        int rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);

        sqlite3_free(sql);
        if (rc != SQLITE_OK || rows <= 0) {
            printf("getGroupTestLevel error\n");
            sqlite3_free_table(result);
            SqliteDBManager::createInstance()->close();
            return 0;
        }

        int id = atoi(result[cols]);
        int level = atoi(result[cols + 1]);
        int rise = atoi(result[cols + 2]);

        sqlite3_free_table(result);
        SqliteDBManager::createInstance()->close();
        return new GroupTestLevelImpl(id, account, group, level, rise);
    } else if (group->inherits("NFlashWordGroup")) {
        char *sql = sqlite3_mprintf("SELECT %q,%q,%q FROM %q WHERE %q=%d AND %q=%d", C_AGLEVELNO, C_LEVEL, C_RISE, T_LEVELS,
                                    C_ACCOUNTNO, account->getID(), C_WORDGROUPNO, group->getID());

        SqliteDBManager::createInstance()->open();

        int rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);

        sqlite3_free(sql);
        if (rc != SQLITE_OK || rows <= 0) {
            printf("getGroupTestLevel error\n");
            sqlite3_free_table(result);
            SqliteDBManager::createInstance()->close();
            return 0;
        }

        int id = atoi(result[cols]);
        int level = atoi(result[cols + 1]);
        int rise = atoi(result[cols + 2]);

        sqlite3_free_table(result);
        SqliteDBManager::createInstance()->close();
        return new GroupTestLevelImpl(id, account, group, level, rise);
    }
    return 0;
}

/* The change against the last test goes into the column Rise: 1 up, 2 the same, 3 down, 0 the
   first test.
   RE: vendor: without a return for an object of another class */
bool SqliteTestDAO::saveGroupTestLevel(GroupTestLevel *level)
{
    int rows = 0;
    int cols = 0;
    char **result;

    if (level->getGroup()->inherits("GroupImpl")) {
        char *sql = sqlite3_mprintf("SELECT %q FROM %q WHERE %q=%d AND %q=%d", C_LEVEL, T_LEVELS,
                                    C_ACCOUNTNO, level->getAccount()->getID(), C_WORDGROUPNO, level->getGroup()->getID());

        SqliteDBManager::createInstance()->open();

        int rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);

        sqlite3_free(sql);
        if (rc != SQLITE_OK) {
            printf("saveGroupTestLevel error1\n");
            sqlite3_free_table(result);
            SqliteDBManager::createInstance()->close();
            return FALSE;
        }
        if (rows > 0) {
            int last = atoi(result[cols]);
            int rise = 0;

            sqlite3_free_table(result);
            if (level->getLevel() > last)
                rise = 1;
            if (level->getLevel() == last)
                rise = 2;
            if (level->getLevel() < last)
                rise = 3;
            sql = sqlite3_mprintf("UPDATE %q SET %q=%d,%q=%d WHERE %q=%d AND %q=%d", T_LEVELS, C_LEVEL, level->getLevel(),
                                  C_RISE, rise, C_ACCOUNTNO, level->getAccount()->getID(),
                                  C_WORDGROUPNO, level->getGroup()->getID());
            rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
            sqlite3_free(sql);
            if (rc != SQLITE_OK) {
                printf("saveGroupTestLevel error2\n");
                SqliteDBManager::createInstance()->close();
                return FALSE;
            }
            SqliteDBManager::createInstance()->close();
            return TRUE;
        }
        sqlite3_free_table(result);
        sql = sqlite3_mprintf("INSERT INTO %q(%q,%q,%q,%q) VALUES(%d,%d,%d,%d)", T_LEVELS,
                              C_ACCOUNTNO, C_WORDGROUPNO, C_LEVEL, C_RISE, level->getAccount()->getID(),
                              level->getGroup()->getID(), level->getLevel(), 0);
        rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
        sqlite3_free(sql);
        if (rc != SQLITE_OK) {
            printf("saveGroupTestLevel error3\n");
            SqliteDBManager::createInstance()->close();
            return FALSE;
        }
        SqliteDBManager::createInstance()->close();
        return TRUE;
    } else if (level->getGroup()->inherits("NFlashWordGroup")) {
        char *sql = sqlite3_mprintf("SELECT %q FROM %q WHERE %q=%d AND %q=%d", C_LEVEL, T_LEVELS,
                                    C_ACCOUNTNO, level->getAccount()->getID(), C_WORDGROUPNO, level->getGroup()->getID());

        SqliteDBManager::createInstance()->open();

        int rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);

        sqlite3_free(sql);
        if (rc != SQLITE_OK) {
            printf("saveGroupTestLevel error4\n");
            sqlite3_free_table(result);
            SqliteDBManager::createInstance()->close();
            return FALSE;
        }
        if (rows > 0) {
            int last = atoi(result[cols]);
            int rise = 0;

            sqlite3_free_table(result);
            if (level->getLevel() > last)
                rise = 1;
            if (level->getLevel() == last)
                rise = 2;
            if (level->getLevel() < last)
                rise = 3;
            sql = sqlite3_mprintf("UPDATE %q SET %q=%d,%q=%d WHERE %q=%d AND %q=%d", T_LEVELS, C_LEVEL, level->getLevel(),
                                  C_RISE, rise, C_ACCOUNTNO, level->getAccount()->getID(),
                                  C_WORDGROUPNO, level->getGroup()->getID());
            rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
            sqlite3_free(sql);
            if (rc != SQLITE_OK) {
                printf("saveGroupTestLevel error5\n");
                SqliteDBManager::createInstance()->close();
                return FALSE;
            }
            SqliteDBManager::createInstance()->close();
            return TRUE;
        }
        sqlite3_free_table(result);
        sql = sqlite3_mprintf("INSERT INTO %q(%q,%q,%q,%q) VALUES(%d,%d,%d,%d)", T_LEVELS,
                              C_ACCOUNTNO, C_WORDGROUPNO, C_LEVEL, C_RISE, level->getAccount()->getID(),
                              level->getGroup()->getID(), level->getLevel(), 0);
        rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
        sqlite3_free(sql);
        if (rc != SQLITE_OK) {
            printf("saveGroupTestLevel error6\n");
            SqliteDBManager::createInstance()->close();
            return FALSE;
        }
        SqliteDBManager::createInstance()->close();
        return TRUE;
    }
#ifndef __mips__
    return FALSE;
#endif
}

SqliteTestDAO::SqliteTestDAO()
{
}

SqliteTestDAO::~SqliteTestDAO()
{
}

bool SqliteTestDAO::clearGroupTestLevel(Account *account)
{
    int id = account->getID();
    char *sql = sqlite3_mprintf("DELETE FROM %q WHERE %q=%d", T_LEVELS, C_ACCOUNTNO, id);

    SqliteDBManager::createInstance()->open();

    int rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
    sqlite3_free(sql);
    if (rc != SQLITE_OK) {
        printf("clearGroupTestLevel error!\n");
        SqliteDBManager::createInstance()->close();
        return FALSE;
    }
    SqliteDBManager::createInstance()->close();
    return TRUE;
}
