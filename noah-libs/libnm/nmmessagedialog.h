/*
 * NMMessageDialog -- message box of the NoMobile UI (libnm.so.1).
 *
 * Reconstructed from the vendor binary's export list and moc. A QDialog with an icon, a
 * text (and optional information/confirm texts), up to three NMMsgButton buttons, optional
 * OK and cancel key lists, an auto-delete flag and a timeout. The static helpers
 * (information, warning, confirm) run the dialog and return the button result.
 *
 * RE open items: the enum values (Icon, Button) and the layout bodies (adjustForm,
 * adjustString, setButton, keyPressEvent) are approximate; see nmmessagedialog.cpp.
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
class NMLabel;
class QLabel;
class QTimer;
class QObject;

class NMMessageDialog : public QDialog
{
    Q_OBJECT
public:
    enum Icon { IconNone = 0, IconInformation, IconWarning, IconCritical, IconQuestion };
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
    void show();
    void close();
    void resize( int, int );
    void setImage( const QPixmap & );
    void setImage( const QString & );
    void setIconImage( const QPixmap & );
    void setIconImage( const QString & );
    void addButtons( const QString &, const QString & );
    void addOKKey( int );
    void addCancelKey( int );

    static int information( QString const &text, QWidget *parent, const QString &b0,
                             int, int, int );
    static int information( QWidget *parent, const QString &text, int, int, int );
    static int information( QWidget *parent, const QString &text, const QString &b0,
                            const QString &b1, const QString &b2 );
    static int warning( QWidget *parent, const QString &text, const QString &b0,
                        const QString &b1, const QString &b2 );
    static int confirm( const QString &text, QWidget *parent, const QString &b0,
                        const QString &b1, const QString &b2, const QList<int> *ok,
                        const QList<int> *cancel, int, int, int );
    static int confirm( QWidget *parent, const QString &text, const QString &b0,
                        const QString &b1, const QList<int> *ok, const QList<int> *cancel,
                        int, int, int );

    QString adjustString( const QString &, QFont, int, int );
    QString adjustString( const QString &, QFont );
    void setButton( Button, const QString &, const QObject *, const char * );

protected:
    void keyPressEvent( QKeyEvent * );
    void keyReleaseEvent( QKeyEvent * );
    bool eventFilter( QObject *, QEvent * );

private slots:
    void procAppActive();
    void procAppDeactive();
    void procAutoDelete();
    void procTimeout();
    void procButton0Clicked();
    void procButton1Clicked();
    void procButton2Clicked();
    void procButtonEvent( Button );

private:
    virtual void adjustForm();

    NMMsgButton *m_buttons[ 3 ];
    QLabel *m_text;
    QLabel *m_info;
    QLabel *m_confirm;
    QLabel *m_icon;
    QTimer *m_timer;
    // Key lists: the vendor stores them as QValueList<int> (refcounted d-pointer at +0xac and
    // +0xb0); the public confirm() takes QList<int> pointers (mangled names).
    QValueList<int> m_okKeys;
    QValueList<int> m_cancelKeys;
    int m_result;
    int m_timeout;
    bool m_present[ 3 ];    // buttons set with text (the vendor's button pointers, count at +0x30)
    bool m_keyHandled;      // the vendor's +0xb4: a key press was handled here
    bool m_autoDelete;
};

#endif // NM_MESSAGE_DIALOG_H
