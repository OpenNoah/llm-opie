/*
 * NMDirectoryCreate -- the "New folder" dialog (rmanager): one line edit, OK button, caption
 * "NewFolder", background pics/np1000/systemsettings/create_bg.png. Base NMQDialog.
 *
 * Layout from the vendor code: m_pLineEdit +0xdc, m_pOkButton +0xec, current directory
 * QString +0xf4.  These are the VENDOR's offsets only: our compiled layout places the
 * members 8 bytes LOWER (vendor m_pLineEdit +0xdc, ours +0xd4 — audit S5, cosmetic,
 * not an ABI issue).
 */
#ifndef NMDIRECTORYCREATE_H
#define NMDIRECTORYCREATE_H

#include <qpainter.h>
#include <qpushbutton.h>
#include <qlineedit.h>
#include "nmqdialog.h"

class NMDirectoryCreate : public NMQDialog
{
    Q_OBJECT

public:
    NMDirectoryCreate( QWidget * parent = 0, const char * name = 0, bool modal = FALSE, WFlags f = 0 );
    ~NMDirectoryCreate();

    virtual void setText( const QString & );
    void setCurrentDir( QString dir );
    QString text() const;

protected:
    void closeEvent( QCloseEvent * );
    void paintEvent( QPaintEvent * );

public slots:
    // vendor metaobject: procOK is a PUBLIC slot (access 2, 0x43f81c)
    void procOK();

signals:
    void lostFocus();

private:
    // Vendor layout: two words before m_pLineEdit (it is at +220, after
    // NMQDialog's 212 bytes). No vendor function of this class uses them.
    void *      m_vendorUnused[2];
    QLineEdit *   m_pLineEdit;
    void *        m_reserved[3];
    QPushButton * m_pOkButton;
    void *        m_reserved2;
    QString       m_currentDir;
};

#endif /* NMDIRECTORYCREATE_H */
