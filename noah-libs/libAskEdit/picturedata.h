// Where the pictures of the formula editor are (libAskEdit.so).
#ifndef PICTUREDATA_H
#define PICTUREDATA_H

#include <qstring.h>

#include <stdlib.h>

inline QString qembed_findData(const char *name)
{
    return QString(getenv("OPIEDIR")) + "/pics/np1000/noahask/" + name;
}

#endif
