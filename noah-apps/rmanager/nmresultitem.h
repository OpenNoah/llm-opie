/*
 * NMResultItem -- one row of the search-result list (rmanager).
 *
 * Layout: QListViewItem base 0x00..0x23, fileInfo (QFileInfo) at +0x24, as NMFileItem.
 */
#ifndef NMRESULTITEM_H
#define NMRESULTITEM_H

#include <qlistview.h>
#include <qfileinfo.h>
#include <qpixmap.h>

class NMResultItem : public QListViewItem
{
public:
    NMResultItem( QListView * parent, const QFileInfo & fi );

    QString key( int column, bool ascending = TRUE ) const;
    QString getFilePath() { return fileInfo.filePath(); }
    bool    isDir() { return fileInfo.isDir(); }
    bool    isExecutable() { return fileInfo.isExecutable(); }
    QString getFileType();
    QString sizeString( unsigned int size );
    int     launch();
    // dead vendor code (same as NMFileItem's; nothing calls them)
    unsigned int getFileSize();
    QString getFileDate();
    bool    isLib();
    bool    rename( const QString & name );

private:
    int     privateLaunch();
    QPixmap drawThumbnail( const QFileInfo & file );   // dead vendor code

    QFileInfo fileInfo;
};

#endif /* NMRESULTITEM_H */
