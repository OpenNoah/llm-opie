/*
 * NMMessageDialog -- message box of the NoMobile UI (libnm.so.1).
 *
 * Rewritten 2026-12-18 from the vendor disassembly; see nmmessagedialog.cpp. A QDialog
 * (WStyle_Customize) whose widgets are all created lazily by the setters: the text label,
 * the icon and image labels, up to three NMMsgButton buttons. adjustForm lays them out on
 * the msgdlg_bg* skins. Return-key/F1 press the first button, Escape/Backspace/F8 the last.
 * The private block at +168 is in nmmessagedialog_p.h. sizeof = 184 (the vendor's
 * operator new in the static helpers).
 */
#ifndef NM_MESSAGE_DIALOG_H
#define NM_MESSAGE_DIALOG_H

#include <qdialog.h>
#include <qstring.h>
#include <qpixmap.h>
#include <qfont.h>
#include <qlist.h>
#include <qvaluelist.h>

class NMMsgButton;
struct NMMessageDialogPrivate;
class NMLabel;
class QLabel;
class QTimer;
class QObject;

class NMMessageDialog : public QDialog
{
    Q_OBJECT
public:
    // Icon values as the static helpers pass them (information 1, confirm 2, warning 3);
    // setIcon itself is empty in the vendor.
    enum Icon { IconNone = 0, IconInformation, IconQuestion, IconWarning };
    enum Button { ButtonNone = -1, Button0 = 0, Button1, Button2 };

    NMMessageDialog( QWidget *parent, bool modal, const char *name, uint f );
    ~NMMessageDialog();

    void setAutoDelete( bool );
    void setIcon( Icon );
    void setAccept();
    void setReject();
    void setTimer( int );
    int exec();
    void setText( const QString & );
    void setInformationText( const QString & );
    void setConfirmText( const QString & );
    void resize( int, int );
    void setImage( const QPixmap & );
    void setImage( const QString & );
    void setIconImage( const QPixmap & );
    void setIconImage( const QString & );
    void addButtons( const QString &, const QString & );
    void addOKKey( int );
    void addCancelKey( int );

    // The vendor's information(caption, ...) overloads return nothing (the first tail-calls
    // the dialog's deleting destructor, the second drops the result), hence void.
    static void information( const QString &caption, QWidget *parent, const QString &text,
                             int timeout, int, int );
    static void information( QWidget *parent, const QString &text, int timeout, int, int );
    static int information( QWidget *parent, const QString &text, const QString &b0,
                            const QString &b1, const QString &b2 );
    static int warning( QWidget *parent, const QString &text, const QString &b0,
                        const QString &b1, const QString &b2 );
    static int confirm( const QString &caption, QWidget *parent, const QString &text,
                        const QString &b0, const QString &b1, const QList<int> *ok,
                        const QList<int> *cancel, int timeout, int, int );
    static int confirm( QWidget *parent, const QString &text, const QString &b0,
                        const QString &b1, const QList<int> *ok, const QList<int> *cancel,
                        int timeout, int, int );

    static QString adjustString( const QString &, QFont, int width, int height );
    QString adjustString( const QString &, QFont );
    void setButton( Button, const QString &, const QObject *, const char * );

public slots:
    // Vendor moc table (staticMetaObject 0x38e..): 10 slots in this order, show/close
    // public, the rest protected.
    void show();
    void close();

protected slots:
    void procTimeout();
    void procAutoDelete();
    void procAppDeactive();
    void procAppActive();
    void procButton0Clicked();
    void procButton1Clicked();
    void procButton2Clicked();
    void procButtonEvent( NMMessageDialog::Button );

protected:
    void keyPressEvent( QKeyEvent * );
    void keyReleaseEvent( QKeyEvent * );
    bool eventFilter( QObject *, QEvent * );

private:
    virtual void adjustForm();      // vtable +416, right after QDialog's slots

protected:
    NMMessageDialogPrivate *d;      // +168
private:
    QValueList<int> m_okKeys;       // +172 (Key_F1, Key_Return)
    QValueList<int> m_cancelKeys;   // +176 (Key_Escape, Key_Backspace, Key_F8)
    bool m_keyHandled;              // +180 set by an accepted key press, cleared on release
};

#endif // NM_MESSAGE_DIALOG_H
