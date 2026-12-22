/* nk2config.cpp: Config with directory creation and group tests. */
#include <qapplication.h>
#include "nk2config.h"
#include <stdlib.h>   /* system() — NK2Config::write */
#include <qdir.h>     /* QDir — NK2Config::createDir */

NK2Config::NK2Config() : Config(QString(""), Config::File) { }
NK2Config::~NK2Config()
{
    if (changed)
        write(QString::null);
}
void NK2Config::initGroup()
{
    if (groups.isEmpty())
        Config::setGroup(QString("DefaultGroup"));
    else {
        QString first = groups.begin().key();
        Config::setGroup(first);
    }
}
void NK2Config::removeGroup(const QString& name)
{
    if (name.isEmpty())
        Config::removeGroup();
    else {
        Config::removeGroup(name);
        changed = TRUE;
    }
}

void NK2Config::load(const QString& path)
{
    if (changed)
        write(QString::null);
    groups.clear();
    filename = path;
    git = groups.end();
    Config::read();
    initGroup();
}

void NK2Config::write(const QString& name)
{
    if (!name.isEmpty())
        filename = name;
    int i = filename.findRev("/");
    if (i > 0)
        createDir(filename.left(i));
    Config::write();
#ifndef NOAH_NO_SYNC            /* host builds: no file system flush */
    system("sync");
#endif
}

int NK2Config::createDir(const QString& path)
{
    if (QDir().exists(path, TRUE))
        return 1;
    int i = path.findRev("/");
    if (i > 0) {
        if (!createDir(path.left(i)))
            return 0;
    }
    return QDir().mkdir(path, TRUE);
}

bool NK2Config::groupIsEmpty(const QString& group)
{
    if (group.isEmpty())
        return true;
    ConfigGroupMap::Iterator it = groups.find(group);
    if (it == groups.end())
        return true;               /* no such group → empty */
    return it.data().isEmpty();
}

NK2Config::NK2Config(const QString& file) : Config(file, Config::File)
{
    initGroup();
}

void NK2Config::removeDefaultGroup()
{
    removeGroup(QString("DefaultGroup"));
}

void NK2Config::reload()
{
    groups.clear();
    git = groups.end();
    Config::read();
    initGroup();
}

QStringList NK2Config::readGroupKeys(const QString& group)
{
    ConfigGroupMap::Iterator g = git;
    if (!group.isEmpty())
        g = groups.find(group);
    if (g == groups.end())
        return QStringList();
    QStringList keys;
    for (ConfigGroup::Iterator it = (*g).begin(); it != (*g).end(); ++it)
        keys.append(it.key());
    return keys;
}

void NK2Config::setGroup(const QString& gname)
{
    if (gname != "DefaultGroup") {
        if (hasGroup(QString("DefaultGroup"))) {
            if (groupIsEmpty(QString("DefaultGroup"))) {
                removeGroup(QString("DefaultGroup"));
                changed = TRUE;
            }
        }
    }
    Config::setGroup(gname);
}

void NK2Config::removeAllGroup()
{
    groups.clear();
    git = groups.end();
    changed = TRUE;
}
