// The paths of read. Header-defined statics: every file that includes this header has its own copies
// (as in the vendor's program). Names ours.

#ifndef READPUBLIC_H
#define READPUBLIC_H

#include <qstring.h>
#include <stdlib.h>

static QString READ_PICS_PATH = QString(getenv("OPIEDIR")) + "/pics/np1000/ReadPractice/";
static QString READ_SETTINGS_PATH("/mnt/Settings/ReadPractice/");

#endif
