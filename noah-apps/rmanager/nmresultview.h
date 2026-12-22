/*
 * NMResultView -- the list of search results (rmanager). Base QListView.
 *
 * Layout from the vendor code: m_currentDir QString +0xc8; m_dirHistory QStringList +0xcc;
 * m_flist QStringList +0xd0; m_lastClicked (QListViewItem*) +0xd4; m_showHidden +0xd9,
 * m_showSymlinks +0xda, m_showThumbnails +0xdb, m_menuKeepsOpen +0xdc (bytes);
 * m_nameFilter QString +0xe0.
 * Constructor: (dir, parent, name, hidden, symlinks, thumbnails).
 *
 * RE: the directory-history QStringList manipulation is reconstructed with QStringList
 * operations (the vendor inlines the list copy-on-write code). chPerm and the context-menu
 * branch structure are approximate.
 */
#ifndef NMRESULTVIEW_H
#define NMRESULTVIEW_H

#include <qlistview.h>
#include <qstring.h>
#include <qstringlist.h>
#include "nmtreattype.h"

class NMResultView : public QListView
{
    Q_OBJECT

public:
    NMResultView( const QString & dir, QWidget * parent = 0, const char * name = 0,
                  bool hidden = FALSE, bool symlinks = FALSE, bool thumbnails = FALSE );
    ~NMResultView() {}

    void setDir( const QString & dir );
    void setShowHidden( bool hidden );          // dead vendor code
    void setShowSymlinks( bool symlinks );      // dead vendor code
    void setShowThumbnails( bool thumbnails );  // dead vendor code
    QString cd() const { return m_currentDir; }
    void setMenuKeepsOpen( bool keepOpen );
    QString nameFilter() const;
    void setNameFilter( const QString & nameFilter );

#ifdef NOAH_HOST_ROOTFS
    /* its item is gone (see NMFileView::generateDir) */
    void noahForgetClick() { m_lastClicked = 0; }
#endif

public slots:
    // Vendor slot table (14 entries, staticMetaObject @0x440b08: new_metadata(14),
    // access [2]*8 + [1]*6): the first eight public, the last six protected.
    void updateDir();
    void parentDir();
    void lastDir();
    void copy();
    void del();
    void cut();
    void viewAsText();
    void chPerm();

protected:
    void contentsMousePressEvent( QMouseEvent * e );
    void contentsMouseReleaseEvent( QMouseEvent * e );
    void resizeEvent( QResizeEvent * e );
    void keyReleaseEvent( QKeyEvent * e );

protected slots:
    void itemClicked( QListViewItem * i );
    void itemDblClicked( QListViewItem * i );
    void showFileMenu();
    void cancelMenuTimer();
    void addToDocuments();
    void run();

signals:
    // Vendor signal table (7 entries): clickDirItem, endDeleting, fileChanged,
    // lostFocus, dirChanged, textViewActivated, textViewDeactivated -- ours lacked
    // lostFocus/textViewActivated/textViewDeactivated (audit 2026-12-15 S1).
    void clickDirItem( QString );
    void endDeleting();
    void fileChanged( E_TreatType, QString );
    void lostFocus();
    void dirChanged();
    void textViewActivated( QWidget * w );
    void textViewDeactivated();

private:

    void *         m_vendorUnused;   // +0xc4 (vendor layout; no vendor function uses it)
    QString        m_currentDir;     // +0xc8
    QStringList    m_dirHistory;     // +0xcc
    QStringList    m_flist;          // +0xd0
    QListViewItem * m_lastClicked;   // +0xd4
    char           m_reserved;       // +0xd8 (one byte: the bools follow at +0xd9)
    bool           m_showHidden;     // +0xd9
    bool           m_showSymlinks;   // +0xda
    bool           m_showThumbnails; // +0xdb
    bool           m_menuKeepsOpen;  // +0xdc
    QString        m_nameFilter;     // +0xe0
};

#endif /* NMRESULTVIEW_H */
