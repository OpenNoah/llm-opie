/*
 * NMFileRename -- the "Rename" dialog (rmanager): one line edit, OK button, caption "Rename",
 * prompt "Input:" painted at (18,26). Base NMQDialog (library/nmqdialog.h).
 *
 * Layout from the vendor code: m_pLineEdit at +0xdc, m_pOkButton at +0xec. The words at
 * +0xe0..+0xe8 are not used by the vendor constructor (the 2008 SDK header lists more
 * members there; the vendor binary decides), kept as placeholders so the offsets match.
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
    QLineEdit * m_pLineEdit;
    void *      m_reserved[3];
    QPushButton * m_pOkButton;
};

#endif /* NMFILERENAME_H */
