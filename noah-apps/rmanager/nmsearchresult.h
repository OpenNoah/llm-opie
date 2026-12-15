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
    void showTip( const QString & tip );
    void hideTip();

public slots:
    void changeCaption( const QString & );
    void dirSelected( int );
    void sortName();
    void sortSize();
    void sortDate();
    void sortType();
    void updateSorting();
    void updateShowHidden();
    void updateShowSymlinks();
    void updateShowThumbnails();
    void pcmciaMessage( const QCString &, const QByteArray & );

protected:
    void closeEvent( QCloseEvent * );

protected slots:
    void procDirItem( QString );
    void cleanUp();
    void updateStateLabel();
    void accept();

signals:
    void clickDirItem( QString );
    void fileChanged( E_TreatType, QString );
    void lostFocus();

private:
    void init( const QString & dir );
    QListViewItem * selectedItem() const;

    QString         m_currentDir;     // +0xd4
    NMResultView *  m_pView;          // +0xd8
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
};

#endif /* NMSEARCHRESULT_H */
