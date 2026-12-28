// The directories of the program, set in main.cpp
#ifndef IDEGLOBAL_H
#define IDEGLOBAL_H

#include <qstring.h>
#include <qtextcodec.h>

extern QString g_ide_path;
extern QString g_ide_work_path;
extern QString g_ide_help_path;
extern QString g_ide_cfg_path;
extern QString g_ide_pics_path;
extern bool g_bEmptyPrj;

#define GBK QTextCodec::codecForName( "GBK" )

#endif
