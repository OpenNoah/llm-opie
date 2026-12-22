/*
 * NMFileView -- the file list of the file manager (rmanager). Base QListView.
 *
 * Reconstructed from the vendor binary. Audit 2026-12-15 (S1 + the NMFileView
 * findings): the slot/signal tables now match the vendor's staticMetaObject
 * (extracted from the vendor binary: 22 slots + 7 signals in the order below).
 * The vendor's NMFileView has NO viewAsText/showFileMenu/cancelMenuTimer (they
 * were ours; the context menu does not exist on the vendor's NMFileView -- its
 * mouse handlers are 28-byte base forwards) and toRootDir/textViewActivated/
 * textViewDeactivated are signals (moc emitters at 0x43d780/0x43e734/0x43d700),
 * never connected anywhere in the vendor.
 *
 * Vendor member offsets (audit rmanager.md): +0xc4..+0xca enable bytes
 * (196 search, 197 delete, 198 paste-available, 199 cut, 200 copy, 201 rename,
 * 202 new-folder; NMFileBrowser::ButtonClicked gates on them), +0xcc dnotify fd,
 * +0xd0 currentDir, +0xd4 history, +0xd8 list, +0xdc rename dialog, +0xe0 mkdir
 * dialog, +0xe4 search dialog, +0xe8 item being renamed, +0xec last clicked item,
 * +0xf0 saved isSelected, +0xf1..+0xf3 show flags, +0xf4 menuKeepsOpen, +0xf8
 * nameFilter, +0xfc clipboard path (single QString), +0x100 paste mode, +0x104
 * selection state. Our compiled layout differs (S5, cosmetic); the offsets are
 * the vendor's.
 */
#ifndef NMFILEVIEW_H
#define NMFILEVIEW_H

#include <qlistview.h>
#include <qstring.h>
#include <qstringlist.h>
#include "nmtreattype.h"

class NMFileRename;
class NMFileItem;
class NMDirectoryCreate;
class NMFileSearch;

class NMFileView : public QListView
{
    Q_OBJECT
public:
    NMFileView( const QString & dir, QWidget * parent = 0, const char * name = 0,
                bool hidden = FALSE, bool symlinks = FALSE, bool thumbnails = FALSE );

    void setDir( const QString & dir );
    QString cd() const { return m_currentDir; }
    QStringList history() const { return m_dirHistory; }
    // RE 2026-12-15 (fix pass round 6): the vendor's NMFileBrowser::eventFilter
    // calls fileView->generateDir(cd() + "/..") directly (0x419f50), so this
    // cannot be protected in the vendor's source -- it is public there (or
    // NMFileBrowser is a friend; the binary cannot tell the two apart, public
    // chosen).  It is NOT a slot (the vendor's 22-entry slot table has no
    // generateDir name string), so the access change has no moc effect.
    void generateDir( const QString & dir );

    void setShowHidden( bool hidden );
    void setShowSymlinks( bool symlinks );
    void setShowThumbnails( bool thumbnails );
    bool getShowThumbnails() const { return m_showThumbnails; }
    void setMenuKeepsOpen( bool keepOpen );
    void setNameFilter( const QString & nameFilter );
    QString nameFilter() const;

    // The enable bytes gate NMFileBrowser::ButtonClicked (vendor +0xc4..+0xca).
    // The vendor reads them from ButtonClicked; inline accessors here (the
    // vendor exports no accessor symbols).
    unsigned char enSearch()    const { return m_enSearch; }
    unsigned char enDelete()    const { return m_enDelete; }
    unsigned char enPaste()     const { return m_enPaste; }
    unsigned char enCut()       const { return m_enCut; }
    unsigned char enCopy()      const { return m_enCopy; }
    unsigned char enRename()    const { return m_enRename; }
    unsigned char enNewFolder() const { return m_enNewFolder; }

public slots:
    // Vendor slot-table order (audit S1): updateDir, parentDir, lastDir, search,
    // rename, copy, paste, del, cut, newFolder, chPerm, selectAll, deselectAll,
    // then the protected group below.
    void updateDir();
    void parentDir();
    void lastDir();
    void search();
    void rename();
    void copy();
    void paste();
    void del();
    void cut();
    void newFolder();
    void chPerm();
    void selectAll();
    void deselectAll();

protected:
    void resizeEvent( QResizeEvent * e );
    void contentsMousePressEvent( QMouseEvent * e );
    void contentsMouseReleaseEvent( QMouseEvent * e );
    void keyReleaseEvent( QKeyEvent * e );

protected slots:
    // Vendor order continues: itemClicked, itemDblClicked, addToDocuments, run,
    // endRenaming, endCreating, entrySearchDir, treatFileChanged,
    // currentItemChanged.
    void itemClicked( QListViewItem * i );
    void itemDblClicked( QListViewItem * i );
    void addToDocuments();
    void run();
    void endRenaming();
    void endCreating();
    void entrySearchDir( QString );
    void treatFileChanged( E_TreatType, QString );
    void currentItemChanged();

signals:
    // Vendor signal-table order: toRootDir, endPasting, endDeleting, dirChanged,
    // textViewActivated, textViewDeactivated, NMSelectionChanged.
    void toRootDir();
    void endPasting();
    void endDeleting();
    void dirChanged();
    void textViewActivated( QWidget * w );
    void textViewDeactivated();
    void NMSelectionChanged( bool );

private:
#ifdef NOAH_HOST_ROOTFS
public:
    bool noahDialogOpen() const;
private:
#endif
    bool copyFile( const QString & dest, const QString & src );   // dead vendor code
    // The enable bytes come first, as in the vendor (2026-12-18: they were
    // declared last, which moved every other member 8 bytes down).
    unsigned char  m_enSearch;        // vendor +0xc4 (196)
    unsigned char  m_enDelete;        // vendor +0xc5 (197)
    unsigned char  m_enPaste;         // vendor +0xc6 (198)
    unsigned char  m_enCut;           // vendor +0xc7 (199)
    unsigned char  m_enCopy;          // vendor +0xc8 (200)
    unsigned char  m_enRename;        // vendor +0xc9 (201)
    unsigned char  m_enNewFolder;     // vendor +0xca (202)
    int            m_fd;              // vendor +0xcc
    QString        m_currentDir;      // vendor +0xd0
    QStringList    m_dirHistory;      // vendor +0xd4
    QStringList    m_flist;           // vendor +0xd8 (cut()/copy() clear it; nothing fills or reads it)
    NMFileRename * m_pRename;         // vendor +0xdc (cached rename dialog)
    NMDirectoryCreate * m_pMkdir;     // vendor +0xe0 (cached new-folder dialog)
    NMFileSearch * m_pSearch;         // vendor +0xe4 (cached search dialog)
    NMFileItem *   m_itemToRename;    // vendor +0xe8
    QListViewItem *m_pLastClicked;    // vendor +0xec (itemClicked second-tap state)
    bool           m_savedSelected;   // vendor +0xf0 (isSelected saved by rename())
    bool           m_showHidden;      // vendor +0xf1
    bool           m_showSymlinks;    // vendor +0xf2
    bool           m_showThumbnails;  // vendor +0xf3
    bool           m_menuKeepsOpen;   // vendor +0xf4
    QString        m_NameFilter;      // vendor +0xf8
    QString        m_clipPath;        // vendor +0xfc (clipboard: ONE path, set by cut/copy)
    int            m_pasteMode;       // vendor +0x100 (0 none, 1 cut, 2 copy)
    int            m_selState;        // vendor +0x104 (0 ".." selected, 1 at /mnt, 2 file, 3 none)
};

#endif /* NMFILEVIEW_H */
