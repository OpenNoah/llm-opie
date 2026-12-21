/*
 * nmfiletypeiconset.h -- libnmui's process-wide pixmap cache for file-type icons.
 *
 * Singleton: Instance() creates the set on first use and keeps it in the static
 * NMFileTypeIconSet::iconSet. The object is one QCache<QPixmap> member (32 bytes,
 * operator new(32) in Instance) with autoDelete on; there is no NMFileTypeIconSet vtable.
 * icon() maps a type name (LOCAL, SD_CARD, FOLDER, UPDIRECT, or a file extension) to
 * its pixmap through the qpe config group FileTypeIcon, falling back to UNKNOWN.
 * No vendor header exists for this class; the declarations are taken from the exports
 * (same class as rmanager's copy, notes 15).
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
