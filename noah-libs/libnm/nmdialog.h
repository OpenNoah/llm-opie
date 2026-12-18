/*
 * NMDialog -- base dialog of the NoMobile UI (libnm.so.1).
 *
 * Reconstructed from the vendor binary. A modal QDialog with a one-byte key-state flag at
 * +0xa8 (set on key press, cleared on key release, which then drops the key event's 0x100
 * modifier bit). The title methods are empty in this class (subclasses override them).
 *
 * keyPressEvent: the vendor dispatches 0x1000..0x1030 through a gp-relative jump table; the
 * table is decoded in nmdialog.cpp (Escape, Backspace, F1 ignored; Up/Down send Tab).
 */
#ifndef NM_DIALOG_H
#define NM_DIALOG_H

#include <qdialog.h>
#include <qstring.h>

class NMDialog : public QDialog
{
    Q_OBJECT
public:
    NMDialog( QString &title, QWidget *parent, const char *name, uint f );
    NMDialog( QWidget *parent, const char *name, uint f );
    ~NMDialog();

    void setTitle( const QString & );
    void setTitle( QString & );
    void setTitle( const char * );
    void title();
    void setGeometry( int, int, int, int );

protected:
    void keyPressEvent( QKeyEvent * );
    void keyReleaseEvent( QKeyEvent * );
    void resetStyle();
    QRect bodyRect();

private:
    void init();

    bool *m_flag;      // +0xa8 (key press seen; read with lbu in the vendor)
};

#endif // NM_DIALOG_H
