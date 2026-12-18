/*
 * NMPopupDialog -- popup dialog of the NoMobile UI (libnm.so.1).
 *
 * Reconstructed from the vendor binary. A QDialog (moc: signal preClose) with the same
 * key-state flag byte as NMDialog at +0xa8. Its title and header hooks are empty in this
 * build; setTitle does a redraw when the title is not empty.
 *
 * RE open item: bodyRect's final branch (isActiveWindow and the moveTopLeft) is not fully
 * recovered; see nmpopupdialog.cpp.
 */
#ifndef NM_POPUP_DIALOG_H
#define NM_POPUP_DIALOG_H

#include <qdialog.h>
#include <qstring.h>

class NMPopupDialog : public QDialog
{
    Q_OBJECT
public:
    NMPopupDialog( QWidget *parent, const char *name, bool modal, uint f );
    ~NMPopupDialog();

    void initHeader();
    virtual void resetStyle();
    void setTitle( const QString & );
    void title();

signals:
    void preClose();

protected:
    void resizeEvent( QResizeEvent * );
    void paintEvent( QPaintEvent * );
    void keyPressEvent( QKeyEvent * );
    void keyReleaseEvent( QKeyEvent * );
    QRect bodyRect();

private:
    void init();

    bool *m_flag;      // +0xa8 (key press seen; read with lbu in the vendor)
};

#endif // NM_POPUP_DIALOG_H
