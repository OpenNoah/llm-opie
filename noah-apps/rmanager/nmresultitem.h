/*
 * NMResultItem -- one row of the search-result list (rmanager).
 *
 * Layout: QListViewItem base 0x00..0x23, fileInfo (QFileInfo) at +0x24, as NMFileItem.
 */
#ifndef NMRESULTITEM_H
#define NMRESULTITEM_H

#include <qlistview.h>
#include <qfileinfo.h>

class NMResultItem : public QListViewItem
{
public:
    NMResultItem( QListView * parent, const QFileInfo & fi );
    ~NMResultItem();

    QString key( int column, bool ascending = TRUE ) const;
    QString getFilePath() { return fileInfo.filePath(); }
    bool    isDir() { return fileInfo.isDir(); }
    bool    isExecutable() { return fileInfo.isExecutable(); }
    QString getFileType();
    QString sizeString( unsigned int size );
    int     launch();

private:
    int     privateLaunch();

    QFileInfo fileInfo;
};

#endif /* NMRESULTITEM_H */
