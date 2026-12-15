/*
 * NMDialog -- base dialog of the NoMobile UI (libnm.so.1).
 *
 * Reconstructed from the vendor binary. A modal QDialog with a one-byte key-state flag at
 * +0xa8 (set on key press, cleared on key release, which then drops the key event's 0x100
 * modifier bit). The title methods are empty in this class (subclasses override them).
 *
 * RE open item: the vendor's keyPressEvent dispatches the key codes 0x1000..0x1030 through a
 * jump table that Ghidra does not recover; only the default path is reconstructed here.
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

    virtual void setTitle( const QString & );
    virtual void setTitle( QString & );
    virtual void setTitle( const char * );
    void title();
    void setGeometry( int, int, int, int );

protected:
    void keyPressEvent( QKeyEvent * );
    void keyReleaseEvent( QKeyEvent * );
    void resetStyle();
    QRect bodyRect();

private:
    void init();

    char *m_flag;      // +0xa8
};

#endif // NM_DIALOG_H
