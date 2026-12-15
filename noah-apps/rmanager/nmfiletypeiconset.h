/*
 * NMFileTypeIconSet -- process-wide pixmap cache for the file list (rmanager).
 *
 * Singleton: Instance() creates the set on first use (the vendor keeps it in the file-scope
 * pointer NMFileTypeIconSet::iconSet). It is a QCache<QPixmap> with autoDelete on. icon()
 * maps a type name (LOCAL, SD_CARD, FOLDER, UPDIRECT, or a file extension) to its pixmap,
 * through the qpe config group FileTypeIcon, falling back to the UNKNOWN icon.
 *
 * RE 2026-12-15 (fix pass round 6) — the _ZTV17NMFileTypeIconSet export is a VERIFIED
 * NON-ISSUE, but not for the audit's suggested reason ("make ~NMFileTypeIconSet()
 * non-virtual" is IMPOSSIBLE: QCollection's dtor is virtual — qcollection.h:65 — and
 * virtuality is inherited, so every dtor in the hierarchy is virtual).  The real
 * difference: the vendor's ctor points the object's vptr at the BASE vtable
 * (_ZTV6QCacheI7QPixmapE+8, its GOT slot 0x486a78 holds 0x4855c8) — the vendor compiler
 * shared the base vtable; ours emits a dedicated one whose only differing entries are
 * NMFileTypeIconSet's D1/D0 (0x4168f4/0x41688c) vs QCache's.  Both D1s are structurally
 * IDENTICAL (80 B: reset vptr to the base vtable, call the base D1, tail-call operator
 * delete) and ~NMFileTypeIconSet()'s body is EMPTY, so destruction through either vtable
 * performs the same clear() + free.  The class is private to the app; no behaviour delta.
 */
#ifndef NMFILETYPEICONSET_H
#define NMFILETYPEICONSET_H

#include <qcache.h>
#include <qpixmap.h>
#include <qstring.h>

class NMFileTypeIconSet : public QCache<QPixmap>
{
public:
    NMFileTypeIconSet();
    ~NMFileTypeIconSet();

    static NMFileTypeIconSet * Instance();
    QPixmap icon( QString name );

private:
    static NMFileTypeIconSet * iconSet;
};

#endif /* NMFILETYPEICONSET_H */
