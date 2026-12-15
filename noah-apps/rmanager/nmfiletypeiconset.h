/*
 * NMFileTypeIconSet -- process-wide pixmap cache for the file list (rmanager).
 *
 * Singleton: Instance() creates the set on first use (the vendor keeps it in the file-scope
 * pointer NMFileTypeIconSet::iconSet). It is a QCache<QPixmap> with autoDelete on. icon()
 * maps a type name (LOCAL, SD_CARD, FOLDER, UPDIRECT, or a file extension) to its pixmap,
 * through the qpe config group FileTypeIcon, falling back to the UNKNOWN icon.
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
