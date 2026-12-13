/**********************************************************************
 ** NM message dialog — header RECONSTRUCTED from the vendor libnm.so /
 ** libNMCommonWidget.so export tables + qpe import signatures (np1501
 ** bin/qpe RE, 06-opie.md round 27y). The vendor libs are binary-only;
 ** this declares the surface qpe links against (ctor/exec/close/setText/
 ** setIcon/setButton/static information) so the reconstructed NMQ* +
 ** Launcher sources compile + link.
 **
 ** Base class: QDialog (ctor signature mirrors QDialog(parent,modal,name,
 ** flags); exec/close/show/hide/resize + paintEvent/keyPressEvent).
 ** Icon/Button enum VALUES are best-effort placeholders — qpe's only
 ** observed call is the static information(QWidget*,QString,int,int,int)
 ** (3 plain ints, NMQPowerOff); refine the enum values against the real
 ** setIcon/setButton call sites before trusting byte-exactness.
 **********************************************************************/
#ifndef NM_MESSAGE_DIALOG_H
#define NM_MESSAGE_DIALOG_H

#include <qdialog.h>
#include <qstring.h>
#include <qpixmap.h>
#include <qobject.h>
#include <qlist.h>
#include <qfont.h>

class NMMessageDialog : public QDialog
{
    Q_OBJECT
public:
    enum Icon { IconNone = 0, IconInformation, IconWarning, IconCritical,
                IconQuestion };
    enum Button { ButtonNone = -1, Button0 = 0, Button1, Button2 };

    NMMessageDialog( QWidget *parent, bool modal, const char *name,
                     uint flags = 0 );
    NMMessageDialog( QWidget *parent, const char *name, bool modal,
                     uint flags = 0 );
    virtual ~NMMessageDialog();

    // --- qpe-used surface ---
    int  exec();
    void close();
    void setText( const QString &t );
    void setIcon( Icon i );
    void setButton( Button b, const QString &text,
                    const QObject *receiver, const char *slot );

    // static conveniences (qpe: NMQPowerOff calls the int-variant)
    static int information( QWidget *parent, const QString &text,
                            int a, int b, int c );
    static int information( const QString &text, QWidget *parent,
                            int a, int b, int c );
    static int information( QWidget *parent, const QString &text,
                            const QString &b1, const QString &b2,
                            const QString &b3 );
    static int warning( QWidget *parent, const QString &text,
                        const QString &b1, const QString &b2,
                        const QString &b3 );
    static int confirm( QWidget *parent, const QString &text,
                        const QString &b1, const QString &b2,
                        const QString &b3,
                        const QList<int> *okKeys = 0,
                        const QList<int> *cancelKeys = 0,
                        int d1 = 0, int d2 = 0, int d3 = 0 );

    // --- rest of the libnm.so surface (faithfulness) ---
    void addButtons( const QString &b1, const QString &b2 );
    void addCancelKey( int k );
    void addOKKey( int k );
    void setTimer( int ms );
    void setAutoDelete( bool on );
    void setConfirmText( const QString &t );
    void setInformationText( const QString &t );
    void setIconImage( const QPixmap &p );
    void setIconImage( const QString &f );
    void setImage( const QPixmap &p );
    void setImage( const QString &f );
    void setAccept();
    void setReject();
    void resize( int w, int h );
    void adjustForm();
    QString adjustString( const QString &s, QFont f );
    QString adjustString( const QString &s, QFont f, int w, int h );

public slots:
    void procAppActive();
    void procAppDeactive();
    void procAutoDelete();
    void procButton0Clicked();
    void procButton1Clicked();
    void procButton2Clicked();
    void procButtonEvent( Button b );
    void procTimeout();
    void keyPressEvent( QKeyEvent *e );
    void keyReleaseEvent( QKeyEvent *e );

protected:
    virtual void paintEvent( QPaintEvent *e );
    virtual bool eventFilter( QObject *, QEvent * );
    virtual void timerEvent( QTimerEvent *e );
};

#endif // NM_MESSAGE_DIALOG_H
