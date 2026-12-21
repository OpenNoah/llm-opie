/*
 * gradeglobal.h: g_tGrade, the state 分级词典 (gradedic) shares between its
 * windows: the chosen grade level and its name, the input method, the
 * OPIEDIR path. Defined in main.cpp (vendor: exported, 16 bytes of .bss).
 * The field and type names are ours.
 */
#ifndef GRADEGLOBAL_H
#define GRADEGLOBAL_H

#include <qstring.h>

struct GradeState
{
    unsigned short inputMethod;     /* +0 the input widget's current input method */
    QString caption;                /* +4 the level's name, the windows' caption */
    QString opiePath;               /* +8 getenv("OPIEDIR") */
    unsigned int grade;             /* +12 the level, 1..16 (0 = all levels) */
};

extern GradeState g_tGrade;

#endif
