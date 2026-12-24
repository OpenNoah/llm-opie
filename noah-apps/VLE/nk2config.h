#ifndef NK2CONFIG_H
#define NK2CONFIG_H

/* NK2Config: libqpe's Config with creation of the file and its directory. */

#include <qstring.h>
#include <qpe/config.h>

class NK2Config : public Config
{
public:
    NK2Config();
    ~NK2Config();
    void load(const QString& path);   /* void: tails initGroup */
    void write(const QString& name);
    void removeGroup(const QString& name);
    void initGroup();
    int createDir(const QString& path);
    bool groupIsEmpty(const QString& group);

    NK2Config(const QString& file);
    void removeDefaultGroup();
    void reload();
    QStringList readGroupKeys(const QString& group);
    void setGroup(const QString& gname);
    void removeAllGroup();
};

#endif /* NK2CONFIG_H */
