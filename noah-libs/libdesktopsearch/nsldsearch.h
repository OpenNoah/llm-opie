// libdesktopsearch.so (np1501): the calls that other programs use. np1501/notes/60-system-programs.md
#ifndef NSLDSEARCH_H
#define NSLDSEARCH_H

#include <qstring.h>
#include <qstringlist.h>

class QWidget;

// The files of a type: <dir>type.dat has a line "name<br>date" for each type, <dir><name>.dat a path in each line.
#define DS_DIR_USRDISK  "/mnt/UsrDisk/搜学/开放搜索/"
#define DS_DIR_SD       "/mnt/mmc/搜学/开放搜索/"

extern "C" {
int get_file_size(const char *file);
unsigned int GetDiskFreeSize(const char *path);
bool NSLD_Search_judgeSD();                                     // is a card in the slot?
void NSLD_Search_showCatalog(void (*fn)(const QStringList &), QWidget *parent);
void NSLD_Search_showInterface(QWidget *parent);
int NSLD_Search_execAPP(const QString &file);                   // 1: no program for the file, -1: none installed
int NSLD_Search_compare(const QStringList &list, const QString &s);     // the place of s in the sorted list or -1
void NSLD_Search_classFileList(const QString &type, QStringList &files);
void NSLD_Search_classType(QStringList &types);
}

#endif
