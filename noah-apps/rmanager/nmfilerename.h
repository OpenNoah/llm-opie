/*
 * NMFileRename -- the "Rename" dialog (rmanager): one line edit, OK button, caption "Rename",
 * prompt "Input:" painted at (18,26). Base NMQDialog (library/nmqdialog.h).
 *
 * Layout from the vendor code: m_pLineEdit at +0xdc, m_pOkButton at +0xec.  These are
 * the VENDOR's offsets only: our compiled layout places the members 8 bytes LOWER
 * (vendor m_pLineEdit +0xdc, ours +0xd4 — audit S5, cosmetic, not an ABI issue).
 */
#ifndef NMFILERENAME_H
#define NMFILERENAME_H

#include <qpainter.h>
#include <qpushbutton.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qlayout.h>
#include "nmqdialog.h"

class NMFileRename : public NMQDialog
{
    Q_OBJECT

public:
    NMFileRename( QWidget * parent = 0, const char * name = 0, bool modal = FALSE, WFlags f = 0 );
    ~NMFileRename();

    virtual void setText( const QString & );
    void selectAll();
    QString text() const;

protected:
    void closeEvent( QCloseEvent * );
    void paintEvent( QPaintEvent * );

signals:
    void lostFocus();

private:
    // Vendor layout: two words before m_pLineEdit (it is at +220, after
    // NMQDialog's 212 bytes). No vendor function of this class uses them.
    void *      m_vendorUnused[2];
    QLineEdit * m_pLineEdit;
    void *      m_reserved[3];
    QPushButton * m_pOkButton;
    // Vendor sizeof is 244 (operator new(244) in NMFileView::rename at
    // 0x41334c); one more word that no vendor function touches.
    void *      m_vendorTail;
};

#endif /* NMFILERENAME_H */
