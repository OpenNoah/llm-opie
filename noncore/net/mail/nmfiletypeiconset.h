/*
 * NMFileTypeIconSet -- pixmap cache for the file list, one object for the process (the same
 * class as in rmanager). icon() maps a type name (LOCAL, SD_CARD, FOLDER, UPDIRECT or a file
 * extension) to its pixmap through the group FileTypeIcon of qpe.conf.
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
