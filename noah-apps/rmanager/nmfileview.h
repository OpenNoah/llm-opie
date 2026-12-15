/*
 * NMFileView -- the file list of the file manager (rmanager). Base QListView.
 *
 * Layout from the vendor code: showHidden/showSymlinks/showThumbnails bytes at +0xf1..+0xf3,
 * menuKeepsOpen byte at +0xf4, name filter QString at +0xf8, dnotify fd at +0xcc, current
 * directory QString at +0xd0, directory history QStringList at +0xd4, clipboard QStringList at
 * +0xd8, rename dialog (NMFileRename*) at +0xdc, item being renamed (NMFileItem*) at +0xe0,
 * paste mode int at +0x100. Other words are placeholders (RE).
 * Constructor: (dir, parent, name, hidden, symlinks, thumbnails); the directory is listed by
 * generateDir(dir).
 */
#ifndef NMFILEVIEW_H
#define NMFILEVIEW_H

#include <qlistview.h>
#include <qstring.h>
#include <qstringlist.h>
#include "nmtreattype.h"

class NMFileRename;
class NMFileItem;

class NMFileView : public QListView
{
    Q_OBJECT

public:
    NMFileView( const QString & dir, QWidget * parent = 0, const char * name = 0,
                bool hidden = FALSE, bool symlinks = FALSE, bool thumbnails = FALSE );
    ~NMFileView();

    void setDir( const QString & dir );
    QString cd() const { return m_currentDir; }
    QStringList history() const { return m_dirHistory; }

    void setShowHidden( bool hidden );
    void setShowSymlinks( bool symlinks );
    void setShowThumbnails( bool thumbnails );
    bool getShowThumbnails() const { return m_showThumbnails; }
    void setMenuKeepsOpen( bool keepOpen );
    void setNameFilter( const QString & nameFilter );
    QString nameFilter() const;

public slots:
    void updateDir();
    void parentDir();
    void lastDir();
    void toRootDir();
    void rename();
    void copy();
    void paste();
    void del();
    void cut();
    void newFolder();
    void viewAsText();
    void chPerm();
    void selectAll();
    void deselectAll();
    void search();

protected:
    void generateDir( const QString & dir );
    void resizeEvent( QResizeEvent * e );
    void contentsMousePressEvent( QMouseEvent * e );
    void contentsMouseReleaseEvent( QMouseEvent * e );
    void keyReleaseEvent( QKeyEvent * e );

protected slots:
    void itemClicked( QListViewItem * i );
    void itemDblClicked( QListViewItem * i );
    void showFileMenu();
    void cancelMenuTimer();
    void addToDocuments();
    void run();
    void endRenaming();
    void endCreating();
    void currentItemChanged();
    void textViewActivated( QWidget * w );
    void textViewDeactivated();
    void treatFileChanged( E_TreatType, QString );
    void entrySearchDir( QString );

signals:
    void dirChanged();
    void NMSelectionChanged( bool );
    void endPasting();
    void endDeleting();

private:
    void copyFile( const QString & dest, const QString & src );

    int            m_fd;              // +0xcc
    QString        m_currentDir;      // +0xd0
    QStringList    m_dirHistory;      // +0xd4
    QStringList    m_flist;           // +0xd8
    NMFileRename * m_pRename;         // +0xdc
    NMFileItem *   m_itemToRename;    // +0xe0
    bool           m_showHidden;      // +0xf1
    bool           m_showSymlinks;    // +0xf2
    bool           m_showThumbnails;  // +0xf3
    bool           m_menuKeepsOpen;   // +0xf4
    QString        m_NameFilter;      // +0xf8
    int            m_pasteMode;       // +0x100 (1 = cut, 2 = copy)
};

#endif /* NMFILEVIEW_H */
