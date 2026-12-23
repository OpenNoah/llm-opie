/*
 * dmglobal.h: cartondic's directories, the data files and the engines
 * (global.cpp), and the path of the running executable (exepath.cpp). The
 * function names are the vendor's exports, the rest is ours.
 */
#ifndef DMGLOBAL_H
#define DMGLOBAL_H

#include <qstring.h>
#include <qwindowdefs.h>

/* Where the dictionary's data file may be; a third place is
   <directory of the executable>/../lib/ndf.ndf. */
#define DM_DATA_USRDISK "/mnt/UsrDisk/辞典/其他辞典/动漫词典/动漫词典.bin"
#define DM_DATA_MMC     "/mnt/mmc/辞典/其他辞典/动漫词典/动漫词典.bin"
#define DM_DATA_LIB     "lib/ndf.ndf"

void InitGlobalDir();
char *GetAppPreDir();                   /* "<directory of the executable>/../" */
char *GetPicDir();                      /* "<the same>pics/np1000/dict/" */
int CheckFileIsExist(char *file);       /* 1: file exists and is writable */
int InitDataEngeine();                  /* always 1 */
void UnInitDataEngeine();

/* The path of the running executable in buf; 0: error, or it does not fit. */
char *getexename(char *buf, size_t size);
/* Its directory, with the final '/'. */
char *NMGetExePath(char *buf, int size);

#endif
