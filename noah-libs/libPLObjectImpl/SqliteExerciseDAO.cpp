#include "SqliteDAO.h"
#include "SqliteDBManager.h"
#include "NFlash.h"
#include "PLObjectImpl.h"
#include "DateTimeString.h"
#include <stdio.h>
#include <stdlib.h>

/* The status of a word: 0 passed, 1 and 2 with help
   RE: vendor: without a return for an object of another class */
bool SqliteExerciseDAO::saveRecored(ExerciseRecord *record)
{
    int rows = 0;
    int cols = 0;
    char **result;

    if (record->getWord()->inherits("WordImpl")) {
        char *sql = sqlite3_mprintf("SELECT %q FROM %q WHERE %q=%d AND %q=%d", C_STATUS, T_EXERCISES,
                                    C_ACCOUNTNO, record->getAccount()->getID(), C_WORDNO, record->getWord()->getID());

        SqliteDBManager::createInstance()->open();

        int rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);

        sqlite3_free(sql);
        if (rc != SQLITE_OK) {
            printf("saveRecored error1\n");
            sqlite3_free_table(result);
            SqliteDBManager::createInstance()->close();
            return FALSE;
        }
        if (rows > 0) {
            int status = atoi(result[cols]);

            sqlite3_free_table(result);
            if (status != 0) {
                sql = sqlite3_mprintf("UPDATE %q SET %q=%d,%q='%q',%q=%d WHERE %q=%d AND %q=%d", T_EXERCISES,
                                      C_STATUS, record->getStatus(),
                                      C_EXERCISEDATE, (const char *)QDateTimeToQString(record->getDateTime(), "yyyy-mm-dd hh:ff:ss").utf8(),
                                      C_TIMEUSED, record->getTimeUsed(), C_ACCOUNTNO, record->getAccount()->getID(),
                                  C_WORDNO, record->getWord()->getID());
                rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
                sqlite3_free(sql);
                if (rc != SQLITE_OK) {
                    printf("saveRecored error2\n");
                    SqliteDBManager::createInstance()->close();
                    return FALSE;
                }
                SqliteDBManager::createInstance()->close();
                return TRUE;
            } else {
                sql = sqlite3_mprintf("UPDATE %q SET %q='%q',%q=%d WHERE %q=%d AND %q=%d", T_EXERCISES,
                                      C_EXERCISEDATE, (const char *)QDateTimeToQString(record->getDateTime(), "yyyy-mm-dd hh:ff:ss").utf8(),
                                      C_TIMEUSED, record->getTimeUsed(), C_ACCOUNTNO, record->getAccount()->getID(),
                                  C_WORDNO, record->getWord()->getID());
                rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
                sqlite3_free(sql);
                if (rc != SQLITE_OK) {
                    printf("saveRecored error3\n");
                    SqliteDBManager::createInstance()->close();
                    return FALSE;
                }
                SqliteDBManager::createInstance()->close();
                return TRUE;
            }
        }
        sqlite3_free_table(result);
        sql = sqlite3_mprintf("INSERT INTO %q(%q,%q,%q,%q,%q) VALUES(%d,%d,%d,'%q',%d)", T_EXERCISES,
                              C_WORDNO, C_ACCOUNTNO, C_STATUS, C_EXERCISEDATE, C_TIMEUSED,
                              record->getWord()->getID(), record->getAccount()->getID(), record->getStatus(),
                              (const char *)QDateTimeToQString(record->getDateTime(), "yyyy-mm-dd hh:ff:ss").utf8(),
                              record->getTimeUsed());
        rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
        sqlite3_free(sql);
        if (rc != SQLITE_OK) {
            printf("saveRecored error4\n");
            SqliteDBManager::createInstance()->close();
            return FALSE;
        }
        SqliteDBManager::createInstance()->close();
        return TRUE;
    } else if (record->getWord()->inherits("NFlashWord")) {
        char *sql = sqlite3_mprintf("SELECT %q FROM %q WHERE %q=%d AND %q=%d", C_STATUS, T_EXERCISES,
                                    C_ACCOUNTNO, record->getAccount()->getID(), C_WORDNO, record->getWord()->getID());

        SqliteDBManager::createInstance()->open();

        int rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);

        sqlite3_free(sql);
        if (rc != SQLITE_OK) {
            printf("saveRecored error5\n");
            sqlite3_free_table(result);
            SqliteDBManager::createInstance()->close();
            return FALSE;
        }
        if (rows > 0) {
            int status = atoi(result[cols]);

            sqlite3_free_table(result);
            if (status != 0) {
                sql = sqlite3_mprintf("UPDATE %q SET %q=%d,%q='%q',%q=%d WHERE %q=%d AND %q=%d", T_EXERCISES,
                                      C_STATUS, record->getStatus(),
                                      C_EXERCISEDATE, (const char *)QDateTimeToQString(record->getDateTime(), "yyyy-mm-dd hh:ff:ss").utf8(),
                                      C_TIMEUSED, record->getTimeUsed(), C_ACCOUNTNO, record->getAccount()->getID(),
                                  C_WORDNO, record->getWord()->getID());
                rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
                sqlite3_free(sql);
                if (rc != SQLITE_OK) {
                    printf("saveRecored error6\n");
                    SqliteDBManager::createInstance()->close();
                    return FALSE;
                }
                SqliteDBManager::createInstance()->close();
                return TRUE;
            } else {
                sql = sqlite3_mprintf("UPDATE %q SET %q='%q',%q=%d WHERE %q=%d AND %q=%d", T_EXERCISES,
                                      C_EXERCISEDATE, (const char *)QDateTimeToQString(record->getDateTime(), "yyyy-mm-dd hh:ff:ss").utf8(),
                                      C_TIMEUSED, record->getTimeUsed(), C_ACCOUNTNO, record->getAccount()->getID(),
                                  C_WORDNO, record->getWord()->getID());
                rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
                sqlite3_free(sql);
                if (rc != SQLITE_OK) {
                    printf("saveRecored error7\n");
                    SqliteDBManager::createInstance()->close();
                    return FALSE;
                }
                SqliteDBManager::createInstance()->close();
                return TRUE;
            }
        }
        sqlite3_free_table(result);
        sql = sqlite3_mprintf("INSERT INTO %q(%q,%q,%q,%q,%q) VALUES(%d,%d,%d,'%q',%d)", T_EXERCISES,
                              C_WORDNO, C_ACCOUNTNO, C_STATUS, C_EXERCISEDATE, C_TIMEUSED,
                              record->getWord()->getID(), record->getAccount()->getID(), record->getStatus(),
                              (const char *)QDateTimeToQString(record->getDateTime(), "yyyy-mm-dd hh:ff:ss").utf8(),
                              record->getTimeUsed());
        rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
        sqlite3_free(sql);
        if (rc != SQLITE_OK) {
            printf("saveRecored error8\n");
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

ExerciseStatus *SqliteExerciseDAO::getExerciseStatus(Account *account)
{
    int rows = 0;
    int cols = 0;
    char **result;
    char *sql = sqlite3_mprintf("SELECT MAX(%q) FROM %q WHERE %q=%d", C_EXERCISEDATE, T_EXERCISES, C_ACCOUNTNO, account->getID());

    SqliteDBManager::createInstance()->open();

    int rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);

    sqlite3_free(sql);
    ExerciseStatus *status;

    if (rc != SQLITE_OK || rows <= 0) {
        printf("getExerciseStatus error\n");
        status = 0;
    } else if (result[cols] == 0) {
        printf("result error");
        status = 0;
    } else {
        QDateTime last = QStringToQDateTime(QString::fromUtf8(result[cols]));

        status = new ExerciseStatusImpl(account, last);
    }

    sqlite3_free_table(result);
    SqliteDBManager::createInstance()->close();
    return status;
}

/* RE: vendor: the database is not closed after success.
   RE: vendor: without a return for an object of another class */
GroupExercise *SqliteExerciseDAO::getGroupExercise(Account *account, Group *group)
{
    int rows = 0;
    int cols = 0;
    char **result;

    if (group->inherits("GroupImpl")) {
        char *sql = sqlite3_mprintf("SELECT %q, COUNT(*) FROM %q NATURAL INNER JOIN %q LEFT OUTER JOIN %q "
                                    " ON %q.%q = %q.%q AND %q.%q = %d WHERE %q.%q = %d  GROUP BY %q ",
                                    C_STATUS, T_WORDS, T_DIVISIONS, T_EXERCISES, T_WORDS, C_WORDNO, T_EXERCISES, C_WORDNO,
                                    T_EXERCISES, C_ACCOUNTNO, account->getID(), T_DIVISIONS, C_WORDGROUPNO, group->getID(), C_STATUS);

        SqliteDBManager::createInstance()->open();

        int rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);

        sqlite3_free(sql);
        if (rc != SQLITE_OK || rows <= 0) {
            if (rc != SQLITE_OK) {
                printf(" sqlite3_errmsg:%s\n", sqlite3_errmsg(SqliteDBManager::createInstance()->Handle()));
                printf("getGroupExercise error1! error code = %d\n", rc);
            } else {
                printf("getGroupExercise norow!\n");
            }
            sqlite3_free_table(result);
            SqliteDBManager::createInstance()->close();
            return 0;
        }

        int once = 0;
        int twice = 0;
        int passed = 0;
        int untouched = 0;

        for (int i = 0; i < rows; i++) {
            if (result[(i + 1) * cols] == 0 || result[(i + 1) * cols][0] == 0)
                untouched = atoi(result[(i + 1) * cols + 1]);
            else if (atoi(result[(i + 1) * cols]) == 0)
                passed = atoi(result[(i + 1) * cols + 1]);
            else if (atoi(result[(i + 1) * cols]) == 1)
                once = atoi(result[(i + 1) * cols + 1]);
            else if (atoi(result[(i + 1) * cols]) == 2)
                twice = atoi(result[(i + 1) * cols + 1]);
            else
                printf("warning unhanled result:%d\n", atoi(result[(i + 1) * cols]));
        }
        sqlite3_free_table(result);
        return new GroupExerciseImpl(passed, once + twice, passed + once + untouched + twice, group, account);
    } else if (group->inherits("NFlashWordGroup")) {
        char *sql = sqlite3_mprintf("SELECT %q, COUNT(*) FROM %q NATURAL INNER JOIN %q LEFT OUTER JOIN %q "
                                    " ON %q.%q = %q.%q AND %q.%q = %d WHERE %q.%q = %d  GROUP BY %q ",
                                    C_STATUS, T_WORDS, T_DIVISIONS, T_EXERCISES, T_WORDS, C_WORDNO, T_EXERCISES, C_WORDNO,
                                    T_EXERCISES, C_ACCOUNTNO, account->getID(), T_DIVISIONS, C_WORDGROUPNO, group->getID(), C_STATUS);

        SqliteDBManager::createInstance()->open();

        int rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);

        sqlite3_free(sql);
        if (rc != SQLITE_OK || rows <= 0) {
            printf("getGroupExercise error1\n");
            sqlite3_free_table(result);
            SqliteDBManager::createInstance()->close();
            return 0;
        }

        int once = 0;
        int twice = 0;
        int passed = 0;
        int untouched = 0;

        for (int i = 0; i < rows; i++) {
            if (result[(i + 1) * cols] == 0 || result[(i + 1) * cols][0] == 0)
                untouched = atoi(result[(i + 1) * cols + 1]);
            else if (atoi(result[(i + 1) * cols]) == 0)
                passed = atoi(result[(i + 1) * cols + 1]);
            else if (atoi(result[(i + 1) * cols]) == 1)
                once = atoi(result[(i + 1) * cols + 1]);
            else if (atoi(result[(i + 1) * cols]) == 2)
                twice = atoi(result[(i + 1) * cols + 1]);
        }
        sqlite3_free_table(result);
        return new GroupExerciseImpl(passed, once + twice, passed + once + untouched + twice, group, account);
    }
#ifndef __mips__
    return 0;
#endif
}

/* RE: vendor: without a return for an object of another class */
Division *SqliteExerciseDAO::getLastLearnedDivision(Account *account, Group *group)
{
    printf("in SqliteExerciseDAO::getLastLearnedDivision\n");

    int rows = 0;
    int cols = 0;
    char **result;

    if (group->inherits("GroupImpl")) {
        char *sql = sqlite3_mprintf("SELECT %q.%q,%q.%q FROM %q NATURAL INNER JOIN %q NATURAL INNER JOIN %q "
                                    " WHERE %q.%q = %d AND %q.%q = %d  ORDER BY %q.%q DESC  LIMIT 1",
                                    T_DIVISIONS, C_WORDDIVISIONNO, T_DIVISIONS, C_DIVISIONINDEX, T_EXERCISES, T_WORDS, T_DIVISIONS,
                                    T_EXERCISES, C_ACCOUNTNO, account->getID(), T_DIVISIONS, C_WORDGROUPNO, group->getID(),
                                    T_EXERCISES, C_EXERCISEDATE);

        SqliteDBManager::createInstance()->open();

        int rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);

        sqlite3_free(sql);
        if (rc != SQLITE_OK) {
            printf(" sqlite3_errmsg:%s\n", sqlite3_errmsg(SqliteDBManager::createInstance()->Handle()));
            printf("getLastLearnedDivision error2! error code = %d\n", rc);
        } else if (rows > 0) {
            int id = atoi(result[cols]);
            int index = atoi(result[cols + 1]);

            sqlite3_free_table(result);
            SqliteDBManager::createInstance()->close();
            return new DivisionImpl(id, index, group);
        } else if (rows == 0) {
            printf("getLastLearnedDivision no record\n");
        }
        sqlite3_free_table(result);
        SqliteDBManager::createInstance()->close();
        return 0;
    } else if (group->inherits("NFlashWordGroup")) {
        char *sql = sqlite3_mprintf("SELECT %q.%q,%q.%q FROM %q NATURAL INNER JOIN %q NATURAL INNER JOIN %q "
                                    " WHERE %q.%q = %d AND %q.%q = %d  ORDER BY %q.%q DESC  LIMIT 1",
                                    T_DIVISIONS, C_WORDDIVISIONNO, T_DIVISIONS, C_DIVISIONINDEX, T_EXERCISES, T_WORDS, T_DIVISIONS,
                                    T_EXERCISES, C_ACCOUNTNO, account->getID(), T_DIVISIONS, C_WORDGROUPNO, group->getID(),
                                    T_EXERCISES, C_EXERCISEDATE);

        SqliteDBManager::createInstance()->open();

        int rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);

        sqlite3_free(sql);
        if (rc != SQLITE_OK) {
            printf(" sqlite3_errmsg:%s\n", sqlite3_errmsg(SqliteDBManager::createInstance()->Handle()));
            printf("getLastLearnedDivision error2! error code = %d\n", rc);
        } else if (rows > 0) {
            int id = atoi(result[cols]);
            int index = atoi(result[cols + 1]);

            sqlite3_free_table(result);
            SqliteDBManager::createInstance()->close();
            return new NFlashWordDivision(id, index, group);
        } else if (rows == 0) {
            printf("getLastLearnedDivision no record\n");
        }
        sqlite3_free_table(result);
        SqliteDBManager::createInstance()->close();
        return 0;
    }
#ifndef __mips__
    return 0;
#endif
}

/* RE: vendor: without a return for an object of another class */
List<Word> *SqliteExerciseDAO::getUnpassedWords(Division *division, Account *account)
{
    int rows = 0;
    int cols = 0;
    char **result;

    if (division->inherits("DivisionImpl")) {
        char *sql = sqlite3_mprintf("SELECT %q.%q,%q.%q FROM %q INNER JOIN %q ON %q.%q=%q.%q "
                                    "WHERE %q.%q=%d AND %q.%q=%d AND %q.%q IN(1,2)",
                                    T_EXERCISES, C_WORDNO, T_WORDS, C_WORDINDEX, T_EXERCISES, T_WORDS, T_EXERCISES, C_WORDNO,
                                    T_WORDS, C_WORDNO, T_WORDS, C_WORDDIVISIONNO, division->getID(), T_EXERCISES, C_ACCOUNTNO,
                                    account->getID(), T_EXERCISES, C_STATUS);

        SqliteDBManager::createInstance()->open();

        int rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);

        sqlite3_free(sql);
        if (rc != SQLITE_OK || rows <= 0) {
            printf("getUnpassedWords error1 and nrow=%d\n ", rows);
            sqlite3_free_table(result);
            SqliteDBManager::createInstance()->close();
            return 0;
        }

        List<Word> *list = new List<Word>;

        for (int i = 0; i < rows; i++)
            list->append(new WordImpl(atoi(result[(i + 1) * cols]), atoi(result[(i + 1) * cols + 1]), division));
        sqlite3_free_table(result);
        SqliteDBManager::createInstance()->close();
        return list;
    } else if (division->inherits("NFlashWordDivision")) {
        char *sql = sqlite3_mprintf("SELECT %q.%q,%q.%q FROM %q INNER JOIN %q ON %q.%q=%q.%q "
                                    "WHERE %q.%q=%d AND %q.%q=%d AND %q.%q IN(1,2)",
                                    T_EXERCISES, C_WORDNO, T_WORDS, C_WORDINDEX, T_EXERCISES, T_WORDS, T_EXERCISES, C_WORDNO,
                                    T_WORDS, C_WORDNO, T_WORDS, C_WORDDIVISIONNO, division->getID(), T_EXERCISES, C_ACCOUNTNO,
                                    account->getID(), T_EXERCISES, C_STATUS);

        SqliteDBManager::createInstance()->open();

        int rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);

        sqlite3_free(sql);
        if (rc != SQLITE_OK || rows <= 0) {
            printf("getUnpassedWords error2 and nrow=%d\n ", rows);
            sqlite3_free_table(result);
            SqliteDBManager::createInstance()->close();
            return 0;
        }

        List<Word> *list = new List<Word>;

        for (int i = 0; i < rows; i++)
            list->append(new NFlashWord(atoi(result[(i + 1) * cols]), atoi(result[(i + 1) * cols + 1]), division));
        sqlite3_free_table(result);
        SqliteDBManager::createInstance()->close();
        return list;
    }
#ifndef __mips__
    return 0;
#endif
}

SqliteExerciseDAO::SqliteExerciseDAO()
{
}

SqliteExerciseDAO::~SqliteExerciseDAO()
{
}

bool SqliteExerciseDAO::clearRecords(Account *account)
{
    int id = account->getID();
    char *sql = sqlite3_mprintf("DELETE FROM %q WHERE %q=%d", T_EXERCISES, C_ACCOUNTNO, id);

    SqliteDBManager::createInstance()->open();

    int rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
    sqlite3_free(sql);
    if (rc != SQLITE_OK) {
        printf("clearRecords error!\n");
        SqliteDBManager::createInstance()->close();
        return FALSE;
    }
    SqliteDBManager::createInstance()->close();
    return TRUE;
}
