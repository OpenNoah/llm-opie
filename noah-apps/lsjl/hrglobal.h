/*
 * hrglobal.h: start-up and shut-down of the history file and the
 * dictionaries for 回顾 (lsjl).
 *
 * Reconstructed from the vendor binary.
 */
#ifndef HRGLOBAL_H
#define HRGLOBAL_H

#include <qstring.h>
#include <dictengine.h>

struct tagGlobalVar {
    QString opieDir;                /* getenv("OPIEDIR"); the member's name is ours */
};
extern tagGlobalVar *g_HR_ptGlobalBar;

int HRInit();                       /* TRUE: success */
void HRUnInit();

/* libDictEngine's history functions that dictengine.h does not declare. */
extern "C" {
int HRDeleteAll(const char *path);
int HRGetWordNum(unsigned short *num);
int HRGetWordList(unsigned short index, unsigned short num, HRWord *buf, unsigned int size);
}

#endif
