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
    ~NMResultView();

    void setDir( const QString & dir );
    QString cd() const { return m_currentDir; }
    void setMenuKeepsOpen( bool keepOpen );
    QString nameFilter() const;
    void setNameFilter( const QString & nameFilter );

public slots:
    void updateDir();
    void parentDir();
    void lastDir();
    void viewAsText();
    void cut();
    void copy();
    void del();
    void chPerm();
    void run();
    void addToDocuments();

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

signals:
    void dirChanged();
    void fileChanged( E_TreatType, QString );
    void clickDirItem( QString );
    void endDeleting();

private:
    int  launch( QListViewItem * item );

    QString        m_currentDir;     // +0xc8
    QStringList    m_dirHistory;     // +0xcc
    QStringList    m_flist;          // +0xd0
    QListViewItem * m_lastClicked;   // +0xd4
    int            m_reserved;       // +0xd8
    bool           m_showHidden;     // +0xd9
    bool           m_showSymlinks;   // +0xda
    bool           m_showThumbnails; // +0xdb
    bool           m_menuKeepsOpen;  // +0xdc
    QString        m_nameFilter;     // +0xe0
};

#endif /* NMRESULTVIEW_H */
