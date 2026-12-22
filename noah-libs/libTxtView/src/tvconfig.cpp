// TVConfig (see tvconfig.h). Vendor object 6 (0x42bc40..0x430b40).
//
// GCC's inlining of the QMap templates here depends on the whole member set: keep
// every member (also the unreferenced ones) and the bodies as they are.

#include "tvconfig.h"
#include <qdir.h>

bool TVConfig::groupIsEmpty(const QString &group)
{
    if (group.isEmpty())
        return true;
    ConfigGroupMap::Iterator it = groups.find(group);
    if (it == groups.end())
        return true;
    return it.data().isEmpty();
}

void TVConfig::removeGroup(const QString &name)
{
    if (name.isEmpty())
        Config::removeGroup();
    else {
        Config::removeGroup(name);
        changed = TRUE;
    }
}

TVConfig::~TVConfig()
{
    if (changed)
        write(QString::null);
}

TVConfig::TVConfig() : Config(QString(""), Config::File)
{
}

TVConfig::TVConfig(const QString &file) : Config(file, Config::File)
{
    initGroup();
}

void TVConfig::load(const QString &path)
{
    if (changed)
        write(QString::null);
    groups.clear();
    filename = path;
    git = groups.end();
    Config::read();
    initGroup();
}

void TVConfig::removeDefaultGroup()
{
    removeGroup(QString("DefaultGroup"));
}

void TVConfig::initGroup()
{
    if (groups.isEmpty())
        Config::setGroup(QString("DefaultGroup"));
    else {
        QString first = groups.begin().key();
        Config::setGroup(first);
    }
}

void TVConfig::reload()
{
    groups.clear();
    git = groups.end();
    Config::read();
    initGroup();
}

void TVConfig::setGroup(const QString &gname)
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

void TVConfig::removeAllGroup()
{
    groups.clear();
    git = groups.end();
    changed = TRUE;
}

QStringList TVConfig::readGroupKeys(const QString &group)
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

int TVConfig::createDir(const QString &path)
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

void TVConfig::write(const QString &name)
{
    if (!name.isEmpty())
        filename = name;
    int i = filename.findRev("/");
    if (i > 0)
        createDir(filename.left(i));
    Config::write();
}
