#include "SqliteDAO.h"
#include "SqliteDBManager.h"
#include "PLObjectImpl.h"
#include "DateTimeString.h"
#include <stdio.h>
#include <stdlib.h>

QDate SqliteStampDAO::getLastStampDate(Account *account)
{
    QDate date;
    int rows = 0;
    int cols = 0;
    char **result;
    char *sql = sqlite3_mprintf("SELECT MAX(%q) FROM %q WHERE %q=%d", C_STAMPDATE, T_STAMPS, C_ACCOUNTNO, account->getID());

    SqliteDBManager::createInstance()->open();

    int rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);

    sqlite3_free(sql);
    if (rc != SQLITE_OK || rows <= 0) {
        printf("getLastStampDate error or null\n ");
        sqlite3_free_table(result);
        SqliteDBManager::createInstance()->close();
        return date;
    }
    date = QStringToQDate(QString::fromUtf8(result[cols]));
    sqlite3_free_table(result);
    SqliteDBManager::createInstance()->close();
    return date;
}

/* RE: vendor: whether the SELECT worked is not checked. */
bool SqliteStampDAO::saveStampHistory(StampHistory *history)
{
    printf("in saveStampHistory\n");

    int rows = 0;
    int cols = 0;
    char **result;
    char *sql = sqlite3_mprintf("SELECT * FROM %q WHERE %q=%d AND %q='%q'", T_STAMPS,
                                C_ACCOUNTNO, history->getAccount()->getID(),
                                C_STAMPDATE, (const char *)QDateToQString(history->getDate(), "yyyy-mm-dd").utf8());

    SqliteDBManager::createInstance()->open();
    sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);
    sqlite3_free(sql);
    sqlite3_free_table(result);
    if (rows > 0) {
        SqliteDBManager::createInstance()->close();
        return FALSE;
    }
        sql = sqlite3_mprintf("INSERT INTO %q(%q,%q) VALUES(%d,'%q')", T_STAMPS, C_ACCOUNTNO, C_STAMPDATE,
                              history->getAccount()->getID(),
                              (const char *)QDateToQString(history->getDate(), "yyyy-mm-dd").utf8());

        int rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);

        sqlite3_free(sql);
        if (rc != SQLITE_OK) {
            printf("insert HistroyRecord error!\n");
            SqliteDBManager::createInstance()->close();
            return FALSE;
        }
        SqliteDBManager::createInstance()->close();
        return TRUE;
}

List<StampHistory> *SqliteStampDAO::getStampHistories(Account *account, QDate from, QDate to)
{
    int rows = 0;
    int cols = 0;
    char **result;
    char *sql = sqlite3_mprintf("SELECT %q,%q FROM %q WHERE %q=%d AND %q BETWEEN '%q' AND '%q'",
                                C_HISTORYNO, C_STAMPDATE, T_STAMPS, C_ACCOUNTNO, account->getID(), C_STAMPDATE,
                                (const char *)QDateToQString(from, "yyyy-mm-dd").utf8(),
                                (const char *)QDateToQString(to, "yyyy-mm-dd").utf8());

    SqliteDBManager::createInstance()->open();

    int rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);

    sqlite3_free(sql);
    if (rc != SQLITE_OK || rows <= 0) {
        printf("getStampHistories error\n ");
        sqlite3_free_table(result);
        SqliteDBManager::createInstance()->close();
        return 0;
    }

    List<StampHistory> *histories = new List<StampHistory>;

    for (int i = 0; i < rows; i++) {
        StampHistory *history = new StampHistoryImpl(atoi(result[(i + 1) * cols]), account,
                                                     QStringToQDate(QString::fromUtf8(result[(i + 1) * cols + 1])));

        histories->append(history);
    }
    sqlite3_free_table(result);
    SqliteDBManager::createInstance()->close();
    return histories;
}

SqliteStampDAO::SqliteStampDAO()
{
}

SqliteStampDAO::~SqliteStampDAO()
{
}

bool SqliteStampDAO::clearHistories(Account *account)
{
    int id = account->getID();
    char *sql = sqlite3_mprintf("DELETE FROM %q WHERE %q=%d", T_STAMPS, C_ACCOUNTNO, id);

    SqliteDBManager::createInstance()->open();

    int rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
    sqlite3_free(sql);
    if (rc != SQLITE_OK) {
        printf("clearHistories error!\n");
        SqliteDBManager::createInstance()->close();
        return FALSE;
    }
    SqliteDBManager::createInstance()->close();
    return TRUE;
}
