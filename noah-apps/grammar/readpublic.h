// The paths of grammar. Header-defined statics: every file that includes this header has its own copies
// (as in the vendor's program). Names ours.

#ifndef READPUBLIC_H
#define READPUBLIC_H

#include <qstring.h>
#include <stdlib.h>

static QString GRAMMAR_PICS_PATH = QString(getenv("OPIEDIR")) + "/pics/np1000/grammerStudy/";
static QString GRAMMAR_SETTINGS_PATH("/mnt/Settings/grammerStudy/");

#endif
