#ifndef NK2CONFIG_H
#define NK2CONFIG_H

// NK2Config: the NK2 framework's config file, a libqpe Config that can load, reload
// and write other files (making the directories), list a group's keys and drop the
// "DefaultGroup" placeholder group once a real group is used.

#include <qpe/config.h>
#include <qstringlist.h>

class NK2Config : public Config
{
public:
    NK2Config();
    ~NK2Config();
    void load(const QString &path);
    void write(const QString &name);
    void removeGroup(const QString &name);
    void initGroup();
    int createDir(const QString &path);
    bool groupIsEmpty(const QString &group);

    NK2Config(const QString &file);
    void removeDefaultGroup();
    void reload();
    QStringList readGroupKeys(const QString &group);
    void setGroup(const QString &gname);
    void removeAllGroup();
};

#endif // NK2CONFIG_H
