/*
 * gdglobal.h: graphicdic's directories and data files (global.cpp), and the
 * path of the running executable (exepath.cpp). The function names are the
 * vendor's exports, the rest is ours.
 */
#ifndef GDGLOBAL_H
#define GDGLOBAL_H

#include <qstring.h>
#include <qwindowdefs.h>

/* The parameter types of the moc'ed slots; the names are the vendor's. */
typedef int INT32;
typedef unsigned int UINT32;

/* Where the dictionary's data file may be, in this order; the third place is
   <directory of the executable>/../data/np860.tjd. */
#define GD_DATA_USRDISK "/mnt/UsrDisk/辞典/其他辞典/图解词典/图解词典.tjd"
#define GD_DATA_MMC     "/mnt/mmc/辞典/其他辞典/图解词典/图解词典.tjd"
#define GD_DATA_APP     "data/np860.tjd"

void InitGlobalDir();
char *GetAppPreDir();                   /* "<directory of the executable>/../" */
char *GetPicDir();                      /* "<the same>pics/np1000/dict/" */
bool CheckFileIsExist(char *file);      /* file exists and is writable */

/* The path of the running executable in buf; 0: error, or it does not fit. */
char *getexename(char *buf, size_t size);
/* Its directory, with the final '/'. */
char *NMGetExePath(char *buf, int size);

#endif
