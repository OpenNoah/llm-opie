/*
 * NMFileTypeIconSet -- process-wide pixmap cache for the file list (rmanager).
 *
 * Singleton: Instance() creates the set on first use (the vendor keeps it in the file-scope
 * pointer NMFileTypeIconSet::iconSet). It is a QCache<QPixmap> with autoDelete on. icon()
 * maps a type name (LOCAL, SD_CARD, FOLDER, UPDIRECT, or a file extension) to its pixmap,
 * through the qpe config group FileTypeIcon, falling back to the UNKNOWN icon.
 *
 * Layout (2026-12-18): the vendor object is exactly one QCache<QPixmap> (32
 * bytes, new(32) in Instance) held as a MEMBER, not a base class. The vendor
 * ctor builds the cache at +0 and leaves the QCache<QPixmap> vtable in place,
 * there is no NMFileTypeIconSet vtable or deleting destructor, and
 * ~NMFileTypeIconSet is the inline ~QCache (clear + ~QGCache). The earlier
 * reading (round 6: "the vendor compiler shared the base vtable") was wrong;
 * a derived class always gets its own vtable. With the member, our
 * _ZTV17NMFileTypeIconSet and D0 exports are gone.
 */
#ifndef NMFILETYPEICONSET_H
#define NMFILETYPEICONSET_H

#include <qcache.h>
#include <qpixmap.h>
#include <qstring.h>

class NMFileTypeIconSet
{
public:
    NMFileTypeIconSet();
    ~NMFileTypeIconSet();

    static NMFileTypeIconSet * Instance();
    QPixmap icon( QString name );

private:
    QCache<QPixmap> m_cache;            // +0 (the whole object)
    static NMFileTypeIconSet * iconSet;
};

#endif /* NMFILETYPEICONSET_H */
