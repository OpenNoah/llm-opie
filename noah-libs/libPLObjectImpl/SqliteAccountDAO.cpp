#include "SqliteDAO.h"
#include "SqliteDBManager.h"
#include "PLObjectImpl.h"
#include <stdio.h>
#include <stdlib.h>

/* RE: vendor: if the INSERT fails, `result` is freed without a value. */
Account *SqliteAccountDAO::createAccount(QString name)
{
    int rows;
    int cols;
#ifdef __mips__
    char **result;
#else
    char **result = 0;
#endif
    char *sql = sqlite3_mprintf("INSERT INTO %q(%q,%q) VALUES('%q',%d)", T_ACCOUNTS, C_ACCOUNTNAME, C_LEVEL,
                                (const char *)name.utf8(), 0);

    SqliteDBManager::createInstance()->open();

    int rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);

    sqlite3_free(sql);
    if (rc != SQLITE_OK) {
        printf("create account error\n");
        sqlite3_free_table(result);
        SqliteDBManager::createInstance()->close();
        return 0;
    }
    sql = sqlite3_mprintf("SELECT %q FROM %q WHERE %q='%q'", C_ACCOUNTNO, T_ACCOUNTS, C_ACCOUNTNAME,
                          (const char *)name.utf8());
    rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);
    sqlite3_free(sql);
    if (rc != SQLITE_OK || rows <= 0) {
        printf("get account no error\n");
        sqlite3_free_table(result);
        SqliteDBManager::createInstance()->close();
        return 0;
    }
    if (result[cols] == 0) {
        printf("AccountNo is null\n");
        sqlite3_free_table(result);
        SqliteDBManager::createInstance()->close();
        return 0;
    }

    int id = atoi(result[cols]);

    sqlite3_free_table(result);
    SqliteDBManager::createInstance()->close();

    Account *account = new AccountImpl(id, name, 0);

    if (account == 0) {
        printf("new account is null\n");
        return 0;
    }
    return account;
}

bool SqliteAccountDAO::updateAccount(Account *account)
{
    printf("in updateaccount\n");

    char *sql = sqlite3_mprintf("UPDATE %q SET %q='%q',%q=%d WHERE %q=%d", T_ACCOUNTS,
                                C_ACCOUNTNAME, (const char *)account->getName().utf8(),
                                C_LEVEL, account->getLevel(), C_ACCOUNTNO, account->getID());

    SqliteDBManager::createInstance()->open();

    int rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);

    sqlite3_free(sql);
    if (rc != SQLITE_OK) {
        printf("del account error!\n");
        SqliteDBManager::createInstance()->close();
        return FALSE;
    }
    SqliteDBManager::createInstance()->close();
    return TRUE;
}

Account *SqliteAccountDAO::getAccount(QString name)
{
    int rows;
    int cols;
    char **result;
    char *sql = sqlite3_mprintf("SELECT %q,%q FROM %q WHERE %q='%q'", C_ACCOUNTNO, C_LEVEL, T_ACCOUNTS, C_ACCOUNTNAME,
                                (const char *)name.utf8());

    SqliteDBManager::createInstance()->open();

    int rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);

    sqlite3_free(sql);
    if (rc != SQLITE_OK || rows <= 0) {
        printf("get account error\n");
        sqlite3_free_table(result);
        SqliteDBManager::createInstance()->close();
        return 0;
    }
    if (result[cols] == 0) {
        printf("AccountNo is null\n");
        sqlite3_free_table(result);
        SqliteDBManager::createInstance()->close();
        return 0;
    }

    int id = atoi(result[cols]);

    if (result[cols + 1] == 0) {
        printf("level is null\n");
        sqlite3_free_table(result);
        SqliteDBManager::createInstance()->close();
        return 0;
    }

    int level = atoi(result[cols + 1]);

    sqlite3_free_table(result);
    SqliteDBManager::createInstance()->close();

    Account *account = new AccountImpl(id, name, level);

    if (account == 0)
        return 0;
    return account;
}

List<Account> *SqliteAccountDAO::getAllAccounts()
{
    QString name;
    int rows;
    int cols;
    char **result;
    char *sql = sqlite3_mprintf("SELECT %q,%q,%q FROM %q", C_ACCOUNTNO, C_ACCOUNTNAME, C_LEVEL, T_ACCOUNTS);

    SqliteDBManager::createInstance()->open();

    int rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);

    sqlite3_free(sql);
    if (rc == SQLITE_OK && rows > 0) {
        List<Account> *accounts = new List<Account>;

        for (int i = 0; i < rows; i++) {
            if (result[(i + 1) * cols] != 0) {
                int id = atoi(result[(i + 1) * cols]);

                if (result[(i + 1) * cols + 1] == 0) {
                    printf("AccountName is null\n");
                    sqlite3_free_table(result);
                    delete accounts;
                    SqliteDBManager::createInstance()->close();
                    return 0;
                }
                name = QString::fromUtf8(result[(i + 1) * cols + 1]);
                if (result[(i + 1) * cols + 2] == 0) {
                    printf("lLevel is null\n");
                    sqlite3_free_table(result);
                    delete accounts;
                    SqliteDBManager::createInstance()->close();
                    return 0;
                }

                int level = atoi(result[(i + 1) * cols + 2]);

                accounts->append(new AccountImpl(id, name, level));
            } else {
                printf("AccountNo is null\n");
                sqlite3_free_table(result);
                delete accounts;
                SqliteDBManager::createInstance()->close();
                return 0;
            }
        }
        sqlite3_free_table(result);
        SqliteDBManager::createInstance()->close();
        return accounts;
    } else {
        printf("get all account error\n");
        sqlite3_free_table(result);
        SqliteDBManager::createInstance()->close();
        return 0;
    }
}

SqliteAccountDAO::SqliteAccountDAO()
{
}

SqliteAccountDAO::~SqliteAccountDAO()
{
}

bool SqliteAccountDAO::deleteAccount(Account *account)
{
    int id = account->getID();
    char *sql = sqlite3_mprintf("DELETE FROM %q WHERE %q=%d", T_ACCOUNTS, C_ACCOUNTNO, id);

    SqliteDBManager::createInstance()->open();

    int rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);

    sqlite3_free(sql);
    if (rc != SQLITE_OK) {
        printf("del account error!\n");
        SqliteDBManager::createInstance()->close();
        return FALSE;
    }
    sql = sqlite3_mprintf("DELETE FROM %q WHERE %q=%d", T_STAMPS, C_ACCOUNTNO, id);
    rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
    sqlite3_free(sql);
    if (rc != SQLITE_OK) {
        printf("del stamphistory error!\n");
        SqliteDBManager::createInstance()->close();
        return FALSE;
    }
    sql = sqlite3_mprintf("DELETE FROM %q WHERE %q=%d", T_EXERCISES, C_ACCOUNTNO, id);
    rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
    sqlite3_free(sql);
    if (rc != SQLITE_OK) {
        printf("del exercisebook error!\n");
        SqliteDBManager::createInstance()->close();
        return FALSE;
    }
    sql = sqlite3_mprintf("DELETE FROM %q WHERE %q=%d", T_LEVELS, C_ACCOUNTNO, id);
    rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
    sqlite3_free(sql);
    if (rc != SQLITE_OK) {
        printf("del exercisebook error!\n");
        SqliteDBManager::createInstance()->close();
        return FALSE;
    }
    SqliteDBManager::createInstance()->close();
    return TRUE;
}
