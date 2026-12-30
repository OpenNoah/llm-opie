/*
 * NMFileSearch -- the "Search" dialog (rmanager): one line edit, OK button, caption "Search",
 * background pics/np1000/systemsettings/search_bg.png, prompt "Input:" at (18,26).
 *
 * Layout from the vendor code: m_pLineEdit +0xdc, m_pResult (NMSearchResult*) +0xe0,
 * m_pOkButton +0xf0, search directory QString +0xf8, found flag +0xfc.  These are the
 * VENDOR's offsets only: our compiled layout places the members 8 bytes LOWER
 * (vendor m_pLineEdit +0xdc, ours +0xd4 — audit S5, cosmetic, not an ABI issue;
 * NMQDialog has no data members and the bases are the same size in both).
 */
#ifndef NMFILESEARCH_H
#define NMFILESEARCH_H

#include <qlineedit.h>
#include <qpushbutton.h>
#include "nmqdialog.h"
#include "nmtreattype.h"

class NMSearchResult;

class NMFileSearch : public NMQDialog
{
    Q_OBJECT

public:
    NMFileSearch( QWidget * parent = 0, const char * name = 0, bool modal = FALSE, WFlags f = 0 );
    ~NMFileSearch();

    virtual void setText( const QString & );
    void search( QString keyword );
    // Not used (vendor), but not inline there
    QString text() const;
    QString searchDir() const;

public slots:
    // Vendor slot table (2 entries, staticMetaObject @0x43fbc0: new_metaaccess(2),
    // access [2,2]): showResult and setSearchDir, both public slots. setSearchDir was
    // a plain method in ours (audit 2026-12-15 S1).
    void showResult();
    void setSearchDir( QString dir );

protected:
    void closeEvent( QCloseEvent * );
    void paintEvent( QPaintEvent * );

signals:
    void lostFocus();
    void entryDir( QString );
    void fileChanged( E_TreatType, QString );

private:
    // Vendor layout: two words before m_pLineEdit (it is at +220, after
    // NMQDialog's 212 bytes). No vendor function of this class uses them.
    void *      m_vendorUnused[2];
    QLineEdit *      m_pLineEdit;
    NMSearchResult * m_pResult;
    void *           m_reserved[3];
    QPushButton *    m_pOkButton;
    void *           m_reserved2;
    QString          m_searchDir;
    bool             m_found;
};

#endif /* NMFILESEARCH_H */
