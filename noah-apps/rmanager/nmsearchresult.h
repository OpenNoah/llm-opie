/*
 * NMSearchResult -- the search-result window (rmanager): a NMQDialog with a title-bar button
 * interface (cut, copy, delete, rename), a path label, a result list (NMResultView) and a
 * centred status tip. Layout: m_currentDir QString +0xd4, m_pView +0xd8, m_pTip (QLabel) +0x104,
 * button enable flags +0x108 (cut), +0x109 (copy), +0x10a (rename), +0x10b (delete).
 */
#ifndef NMSEARCHRESULT_H
#define NMSEARCHRESULT_H

#include <qstring.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlistview.h>
#include "nmqdialog.h"
#include "nmtreattype.h"

class NMResultView;

class NMSearchResult : public NMQDialog
{
    Q_OBJECT

public:
    NMSearchResult( QWidget * parent = 0, const char * name = 0, bool modal = FALSE, WFlags f = 0 );
    ~NMSearchResult();

    QString GetButtonImageSrc( WindowDecorationInterface::Button, int state ) const;
    void ButtonClicked( WindowDecorationInterface::Button );

    void insertItem( QString & name );
    void selectedFirstItem();

public slots:
    // Vendor slot table (17 entries, staticMetaObject @0x440310: new_metadata(17),
    // access [2,2,2,2,0*13]): changeCaption, procDirItem, showTip and hideTip are
    // public; the other thirteen are private slots. showTip/hideTip were plain
    // methods in ours -- the SLOT(hideTip()) connects then failed at run time
    // ("No such slot", audit 2026-12-15 S1).
    void changeCaption( const QString & );
    void procDirItem( QString );
    void showTip( const QString & tip );
    void hideTip();

protected:
    void closeEvent( QCloseEvent * );

private slots:
    void pcmciaMessage( const QCString &, const QByteArray & );
    void sortName();
    void sortDate();
    void sortSize();
    void sortType();
    void updateSorting();
    void updateShowHidden();
    void updateShowSymlinks();
    void updateShowThumbnails();
    void updateStateLabel();
    void dirSelected( int );
    void cleanUp();
    void accept();

signals:
    // Vendor signal table (3 entries): lostFocus, clickDirItem, fileChanged.
    void lostFocus();
    void clickDirItem( QString );
    void fileChanged( E_TreatType, QString );

private:
    void init( const QString & dir );
    QListViewItem * selectedItem() const;
    // dead vendor code (forwarders to m_pView; nothing calls them)
    QListViewItem * firstChild() const;
    QString nameFilter() const;
    QString cd();
    bool isMultiSelection() const;
    bool isSelected( const QListViewItem * ) const;
    void setNameFilter( const QString & nameFilter );
    void setDir( const QString & dir );

    QString         m_currentDir;     // +0xd4
public:
    // Public because the vendor's NMFileSearch::showResult reads it directly
    // (m_pResult+0xd8) and calls QListView::clear (vtable slot 139) on re-search
    // (0x42bf40); no accessor symbol exists in the vendor. Declaration order
    // (and thus the layout) is unchanged.
    NMResultView *  m_pView;          // +0xd8
private:
    void *          m_reserved0;      // +0xdc (not used by the vendor constructor)
    void *          m_reserved1[2];   // +0xe0, +0xe4
    QVBoxLayout *   m_pVLayout;       // +0xe8
    QHBoxLayout *   m_pHLayout;       // +0xec
    QWidget *       m_pZoneC;         // +0xf0
    void *          m_reserved2;      // +0xf4
    QLabel *        m_pTitle;         // +0xf8
    QLabel *        m_pIcon;          // +0xfc
    void *          m_reserved3;      // +0x100
    QLabel *        m_pTip;           // +0x104
    bool            m_cut;            // +0x108
    bool            m_copy;           // +0x109
    bool            m_rename;         // +0x10a
    bool            m_delete;         // +0x10b
#ifdef NOAH_HOST_RESIZE
protected:
    void resizeEvent( QResizeEvent * e );
#endif
};

#endif /* NMSEARCHRESULT_H */
