#include "nm_map.h"

QMap<int, QString> *NM_Map::pmap = 0;

QString &NM_Map::nextImage(QString *key, bool circle)
{
#ifdef __mips__
    QString *path;                      // Vendor bug: not set without a list
#else
    static QString none;
    QString *path = &none;
#endif
    if (circle)
        return nextImage(key);
    if (pmap) {
        QMap<int, QString>::Iterator it = pmap->find(key->toInt());
        ++it;
        *key = QString("%1").arg(it.key());
        path = &it.data();
    }
    return *path;
}

QString &NM_Map::preImage(QString *key, bool circle)
{
#ifdef __mips__
    QString *path;                      // Vendor bug: not set without a list
#else
    static QString none;
    QString *path = &none;
#endif
    if (circle)
        return preImage(key);
    if (pmap) {
        QMap<int, QString>::Iterator it = pmap->find(key->toInt());
        --it;
        *key = QString("%1").arg(it.key());
        path = &it.data();
    }
    return *path;
}

QString &NM_Map::nextImage(QString *key)
{
    if (pmap) {
        QMap<int, QString>::Iterator it = pmap->find(key->toInt());
        ++it;
        if (it == pmap->end())
            it = pmap->begin();
        *key = QString("%1").arg(it.key());
        return it.data();
    }
#ifndef __mips__                        // Vendor bug: nothing returned
    static QString none;
    return none;
#endif
}

QString &NM_Map::preImage(QString *key)
{
    if (pmap) {
        QMap<int, QString>::Iterator it = pmap->find(key->toInt());
        if (it == pmap->begin())
            it = pmap->end();
        --it;
        *key = QString("%1").arg(it.key());
        return it.data();
    }
#ifndef __mips__                        // Vendor bug: nothing returned
    static QString none;
    return none;
#endif
}

bool NM_Map::findImage(QString &path)
{
    if (!pmap)
        return false;
    QMap<int, QString>::Iterator it;
    bool found = false;
    for (it = pmap->begin(); it != pmap->end(); it++)
        if (*it == path) {
            found = true;
            break;
        }
    return found;
}

void NM_Map::createMap()
{
    if (!pmap)
        pmap = new QMap<int, QString>;
}

NM_Map::~NM_Map()
{
}

NM_Map::NM_Map()
{
}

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
