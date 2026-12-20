/*
 * NMFileItem -- one row of the NMFileView list (rmanager, NP1501 file manager).
 *
 * Reconstructed from the vendor executable rmanager (np1501 bin/rmanager). Layout facts
 * from the disassembly: the QListViewItem base occupies 0x00..0x23 and fileInfo sits at
 * +0x24; the primary vptr (vtable slots 0/1 = deleting and complete destructors, slot 11 =
 * key(int,bool) const) is the one QListViewItem's constructor installs.
 *
 * RE: the SDK header nmfilebrowser.h (2007) declares sizeString(unsigned int); the vendor
 * binary exports sizeString(double). The vendor binary decides.
 */
#ifndef NMFILEITEM_H
#define NMFILEITEM_H

#include <qlistview.h>
#include <qfileinfo.h>
#include <qpixmap.h>

class NMFileItem : public QListViewItem
{
public:
    NMFileItem( QListView * parent, const QFileInfo & fi );

    QString key( int column, bool ascending = TRUE ) const;
    QString getFilePath() { return fileInfo.filePath(); }
    QString getFileName() { return fileInfo.fileName(); }
    QString getFileType();
    unsigned int getFileSize();
    QString getFileDate();
    bool    isDir() { return fileInfo.isDir(); }
    bool    isExecutable() { return fileInfo.isExecutable(); }
    bool    isLib();
    int     launch();
    bool    rename( const QString & name );

private:
    QString sizeString( double size );
    int     privateLaunch();
    QPixmap drawThumbnail( const QFileInfo & file );   // dead vendor code

    QFileInfo fileInfo;
};

#endif /* NMFILEITEM_H */
