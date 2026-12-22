/* nk2config.cpp: Config with directory creation and group tests. */
/* ==================================================================
 * NK2Config, the NK2 config-file class (a libqpe Config subclass;
 * declared in vldeps.h). Vendor TU 0x446140..0x44db10: it follows the
 * NK2InputDialog TU (which ends with its thunks) and ends with its own
 * QMapPrivate<QString,QString>, QMapPrivate<QString,QMap<...> > and
 * QMap<QString,QMap<QString,QString> >::clear instances.
 *
 * GCC's inlining here depends on the whole member set. Only with all
 * the uncalled members present (names from libdms.so/libcas.so/VLC;
 * see vldeps.h) and with readGroupKeys iterating (*g) directly does it
 * keep QMap::clear() out of line and inline QMap::detach() the way the
 * vendor does. With fewer members, or a ConfigGroup copy in
 * readGroupKeys, detach() grows past max-inline-insns-single first.
 * Earlier this code sat at the end of nk2inputdialog.cpp; that matched
 * groupIsEmpty/initGroup but not load.
 * ================================================================== */
#include "vldeps.h"
#include <stdlib.h>   /* system() — NK2Config::write */
#include <qdir.h>     /* QDir — NK2Config::createDir */

NK2Config::NK2Config() : Config(QString(""), Config::File) { }
/* D1 @0x4469f8 (2026-12-18; was empty): unsaved changes are written
 * through NK2Config::write (createDir + Config::write + sync) before
 * ~Config runs. */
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
    /* Ghidra + objdump (2026-12-18): unsaved changes are written first,
     * and git is reset to the (detached) end() before read(); initGroup
     * is the tail call. Ours lacked the write and the git reset, and
     * returned int 0. groups.clear() is the out-of-line
     * QMap<QString,ConfigGroup>::clear() call, as in the vendor (see the
     * note at the top of this file). */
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
        filename = name;                       /* @0x446960 — Config::filename */
    int i = filename.findRev("/");
                                               /* @0x446820/0x44683c */
    if (i > 0)
        createDir(filename.left(i));           /* @0x4468a0/0x4468b8 */
    Config::write();                           /* @0x446914 — qualified; the
                                                  default QString::null keeps
                                                  filename (2026-12-19) */
#ifndef NOAH_NO_SYNC                           /* host builds: no FS flush */
    system("sync");                            /* @0x446930 — FS flush */
#endif
}

int NK2Config::createDir(const QString& path)
{
    /* Ghidra + objdump (2026-12-18): temporary QDirs, and the parent is
     * created only when the last '/' is past position 0. Ours always
     * recursed: a path with no '/' (left(-1) = the whole path) or with
     * only a leading '/' (left(0) = "") recursed forever. */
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
        return true;               /* @0x449e10 — li v0,1 */
    ConfigGroupMap::Iterator it = groups.find(group);
    if (it == groups.end())
        return true;               /* no such group → empty */
    return it.data().isEmpty();
}

/* The uncalled members (see vldeps.h). Checked against the disassembly
 * only; never run. */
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
