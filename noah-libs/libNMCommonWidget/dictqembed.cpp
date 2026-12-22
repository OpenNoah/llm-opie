/*
 * dictqembed.cpp: Dict_qembed_findData, the library's picture lookup. In
 * spite of the qembed name nothing is embedded: the name is a path below
 * $OPIEDIR.
 */
#include "nmcommondefs.h"

#include <stdlib.h>

QString Dict_qembed_findData(const char *name)
{
    if (!name)
        return QString::null;
    QString path = QString(getenv("OPIEDIR")).append(name);
    return path;
}
