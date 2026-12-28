// The functions of libsqlite this program uses.

#ifndef SQLITEDECL_H
#define SQLITEDECL_H

struct sqlite3;

extern "C" {
int sqlite3_open(const char *file, sqlite3 **db);
int sqlite3_close(sqlite3 *db);
int sqlite3_exec(sqlite3 *db, const char *sql, int (*callback)(void *, int, char **, char **), void *arg,
                 char **error);
char *sqlite3_mprintf(const char *format, ...);
void sqlite3_free(void *p);
int sqlite3_get_table(sqlite3 *db, const char *sql, char ***result, int *rows, int *columns, char **error);
void sqlite3_free_table(char **result);
}
#include <qpe/noahrootfs.h>
#ifdef NOAH_HOST_PORT
#define sqlite3_open(file, db) sqlite3_open(NOAH_PATH_C(file), db)
#endif

#endif
