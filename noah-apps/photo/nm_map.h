#ifndef NM_MAP_H
#define NM_MAP_H

#include <qmap.h>
#include <qstring.h>

/* The pictures found: number and path */
class NM_Map
{
public:
    NM_Map();
    ~NM_Map();

    static void createMap();
    static QMap<int, QString> *getMap();
    static int count();
    // The key is moved to the next/previous picture, its path is returned.
    static QString &nextImage(QString *key);
    static QString &preImage(QString *key);
    static QString &nextImage(QString *key, bool circle);
    static QString &preImage(QString *key, bool circle);
    static bool findImage(QString &path);

private:
    static QMap<int, QString> *pmap;
};

#endif
