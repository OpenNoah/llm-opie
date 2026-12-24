#include "qembed.h"

#include <stdlib.h>

QImage qembed_findImage_utility(const char* name)
{
    QString path = getenv("OPIEDIR");
    if (path.right(1) != "/")
        path += QString("/");
    path = path + "pics/np1000/artist/images/";
    path = path + name + ".png";
    return QImage(path);
}
