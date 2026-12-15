/*
 * NMMessageDialog -- see nmmessagedialog.h.
 *
 * RE: approximate layout (adjustForm, adjustString, setButton and the key handlers); the
 * exported names, the result values of the static helpers and the button roles follow the
 * vendor's interface.
 */
#include "nmmessagedialog.h"
#include "nmmsgbutton.h"

#include <qlabel.h>
#include <qtimer.h>
#include <qpalette.h>
#include <qevent.h>
#include <qapplication.h>
#include <qtopia/resource.h>

NMMessageDialog::NMMessageDialog( QWidget *parent, bool modal, const char *name, uint f )
    : QDialog( parent, name, modal, f )
{
    m_result = ButtonNone;
    m_timeout = 0;
    m_autoDelete = FALSE;
    m_okKeys.setAutoDelete( TRUE );
    m_cancelKeys.setAutoDelete( TRUE );
    m_timer = new QTimer( this, "message timer" );
    connect( m_timer, SIGNAL( timeout() ), this, SLOT( procTimeout() ) );

    m_icon = new QLabel( this, 0 );
    m_text = new QLabel( this, 0 );
    m_info = new QLabel( this, 0 );
    m_confirm = new QLabel( this, 0 );
    for ( int i = 0; i < 3; i++ ) {
        m_buttons[ i ] = new NMMsgButton( this, 0 );
        m_buttons[ i ]->hide();
    }
    connect( m_buttons[ 0 ], SIGNAL( clicked() ), this, SLOT( procButton0Clicked() ) );
    connect( m_buttons[ 1 ], SIGNAL( clicked() ), this, SLOT( procButton1Clicked() ) );
    connect( m_buttons[ 2 ], SIGNAL( clicked() ), this, SLOT( procButton2Clicked() ) );

    QPalette pal( palette() );
    setPalette( pal );
    setBackgroundMode( PaletteBase );
    installEventFilter( this );
}

NMMessageDialog::~NMMessageDialog()
{
}

void NMMessageDialog::procAppActive()
{
}

void NMMessageDialog::procAppDeactive()
{
}

void NMMessageDialog::procAutoDelete()
{
    if ( m_autoDelete )
        delete this;
}

void NMMessageDialog::setAutoDelete( bool on )
{
    m_autoDelete = on;
}

void NMMessageDialog::setIcon( Icon )
{
}

void NMMessageDialog::setAccept()
{
    accept();
}

void NMMessageDialog::setReject()
{
    reject();
}

void NMMessageDialog::setTimer( int ms )
{
    m_timeout = ms;
}

void NMMessageDialog::procTimeout()
{
    m_timer->stop();
    reject();
}

int NMMessageDialog::exec()
{
    if ( m_timeout > 0 )
        m_timer->start( m_timeout, TRUE );
    int r = QDialog::exec();
    m_timer->stop();
    return r;
}

void NMMessageDialog::setText( const QString &text )
{
    m_text->setText( text );
    adjustForm();
}

void NMMessageDialog::setInformationText( const QString &text )
{
    m_info->setText( text );
    adjustForm();
}

void NMMessageDialog::setConfirmText( const QString &text )
{
    m_confirm->setText( text );
    adjustForm();
}

void NMMessageDialog::show()
{
    adjustForm();
    QDialog::show();
}

void NMMessageDialog::close()
{
    QDialog::close( FALSE );
}

void NMMessageDialog::resize( int w, int h )
{
    QDialog::resize( w, h );
    adjustForm();
}

void NMMessageDialog::setImage( const QPixmap &pm )
{
    m_icon->setPixmap( pm );
}

void NMMessageDialog::setImage( const QString &path )
{
    m_icon->setPixmap( Resource::loadPixmap( path ) );
}

void NMMessageDialog::setIconImage( const QPixmap &pm )
{
    m_icon->setPixmap( pm );
}

void NMMessageDialog::setIconImage( const QString &path )
{
    m_icon->setPixmap( Resource::loadPixmap( path ) );
}

bool NMMessageDialog::eventFilter( QObject *o, QEvent *e )
{
    return QDialog::eventFilter( o, e );
}

void NMMessageDialog::keyReleaseEvent( QKeyEvent *e )
{
    QDialog::keyReleaseEvent( e );
}

static bool containsKey( const QList<int> &list, int key )
{
    QListIterator<int> it( list );
    for ( ; it.current(); ++it ) {
        if ( *it.current() == key )
            return TRUE;
    }
    return FALSE;
}

void NMMessageDialog::keyPressEvent( QKeyEvent *e )
{
    int k = e->key();
    if ( containsKey( m_okKeys, k ) ) {
        accept();
        return;
    }
    if ( containsKey( m_cancelKeys, k ) ) {
        reject();
        return;
    }
    QDialog::keyPressEvent( e );
}

void NMMessageDialog::procButtonEvent( Button b )
{
    m_result = b;
    accept();
}

void NMMessageDialog::procButton0Clicked()
{
    procButtonEvent( Button0 );
}

void NMMessageDialog::procButton1Clicked()
{
    procButtonEvent( Button1 );
}

void NMMessageDialog::procButton2Clicked()
{
    procButtonEvent( Button2 );
}

QString NMMessageDialog::adjustString( const QString &s, QFont font, int w, int h )
{
    // RE open item: the vendor wraps the text to the width; approximate.
    return s;
}

QString NMMessageDialog::adjustString( const QString &s, QFont font )
{
    return adjustString( s, font, 0, 0 );
}

void NMMessageDialog::setButton( Button b, const QString &text, const QObject *receiver,
                                 const char *slot )
{
    NMMsgButton *btn = m_buttons[ b ];
    btn->setText( text );
    if ( receiver )
        connect( btn, SIGNAL( clicked() ), receiver, slot );
    btn->show();
}

void NMMessageDialog::addButtons( const QString &b0, const QString &b1 )
{
    setButton( Button0, b0, 0, 0 );
    setButton( Button1, b1, 0, 0 );
}

void NMMessageDialog::addOKKey( int key )
{
    m_okKeys.append( new int( key ) );
}

void NMMessageDialog::addCancelKey( int key )
{
    m_cancelKeys.append( new int( key ) );
}

void NMMessageDialog::adjustForm()
{
    // RE open item: the vendor lays out the icon, the texts and the buttons from the
    // font metrics (2352 bytes); only a simple vertical stack is done here.
    int y = 0;
    m_icon->setGeometry( 0, y, width(), 0 );
    m_text->setGeometry( 0, y, width(), height() );
    m_info->setGeometry( 0, y, width(), 0 );
    m_confirm->setGeometry( 0, y, width(), 0 );
    for ( int i = 0; i < 3; i++ )
        m_buttons[ i ]->setGeometry( 0, height() - 0x20, width() / 3, 0x20 );
}

int NMMessageDialog::information( QString const &text, QWidget *parent, const QString &b0,
                                  int, int, int )
{
    return information( parent, text, b0, QString::null, QString::null );
}

int NMMessageDialog::information( QWidget *parent, const QString &text, int, int, int )
{
    return information( parent, text, QString::null, QString::null, QString::null );
}

int NMMessageDialog::information( QWidget *parent, const QString &text, const QString &b0,
                                  const QString &b1, const QString &b2 )
{
    NMMessageDialog dlg( parent, TRUE, 0, 0 );
    dlg.setText( text );
    dlg.setButton( Button0, b0, 0, 0 );
    dlg.setButton( Button1, b1, 0, 0 );
    dlg.setButton( Button2, b2, 0, 0 );
    dlg.exec();
    return dlg.m_result;
}

int NMMessageDialog::warning( QWidget *parent, const QString &text, const QString &b0,
                              const QString &b1, const QString &b2 )
{
    return information( parent, text, b0, b1, b2 );
}

int NMMessageDialog::confirm( const QString &text, QWidget *parent, const QString &b0,
                              const QString &b1, const QString &b2, const QList<int> *ok,
                              const QList<int> *cancel, int, int, int )
{
    return confirm( parent, text, b0, b1, ok, cancel, 0, 0, 0 );
}

int NMMessageDialog::confirm( QWidget *parent, const QString &text, const QString &b0,
                              const QString &b1, const QList<int> *ok,
                              const QList<int> *cancel, int, int, int )
{
    NMMessageDialog dlg( parent, TRUE, 0, 0 );
    dlg.setText( text );
    dlg.setButton( Button0, b0, 0, 0 );
    dlg.setButton( Button1, b1, 0, 0 );
    if ( ok ) {
        QListIterator<int> it( *ok );
        for ( ; it.current(); ++it )
            dlg.addOKKey( *it.current() );
    }
    if ( cancel ) {
        QListIterator<int> it( *cancel );
        for ( ; it.current(); ++it )
            dlg.addCancelKey( *it.current() );
    }
    dlg.exec();
    return dlg.m_result;
}

#include "nmmessagedialog.moc"
