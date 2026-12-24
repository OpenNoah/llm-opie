#include <qtextcodec.h>
#include <string.h>
#include "nm_map.h"

#ifndef __mips__
#define strcpy(buf, text) qstrncpy(buf, text, sizeof(buf))              // Vendor bug: long names
#endif

QMap<int, QString> *NM_Map::pmap = 0;

QString NM_Map::findflash(int id)
{
    if (pmap)
        return pmap->find(id).data();
#ifndef __mips__                        // Vendor bug: nothing returned
    return QString::null;
#endif
}

bool NM_Map::findflashbydata(QString &path)
{
    char name[256] = {0};
    char other[256] = {0};
    memset(name, 0, 256);
    memset(other, 0, 256);
    strcpy(name, QTextCodec::codecForName("gbk")->fromUnicode(path));
    if (pmap) {
        QMap<int, QString>::Iterator it;
        for (it = pmap->begin(); it != pmap->end(); ++it) {
            strcpy(other, QTextCodec::codecForName("gbk")->fromUnicode(it.data()));
            if (!strcmp(other, name))
                return true;
            memset(other, 0, 256);
        }
    }
    return false;
}

NM_Map::~NM_Map()
{
    if (pmap) {
        delete pmap;
        pmap = 0;
    }
}

void NM_Map::createMap()
{
    if (!pmap)
        pmap = new QMap<int, QString>;
}

// not called, the name is ours
int NM_Map::count()
{
    if (pmap)
        return pmap->count();
    return 0;
}

QMap<int, QString> *NM_Map::getMap()
{
    return pmap;
}

NM_Map::NM_Map()
{
    pmap = 0;
}
