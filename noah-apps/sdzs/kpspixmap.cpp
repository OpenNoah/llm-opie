// Pictures of the program (see kpspublic.h).

#include <qstring.h>
#include <stdlib.h>

static QString KPS_PICS_PATH = QString(getenv("OPIEDIR")) + "/pics/np1000/SDZSSearch/";

QString kpsLoadIconSet(const QString &path, const QString &name)
{
    QString file(path);
    file += name;
    if (file.right(4).at(0) != '.')
        file += QString(".png");
    return file;
}

QString kpsLoadIconSet(const QString &name)
{
    return kpsLoadIconSet(KPS_PICS_PATH, name);
}

QString kpsLoadPixmap(const QString &path, const QString &name)
{
    QString file(path);
    file += name;
    if (file.right(4).at(0) != '.')
        file += QString(".png");
    return file;
}

QString kpsLoadPixmap(const QString &name)
{
    return kpsLoadPixmap(KPS_PICS_PATH, name);
}
