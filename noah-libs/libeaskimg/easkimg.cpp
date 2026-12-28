// Path of a picture of the program noahask

#include <qstring.h>
#include <stdlib.h>
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>

// See ../libqview/qvhost.h
const QString &qvTmp()
{
    static QString s_dir;
    if (s_dir.isNull()) {
        s_dir = noahUnpackBase("/tmp/qview/") + "/";
        noahMakeDirs(s_dir);
    }
    return s_dir;
}
#endif

QString nk2_qembed_findData(const char *name)
{
    return QString(getenv("OPIEDIR")) + "/pics/np1000/noahask/" + name;
}
