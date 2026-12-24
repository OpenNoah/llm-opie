#ifndef NM_MAP_H
#define NM_MAP_H

#include <qmap.h>
#include <qstring.h>

/* The films of the list: number and path */
class NM_Map
{
public:
    NM_Map();
    ~NM_Map();

    static void createMap();
    static QMap<int, QString> *getMap();
    static int count();
    static QString findflash(int id);
    static bool findflashbydata(QString &path);

private:
    static QMap<int, QString> *pmap;
};

#endif
