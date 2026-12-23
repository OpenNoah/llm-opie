#ifndef NK2CONFIG_H
#define NK2CONFIG_H

#include <qpe/config.h>
#include <qstring.h>
#include <qstringlist.h>

/* ---- NK2Config, vendor TU 0x446140..0x44db10 (nk2config.cpp) — the
 * VLE config-file class (VLPkgBrowser's +244 member and
 * loadPkgFromConfig's tool). Exported vendor map: C1 @0x4463e4 (284 B),
 * D1 @0x4469f8 (148 B), removeGroup @0x446140 (112 B), createDir
 * @0x446500 (712 B), write @0x4467c8 (560 B), initGroup @0x446b20
 * (1716 B), load @0x4471d4 (1556 B), groupIsEmpty @0x4499cc (2800 B);
 * the unexported members are listed below. Not a QObject (no
 * staticMetaObject export). */
class NK2Config : public Config
{
public:
    NK2Config();
        /* vendor @0x4463e4 (284 B): Config(this, QString(""),
         * Domain(0) = File) via the [0x644B68] stub → Config::Config
         * (verified) + further init PENDING. NK2Config : Config —
         * NON-polymorphic (no _ZTV9NK2Config in the vendor's symtab;
         * Config has no virtuals); addOnePackage calls the inherited
         * Config::writeEntry on the +244 member. */
    ~NK2Config();
    void load(const QString& path);   /* void: tails initGroup */
        /* @0x4471d4 (1556 B) — CALL-FLOW-LEVEL (8w): groups.clear()
         * + filename = path (the PROTECTED Config member) +
         * Config::read() (libqpe — the missing-file path returns
         * silently). The cpp documents the inlined QMap cluster. */
    void write(const QString& name);
        /* @0x4467c8 (560 B) — INSTRUCTION-LEVEL (round 8g):
         *   if (name.len() != 0)  filename = name;
         *                          (@0x4467f0-0x446800 the len check
         *                           — [arg] = d, [d+12] = len;
         *                           @0x446958-0x44696c operator= on
         *                           this+8 = Config::filename)
         *   i = filename.findRev(QString::fromLatin1("/", -1), -1, TRUE)
         *                          (@0x446820 fromLatin1 — "/"
         *                           @0x5d23b4; @0x44683c findRev
         *                           (str, from = -1, before = 1))
         *   if (i > 0) createDir(filename.left(i));
         *                          (@0x4468a0 left(uint); @0x4468b8
         *                           createDir — [0x645DC8] = 0x446500)
         *   Config::write(filename); (@0x446914 — the [0x6457B8] stub
         *                           → libqpe Config::write(QString
         *                           const& = fn) — QUALIFIED: NK2Config
         *                           ::write shadows the non-virtual
         *                           Config::write)
         *   system("sync");         (@0x446930 — "sync" @0x5ccd90 —
         *                           flush the FS on the device) */
    void removeGroup(const QString& name);
        /* @0x446140 (112 B) — INSTRUCTION-LEVEL (8z): the empty-name
         * tail → Config::removeGroup(); else the 1-arg + changed =
         * TRUE (the PROTECTED Config member). */
    void initGroup();
        /* @0x446b20 (1716 B) — FULLY DECODED (8bd): the load's
         * post-read group-cursor setup — groups.isEmpty() →
         * setGroup("DefaultGroup"); else setGroup(groups.begin().
         * key()) (the count≥2 cluster = the inlined QMap::detach —
         * the cpp documents the full decode). */
    int createDir(const QString& path);
        /* @0x446500 (712 B) — INSTRUCTION-LEVEL (8x): the recursive
         * mkdir -p (exists → 1; recurse on the parent; mkdir(path,
         * TRUE)). The write() call site ignores the return. */
    bool groupIsEmpty(const QString& group);

    /* The members below have no dynamic symbols in VLE; their names
     * come from libdms.so, libcas.so and VLC, which export the same
     * class (VLC's copy has the same function sizes as VLE's). Nothing
     * in VLE calls them, but their three groups.clear() calls are why
     * the vendor emits QMap<QString,ConfigGroup>::clear() out of line. */
    NK2Config(const QString& file);
        /* C1/C2 @0x4477e8/0x447878 (144 B each): Config(file, File)
         * + initGroup(). */
    void removeDefaultGroup();
        /* @0x4462cc (280 B): removeGroup("DefaultGroup"). */
    void reload();
        /* @0x447908 (1496 B): load() without the write-back or the
         * file name: clear, reset git, read, initGroup. */
    QStringList readGroupKeys(const QString& group);
        /* @0x447ee0 (6892 B): the keys of a group (the current one for
         * an empty name), or an empty list. */
    void setGroup(const QString& gname);
        /* @0x44a4bc (648 B): drops an empty "DefaultGroup" when
         * switching to another group, then Config::setGroup. It hides
         * Config::setGroup, so initGroup calls Config::setGroup
         * explicitly (the vendor's initGroup calls Config::setGroup). */
    void removeAllGroup();
        /* @0x44a744 (1388 B): clear, reset git, mark changed. */
        /* @0x4499cc (2800 B) — CALL-FLOW-LEVEL (8eW/§38eg): the group-
         * emptiness query — the empty-name path returns TRUE (the
         * len@+12 check @0x449a10 → 0x449e10 `li v0,1`); the main body
         * = the groups-map lookup + the ConfigGroup (QMap<QString,
         * QString>) emptiness check — the 2800 B = the inlined
         * QString/QMap COW-detach machinery (deleteSelf ×9,
         * makeSharedNull ×6, operator< ×2 — the find ordering). */
};

#endif /* NK2CONFIG_H */
