/*
 * NMFileSearch -- the "Search" dialog (rmanager): one line edit, OK button, caption "Search",
 * background pics/np1000/systemsettings/search_bg.png, prompt "Input:" at (18,26).
 *
 * Layout from the vendor code: m_pLineEdit +0xdc, m_pResult (NMSearchResult*) +0xe0,
 * m_pOkButton +0xf0, search directory QString +0xf8, found flag +0xfc. The other words are
 * unused placeholders kept so that the offsets match the vendor.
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
    void setSearchDir( QString dir );
    void search( QString keyword );
    QString searchDir() const { return m_searchDir; }

protected:
    void closeEvent( QCloseEvent * );
    void paintEvent( QPaintEvent * );

private slots:
    void showResult();

signals:
    void lostFocus();
    void entryDir( QString );
    void fileChanged( E_TreatType, QString );

private:
    QLineEdit *      m_pLineEdit;
    NMSearchResult * m_pResult;
    void *           m_reserved[3];
    QPushButton *    m_pOkButton;
    void *           m_reserved2;
    QString          m_searchDir;
    bool             m_found;
};

#endif /* NMFILESEARCH_H */
