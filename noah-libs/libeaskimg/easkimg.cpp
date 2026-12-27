// Path of a picture of the program noahask

#include <qstring.h>
#include <stdlib.h>

QString nk2_qembed_findData(const char *name)
{
    return QString(getenv("OPIEDIR")) + "/pics/np1000/noahask/" + name;
}
