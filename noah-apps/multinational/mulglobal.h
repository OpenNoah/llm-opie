/*
 * mulglobal.h: multinational's directories and the TTS and mp3 engines
 * (global.cpp), and the path of the running executable (exepath.cpp). The
 * function names are the vendor's exports, the rest is ours.
 */
#ifndef MULGLOBAL_H
#define MULGLOBAL_H

#include <qstring.h>
#include <qwindowdefs.h>

void InitGlobalDir();
char *GetAppPreDir();                   /* "<directory of the executable>/../" */
char *GetPicDir();                      /* "<the same>pics/np1000/dict/" */
int InitDataEngeine();                  /* always 1 */
void UnInitDataEngeine();

/* The path of the running executable in buf; 0: error, or it does not fit. */
char *getexename(char *buf, size_t size);
/* Its directory, with the final '/'. */
char *NMGetExePath(char *buf, int size);

#endif
