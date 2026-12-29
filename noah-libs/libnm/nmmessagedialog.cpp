/*
 * NMMessageDialog -- see nmmessagedialog.h.
 *
 * Rewritten 2026-12-18 from the vendor disassembly (libnm.so.1.0.0); each function names its
 * vendor address. Checked with a normalised per-function instruction diff against the
 * vendor; see np1501/notes/12-libnm.md for the per-function status.
 */
#include "nmmessagedialog.h"
#include "nminputdialog.h"
#include "nmmessagedialog_p.h"
#include "nmmsgbutton.h"
#include "nmpopupinputdialog.h"
#include "nmlineedit.h"
#include "nmpushbutton.h"
#include <qlabel.h>
#include <qtimer.h>
#include <qpalette.h>
#include <qpainter.h>
#include <qbitmap.h>
#include <qevent.h>
#include <qsignal.h>
#include <qfontmetrics.h>
#include <qapplication.h>
#include <qtopia/resource.h>
#include <qimage.h>
#include <qpixmap.h>
#include <qvalidator.h>
#include <qmultilineedit.h>

// The private block must keep the vendor's 80-byte layout (QPixmap at +60).
typedef char NMMessageDialogPrivateSizeCheck[ sizeof( void * ) != 4 || sizeof( NMMessageDialogPrivate ) == 80 ? 1 : -1 ];

// Vendor C2 0x1dfc8 (2660 B; the size is the inlined QValueList appends). No widget is created
// here: every widget is made by the setter that first needs it.
NMMessageDialog::NMMessageDialog( QWidget *parent, bool modal, const char *name, uint f )
    : QDialog( parent, name, modal, f | WStyle_Customize )
{
    m_keyHandled = FALSE;
    d = new NMMessageDialogPrivate;
    m_okKeys.append( Key_F1 );
    m_okKeys.append( Key_Return );
    m_cancelKeys.append( Key_Escape );
    m_cancelKeys.append( Key_Backspace );
    m_cancelKeys.append( Key_F8 );
}

// Vendor D2 0x18e90 (768 B).
// Not identical: registers in the two inlined QValueList<int> destructors.
NMMessageDialog::~NMMessageDialog()
{
    NMMessageDialogPrivate *p = d;
    if ( p ) {
        delete p->icon;
        delete p->timer;
        delete p->extra;
        delete p->text;
        delete p->image;
        for ( int i = 0; i < 3; i++ ) {
            delete p->signal[ i ];
            delete p->button[ i ];
        }
        delete p;
    }
}

void NMMessageDialog::procAppActive()
{
}

void NMMessageDialog::procAppDeactive()
{
}

// Vendor 0x17b78: close() schedules this when auto-delete is on.
void NMMessageDialog::procAutoDelete()
{
    delete this;
}

void NMMessageDialog::setAutoDelete( bool on )
{
    d->autoDelete = on;
}

// Vendor 0x17bac and 0x17bb4/0x17bbc: empty bodies.
void NMMessageDialog::setIcon( Icon )
{
}

void NMMessageDialog::setAccept()
{
}

void NMMessageDialog::setReject()
{
}

// Vendor 0x17bc4: only the sign of the argument counts; any positive value means 2.5 s.
void NMMessageDialog::setTimer( int ms )
{
    if ( ms > 0 )
        d->timeout = 2500;
    else
        d->timeout = -1;
}

// Vendor 0x18154.
void NMMessageDialog::procTimeout()
{
    if ( d->timer )
        d->timer->stop();
    reject();
}

// Vendor 0x17c78: the result is -1 unless a button (or accept/reject/done) set it.
int NMMessageDialog::exec()
{
    setResult( -1 );
    QDialog::exec();
    return result();
}

// Vendor 0x17f6c.
void NMMessageDialog::setText( const QString &text )
{
    if ( !d->text ) {
        d->text = new QLabel( this, 0, 0 );
        d->text->setAlignment( AlignCenter );
    }
    d->text->setText( text );
}

// Vendor 0x1803c / 0x18058 (28 B each): a tail call to setText(text).
void NMMessageDialog::setInformationText( const QString &text )
{
    setText( text );
}

void NMMessageDialog::setConfirmText( const QString &text )
{
    setText( text );
}

// Vendor 0x181cc. Every show() with a timeout creates a new timer (the old one is not
// deleted), as in the vendor.
void NMMessageDialog::show()
{
    adjustForm();
    if ( d->timeout >= 0 ) {
        d->timer = new QTimer( this, 0 );
        connect( d->timer, SIGNAL( timeout() ), this, SLOT( procTimeout() ) );
        d->timer->start( d->timeout, FALSE );
    }
    QDialog::show();
}

// Vendor 0x18450: the virtual close(bool), then the deferred delete when auto-delete is on.
void NMMessageDialog::close()
{
    ( (QWidget *) this )->close( FALSE );
    if ( d->autoDelete )
        QTimer::singleShot( 0, this, SLOT( procAutoDelete() ) );
}

// Vendor 0x18580: centred horizontally on a 240-pixel-wide screen, using the old width.
void NMMessageDialog::resize( int w, int h )
{
    setGeometry( ( 240 - width() ) / 2, geometry().y(), w, h );
}

// Vendor 0x185d8.
void NMMessageDialog::setImage( const QPixmap &pm )
{
    if ( pm.isNull() )
        return;
    if ( !d->image ) {
        d->image = new QLabel( this, "image label", 0 );
        d->image->setAlignment( AlignCenter );
    }
    d->image->setPixmap( pm );
}

// Vendor 0x186ec.
void NMMessageDialog::setImage( const QString &file )
{
    QPixmap pm( file );
    setImage( pm );
}

// Vendor 0x18770.
void NMMessageDialog::setIconImage( const QPixmap &pm )
{
    if ( pm.isNull() )
        return;
    d->iconType = 4;
    if ( !d->icon ) {
        d->icon = new QLabel( this, "icon label", 0 );
        d->icon->setAlignment( AlignCenter );
    }
    d->icon->setPixmap( pm );
}

// Vendor 0x18884.
void NMMessageDialog::setIconImage( const QString &file )
{
    QPixmap pm( file );
    if ( !pm.isNull() )
        setIconImage( pm );
}

// Vendor 0x18940: a button-less dialog is closed (button 0) by a click inside it.
bool NMMessageDialog::eventFilter( QObject *, QEvent *e )
{
    if ( d->buttonCount > 0 )
        return FALSE;
    if ( e->type() == QEvent::MouseButtonPress ) {
        if ( geometry().contains( ( (QMouseEvent *) e )->globalPos() ) ) {
            d->pressed = TRUE;
            return TRUE;
        }
    } else if ( e->type() == QEvent::MouseButtonRelease ) {
        if ( geometry().contains( ( (QMouseEvent *) e )->globalPos() ) ) {
            d->pressed = FALSE;
            if ( d->buttonCount <= 0 )
                procButtonEvent( Button0 );
            return TRUE;
        }
    }
    return FALSE;
}

// Vendor 0x181b0.
void NMMessageDialog::keyReleaseEvent( QKeyEvent *e )
{
    m_keyHandled = FALSE;
    QWidget::keyReleaseEvent( e );
}

// Vendor 0x18c54. Without buttons any key except F4 closes with button 0. A cancel key
// presses the last existing button, an OK key the first one; F4 is accepted by nobody.
void NMMessageDialog::keyPressEvent( QKeyEvent *e )
{
    int b = -1;
    int i;
    if ( d->buttonCount == 0 ) {
        b = Button0;
    } else if ( m_cancelKeys.contains( e->key() ) ) {   // the last button, else 2
        for ( i = 2; i >= 0; i-- ) {
            if ( d->button[ i ] ) {
                b = i;
                break;
            }
        }
        if ( i < 0 )
            b = 2;
    } else if ( m_okKeys.contains( e->key() ) ) {       // the first button, else 0
        for ( i = 0; i < 3; i++ ) {
            if ( d->button[ i ] ) {
                b = i;
                break;
            }
        }
        if ( i == 3 )
            b = 0;
    }
    if ( b >= 0 && e->key() != Key_F4 ) {
        e->accept();
        procButtonEvent( (Button) b );
    }
    if ( e->isAccepted() )
        m_keyHandled = TRUE;
    else
        QDialog::keyPressEvent( e );
}

// Vendor 0x182b4. One button accepts. With two, the second one rejects (button 1 when
// button 0 exists, else button 2). With three, done(b). Then the button's own receiver
// signal fires.
void NMMessageDialog::procButtonEvent( Button b )
{
    int n = d->buttonCount;
    if ( n < 2 ) {
        accept();
    } else if ( n == 2 ) {
        if ( ( b == Button1 && d->button[ 0 ] ) || b == Button2 )
            reject();
        else
            accept();
    } else {
        done( b );
    }
    if ( d->signal[ b ] )
        d->signal[ b ]->activate();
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

// Vendor 0x1aabc (1512 B). Word-wraps text to `width` pixels: breaks at spaces/tabs (tabs
// become spaces) and after any non-Latin-1 character (row != 0) unless only one line fits;
// '\n' forces a break. At most height / fm.height() lines (9999 for a negative height).
// When text is cut or the last line overflows, the last line is shortened until "..." fits.
// As in the vendor, that ending (and the final `result += line`) runs only when the line
// limit is hit or a character that fits ends the text. If the text runs out right after a
// '\n' or a wrap, the result is returned as it is: the pending line is empty there, so only
// the degenerate width < 0 case differs from always finishing.
// Not identical: gcc copies the rest of the loop body for the blank case (c = ' ' is a known
// value there), the vendor object has one copy; and registers. Same calls and tests.
QString NMMessageDialog::adjustString( const QString &str, QFont font, int width, int height )
{
    QString result;
    QString line;
    QFontMetrics fm( font );
    int maxLines;
    if ( height < 0 )
        maxLines = 9999;
    else
        maxLines = height / fm.height();
    bool singleLine = maxLines < 2;
    uint i = 0;
    int lines = 0;
    int w = 0;
    uint breakLen = 0;
    uint breakPos = 0;
    while ( i < str.length() ) {
        QChar c = str[ (int) i ];
        if ( c == '\n' ) {
            i++;
        } else {
            if ( c == ' ' || c == '\t' ) {
                breakPos = i;
                breakLen = line.length();
                c = ' ';
            }
            w += fm.width( c );
            if ( w <= width ) {
                line += c;
                if ( c.row() != 0 && !singleLine ) {
                    breakPos = i;
                    breakLen = line.length();
                }
                i++;
                if ( i < str.length() )
                    continue;
                goto finish;
            }
            QChar next = str.at( i + 1 );
            if ( ( next.isNull() || next.row() == 0 ) && breakLen != 0 && !singleLine ) {
                line.truncate( breakLen );
                i = breakPos + 1;
            }
        }
        if ( ++lines >= maxLines )
            goto finish;
        result += line;
        breakLen = 0;
        result += '\n';
        line.truncate( 0 );
        breakPos = 0;
        w = 0;
    }
    return result;
finish:
    w = fm.width( line );
    if ( w > width || i < str.length() ) {
        int dots = 3 * fm.width( QChar( '.' ) );
        if ( w + dots > width ) {
            uint n = line.length();
            do {
                n--;
                w -= fm.width( line.at( n ) );
                line.truncate( n );
            } while ( dots + w > width );
        }
        line += QString( "..." );
    }
    result += line;
    return result;
}

// Vendor 0x1b0a4.
QString NMMessageDialog::adjustString( const QString &str, QFont font )
{
    return adjustString( str, font, 160, -1 );
}

// Vendor 0x1b140 (1036 B). The button is created on first use; its clicked() goes to
// procButton<b>Clicked(), plus an optional QSignal to the caller's receiver.
void NMMessageDialog::setButton( Button b, const QString &text, const QObject *receiver,
                                 const char *member )
{
    if ( text.isEmpty() )
        return;
    if ( !d->button[ b ] ) {
        d->button[ b ] = new NMMsgButton( this, "msg button" );
        d->button[ b ]->setGeometry( 0, 0, 0, 0 );
        d->buttonCount++;
    }
    d->button[ b ]->setText( text );
    disconnect( d->button[ b ], SIGNAL( clicked() ), 0, 0 );
    if ( d->signal[ b ] ) {
        delete d->signal[ b ];
        d->signal[ b ] = 0;
    }
    if ( receiver && member ) {
        d->signal[ b ] = new QSignal( d->button[ b ], 0 );
        d->signal[ b ]->connect( receiver, member );
    }
    QString slot = QString( "%1procButton%1Clicked()" ).arg( QString( "1" ) ).arg( b );
    connect( d->button[ b ], SIGNAL( clicked() ), this, slot.latin1() );
}

// Vendor 0x1b920: one text goes on button 0; with two, the SECOND text goes on button 0 and
// the first on button 1.
void NMMessageDialog::addButtons( const QString &b0, const QString &b1 )
{
    if ( b0.isNull() )
        return;
    if ( b1.isNull() ) {
        setButton( Button0, b0, 0, 0 );
    } else {
        setButton( Button0, b1, 0, 0 );
        setButton( Button1, b0, 0, 0 );
    }
}

void NMMessageDialog::addOKKey( int key )
{
    m_okKeys.append( key );
}

void NMMessageDialog::addCancelKey( int key )
{
    m_cancelKeys.append( key );
}

// Layout tables (vendor .rodata 0x3e740/0x3e760/0x3e780/0x3e790). The text tables are
// indexed by the content flags (1 buttons, 2 text, 4 image), the button tables by the
// button count.
static const int textHeight[ 8 ] = { 0, 0, 70, 42, 0, 0, 40, 20 };
static const int textY[ 8 ] = { 0, 0, 48, 48, 0, 0, 80, 61 };
static const int buttonX[ 4 ] = { 0, 7, 7, 7 };
static const int buttonWidth[ 4 ] = { 0, 200, 100, 67 };

// Vendor 0x1ba08 (2352 B). The dialog takes the size of msgdlg_bg0.png, centred on 320x240.
// Not identical: registers only.
void NMMessageDialog::adjustForm()
{
    int layout = ( d->buttonCount != 0 ) | ( d->text != 0 ) << 1 | ( d->image != 0 ) << 2;
    QString bgName( "public/control/msgdlg_bg0.png" );
    QPixmap bg = Resource::loadPixmap( bgName );
    setBackgroundPixmap( bg );
    if ( bg.mask() )
        setMask( *bg.mask() );
    setGeometry( ( 320 - bg.width() ) / 2, ( 240 - bg.height() ) / 2, bg.width(), bg.height() );

    if ( layout & 1 ) {
        int n = d->buttonCount;
        QPixmap strip;
        int w;
        if ( n == 1 ) {
            strip = Resource::loadPixmap( "public/control/msgdlg_bg1.png" );
            w = 200;
        } else {
            strip = Resource::loadPixmap( "public/control/msgdlg_bg2.png" );
            w = buttonWidth[ n ];
        }
        d->buttonBg.resize( w, 35 );
        QPainter p;
        p.begin( &d->buttonBg );
        if ( n == 1 )
            p.drawPixmap( 0, 0, strip, 61, 89 );
        else
            p.drawPixmap( 0, 0, strip, 19, 89 );
        p.end();
        int x = buttonX[ n ];
        for ( int i = 0; i < 3; i++ ) {
            if ( d->button[ i ] ) {
                d->button[ i ]->setGeometry( x, 78, w, 35 );
                x += w;
                QPalette pal( d->button[ i ]->palette() );
                pal.setColor( QColorGroup::Foreground, Qt::white );
                d->button[ i ]->setPalette( pal );
                d->button[ i ]->setBackgroundPixmap( bg );
                d->button[ i ]->setBackgroundOrigin( ParentOrigin );
            }
        }
    }

    if ( layout & 2 ) {
        if ( layout < 8 ) {
            int h = textHeight[ layout ];
            if ( h > 0 ) {
                d->text->setGeometry( 10, textY[ layout ] - 28, 200, h );
                QString s = adjustString( d->text->text(), d->text->font(), 200, h );
                d->text->setText( s );
            }
        }
        QPalette pal( d->text->palette() );
        pal.setColor( QColorGroup::Foreground, Qt::white );
        d->text->setPalette( pal );
        d->text->setBackgroundPixmap( bg );
        d->text->setBackgroundOrigin( ParentOrigin );
        d->text->installEventFilter( this );
    }

    if ( d->icon ) {
        d->icon->setGeometry( 90, 6, 40, 40 );
        d->icon->setBackgroundPixmap( bg );
        d->icon->setBackgroundOrigin( ParentOrigin );
        d->icon->installEventFilter( this );
    }
    installEventFilter( this );
}

// The static helpers create the dialog on the heap. The vendor's CHECK_PTR line numbers are
// reproduced with #line (they are part of the warning text).

// Vendor 0x1d9c8. The caption is unused.
void NMMessageDialog::information( const QString &, QWidget *parent, const QString &text,
                                   int timeout, int, int )
{
    NMMessageDialog *dlg = new NMMessageDialog( parent, TRUE, 0, 0 );
#line 1011 "nmmessagedialog.cpp"
    CHECK_PTR( dlg );
#line 515 "nmmessagedialog.cpp"
    dlg->setText( text );
    dlg->setTimer( timeout );
    dlg->setIcon( IconInformation );
    dlg->exec();
    delete dlg;
}

// Vendor 0x1daf4.
void NMMessageDialog::information( QWidget *parent, const QString &text, int timeout, int a,
                                   int b )
{
    information( QString( 0 ), parent, text, timeout, a, b );
}

// Vendor 0x1dbd4.
int NMMessageDialog::information( QWidget *parent, const QString &text, const QString &b0,
                                  const QString &b1, const QString &b2 )
{
    NMMessageDialog *dlg = new NMMessageDialog( parent, TRUE, 0, 0 );
#line 980 "nmmessagedialog.cpp"
    CHECK_PTR( dlg );
#line 537 "nmmessagedialog.cpp"
    dlg->setText( text );
    dlg->setButton( Button0, b0, 0, 0 );
    dlg->setButton( Button1, b1, 0, 0 );
    dlg->setButton( Button2, b2, 0, 0 );
    dlg->setIcon( IconInformation );
    int r = dlg->exec();
    delete dlg;
    return r;
}

// Vendor 0x1d7e8. Without any button text the warning closes itself after 2.5 s.
int NMMessageDialog::warning( QWidget *parent, const QString &text, const QString &b0,
                              const QString &b1, const QString &b2 )
{
    NMMessageDialog *dlg = new NMMessageDialog( parent, TRUE, 0, 0 );
#line 1062 "nmmessagedialog.cpp"
    CHECK_PTR( dlg );
#line 555 "nmmessagedialog.cpp"
    dlg->setText( text );
    dlg->setButton( Button0, b0, 0, 0 );
    dlg->setButton( Button1, b1, 0, 0 );
    dlg->setButton( Button2, b2, 0, 0 );
    dlg->setIcon( IconWarning );
    if ( b0.isEmpty() && b1.isEmpty() && b2.isEmpty() )
        dlg->setTimer( 2500 );
    int r = dlg->exec();
    delete dlg;
    return r;
}

// Vendor 0x1dd54. The caption and both key lists are unused.
int NMMessageDialog::confirm( const QString &, QWidget *parent, const QString &text,
                              const QString &b0, const QString &b1, const QList<int> *,
                              const QList<int> *, int timeout, int, int )
{
    NMMessageDialog *dlg = new NMMessageDialog( parent, TRUE, 0, 0 );
#line 904 "nmmessagedialog.cpp"
    CHECK_PTR( dlg );
#line 576 "nmmessagedialog.cpp"
    dlg->setText( text );
    dlg->setIcon( IconQuestion );
    dlg->setButton( Button0, b0, 0, 0 );
    dlg->setButton( Button1, b1, 0, 0 );
    dlg->setTimer( timeout );
    int r = dlg->exec();
    delete dlg;
    return r;
}

// Vendor 0x1dec0.
int NMMessageDialog::confirm( QWidget *parent, const QString &text, const QString &b0,
                              const QString &b1, const QList<int> *ok,
                              const QList<int> *cancel, int timeout, int a, int b )
{
    return confirm( QString( 0 ), parent, text, b0, b1, ok, cancel, timeout, a, b );
}

/*
 * NMMsgButton -- see nmmsgbutton.h.
 */

NMMsgButton::NMMsgButton( QWidget *parent, const char *name )
    : QPushButton( parent, name )
{
    init();
}

void NMMsgButton::init()
{
    setBackgroundMode( PaletteBase );
}

void NMMsgButton::drawButton( QPainter *p )
{
    QImage image;
    if ( isDown() )
        image = Resource::loadImage( "public/control/msgdlg_bt0.png" );
    else
        image = Resource::loadImage( "public/control/msgdlg_bt1.png" );

    if ( image.width() != width() || image.height() != height() )
        image = image.smoothScale( width(), height() );

    p->drawImage( 0, 0, image );
    p->drawText( 0, 0, width(), height(), AlignCenter, text() );
}

/*
 * NMPopupInputDialog -- see nmpopupinputdialog.h.
 *
 * Rewritten 2026-12-18 from the vendor disassembly (libnm.so.1.0.0); each function names its
 * vendor address. Checked with a normalised per-function instruction diff against the
 * vendor; see np1501/notes/12-libnm.md for the per-function status.
 */

// Vendor C2 0x1f108. One button when only the OK text is given, two when both are.
NMPopupInputDialog::NMPopupInputDialog( QWidget *parent, const QString &caption,
                                        const QString &ok, const QString &cancel )
    : NMMessageDialog( parent, TRUE, 0, 0 )
{
    m_edit = 0;
    m_okButton = 0;
    m_cancelButton = 0;
    if ( !ok.isNull() && !cancel.isNull() )
        addInputButton( ok, cancel );
    else if ( !ok.isNull() && cancel.isNull() )
        addInputOneButton( ok );
    setLineEditMode( FALSE );
    setSearchDictionaryText( caption );
}

// Vendor D2 0x19344.
NMPopupInputDialog::~NMPopupInputDialog()
{
    delete m_edit;
    delete m_okButton;
    delete m_cancelButton;
}

// Vendor 0x17be8.
void NMPopupInputDialog::setLineEditValidator( QValidator *v )
{
    if ( m_edit )
        m_edit->setValidator( v );
}

// Vendor 0x18074: the length is ignored. The vendor deletes the line edit's current
// validator instead (and does not clear it), reproduced as is.
void NMPopupInputDialog::setLineEditMaxLength( int )
{
    delete m_edit->validator();
}

// Vendor 0x180d4.
QString NMPopupInputDialog::getInputText()
{
    if ( m_edit )
        return m_edit->text();
    return QString::null;
}

// Vendor 0x18a30: the caption goes on the base class's text label (created here on first
// use: left-aligned, auto-mask, white text on black foreground).
void NMPopupInputDialog::setSearchDictionaryText( const QString &text )
{
    if ( !d->text ) {
        d->text = new QLabel( this, 0, 0 );
        d->text->setAutoMask( TRUE );
        d->text->setAlignment( AlignLeft );
        d->text->setGeometry( 6, 6, width() - 12, 20 );
        QPalette pal( d->text->palette() );
        pal.setColor( QColorGroup::Text, QColor( Qt::white ) );
        pal.setColor( QColorGroup::Foreground, QColor( Qt::black ) );
        d->text->setPalette( pal );
    }
    d->text->setText( text );
}

// Vendor 0x1a30c: the line edit is created on first use (44,34 137x26, Dark and Light
// black). A null text is shown as "". The edit is marked edited and focused.
void NMPopupInputDialog::setLineEditText( const QString &text )
{
    if ( !m_edit ) {
        m_edit = new NMLineEdit( this, 0 );
        m_edit->setGeometry( 44, 34, 137, 26 );
        QPalette pal( m_edit->palette() );
        pal.setColor( QColorGroup::Dark, QColor( 0, 0, 0 ) );
        pal.setColor( QColorGroup::Light, QColor( 0, 0, 0 ) );
        m_edit->setPalette( pal );
    }
    if ( !text.isNull() )
        m_edit->setText( text );
    else
        m_edit->setText( "" );
    m_edit->setEdited( TRUE );
    m_edit->setFocus();
}

// Vendor 0x1a580.
void NMPopupInputDialog::setLineEditMode( bool password )
{
    if ( !m_edit )
        setLineEditText( "" );
    if ( password )
        m_edit->setEchoMode( QLineEdit::Password );
    else
        m_edit->setEchoMode( QLineEdit::Normal );
}

// Vendor 0x1a6b8. Centred horizontally on a 240-pixel-wide screen at y = 100.
void NMPopupInputDialog::adjustForm()
{
    QPixmap bg = Resource::loadPixmap( "public/control/inputdlg_bg.png" );
    setBackgroundPixmap( bg );
    setGeometry( ( 240 - bg.width() ) / 2, 100, bg.width(), bg.height() );
    if ( m_cancelButton ) {
        m_okButton->setGeometry( 17, 82, 87, 30 );
        m_cancelButton->setGeometry( 115, 82, 87, 30 );
    } else {
        m_okButton->setGeometry( width() / 2 - 43, height() - 37, 87, 30 );
    }
}

// Vendor 0x1a894: a single OK button on the selector skin. Unlike addInputButton it neither
// deletes an older button nor calls setButton.
void NMPopupInputDialog::addInputOneButton( const QString &text )
{
    m_okButton = new NMPushButton( this, 0, 0 );
    m_okButton->setText( text );
    QPixmap focus = Resource::loadPixmap( "public/control/inputdlg_selector.png" );
    QPixmap normal = Resource::loadPixmap( "public/control/inputdlg_selector.png" );
    m_okButton->setFocusImage( focus, normal );
    m_okButton->setBackgroundPixmap( normal );
    connect( m_okButton, SIGNAL( clicked() ), this, SLOT( accept() ) );
}

// Vendor 0x1b54c. Both buttons use the 87x30 cut of inputdlg_bg.png at (17,82) for both
// states. The base class's setButton is also called, so its NMMsgButtons are created too
// (never laid out: adjustForm is overridden). The cancel button only gets the pixmaps when
// an OK text is given too.
void NMPopupInputDialog::addInputButton( const QString &ok, const QString &cancel )
{
    QPixmap focus;
    QPixmap normal;
    if ( !ok.isNull() ) {
        if ( m_okButton ) {
            delete m_okButton;
            m_okButton = 0;
        }
        m_okButton = new NMPushButton( this, 0, 0 );
        m_okButton->setText( ok );
        normal.resize( 87, 30 );
        QPixmap bg = Resource::loadPixmap( "public/control/inputdlg_bg.png" );
        bitBlt( &normal, 0, 0, &bg, 17, 82, 87, 30, CopyROP, FALSE );
        focus = normal;
        m_okButton->setFocusImage( focus, normal );
        m_okButton->setBackgroundPixmap( normal );
        connect( m_okButton, SIGNAL( clicked() ), this, SLOT( accept() ) );
        setButton( Button0, ok, 0, 0 );
    }
    if ( !cancel.isNull() ) {
        m_cancelButton = new NMPushButton( this, 0, 0 );
        m_cancelButton->setText( cancel );
        m_cancelButton->setFocusImage( focus, normal );
        m_cancelButton->setBackgroundPixmap( normal );
        connect( m_cancelButton, SIGNAL( clicked() ), this, SLOT( reject() ) );
        setButton( Button1, cancel, 0, 0 );
    }
}

// The static helpers heap-allocate the dialog. The vendor's CHECK_PTR file/line (they are
// part of the warning text) are reproduced with #line.

// Vendor 0x1eb68: one OK button; returns the text whatever button closed the dialog.
QString NMPopupInputDialog::searchDictionary( QWidget *parent, const QString &caption,
                                              const QString &ok, const QString &text,
                                              bool password, int, int )
{
    NMPopupInputDialog *dlg = new NMPopupInputDialog( parent, caption, ok, QString::null );
#line 1524 "nmmessagedialog.cpp"
    CHECK_PTR( dlg );
#line 186 "nmpopupinputdialog.cpp"
    dlg->setLineEditText( text );
    dlg->setLineEditMode( password );
    dlg->exec();
    QString r = dlg->getInputText();
    delete dlg;
    return r;
}

// Vendor 0x1ecac. The maximum length is raised to the GBK byte length of text (non-Latin-1
// characters count twice) when that is larger; setLineEditMaxLength itself ignores it (see
// above). text receives the edit's content whatever the result.
int NMPopupInputDialog::inputDialog2( QWidget *parent, const QString &caption, QString &text,
                                      const QString &ok, const QString &cancel, bool password,
                                      int maxLength, QValidator *validator, int, int )
{
    NMPopupInputDialog *dlg = new NMPopupInputDialog( parent, caption, ok, cancel );
#line 1482 "nmmessagedialog.cpp"
    CHECK_PTR( dlg );
#line 205 "nmpopupinputdialog.cpp"
    dlg->setLineEditText( text );
    dlg->setLineEditMode( password );
    if ( maxLength != -1 ) {
        int len = text.length();
        for ( uint i = 0; i < text.length(); i++ ) {
            if ( text.at( i ).row() != 0 )
                len++;
        }
        dlg->setLineEditMaxLength( maxLength < len ? len : maxLength );
    }
    if ( validator )
        dlg->setLineEditValidator( validator );
    int r = dlg->exec();
    text = dlg->getInputText();
    delete dlg;
    return r;
}

// Vendor 0x1ef28: the text if accepted (result 1), else a null string.
QString NMPopupInputDialog::inputDialog( QWidget *parent, const QString &caption,
                                         const QString &ok, const QString &cancel,
                                         const QString &text, bool password, int, int )
{
    NMPopupInputDialog *dlg = new NMPopupInputDialog( parent, caption, ok, cancel );
#line 1456 "nmmessagedialog.cpp"
    CHECK_PTR( dlg );
#line 232 "nmpopupinputdialog.cpp"
    dlg->setLineEditText( text );
    dlg->setLineEditMode( password );
    int r = dlg->exec();
    QString s;
    if ( r == 1 )
        s = dlg->getInputText();
    delete dlg;
    return s;
}

/*
 * NMInputDialog -- see nminputdialog.h. Rewritten 2026-12-18 from the vendor disassembly;
 * every function is checked with a normalised per-function instruction diff.
 */

// Vendor C2 0x19f88 (900 B). The dialog is named after the title; leftText and rightText are
// not used by the vendor (inputDialog passes its soft-key texts here, and they are dropped).
NMInputDialog::NMInputDialog( QWidget *parent, const QString &title, const QString &,
                              const QString & )
    : NMDialog( parent, title.latin1(), 0 )
{
    QRect r;
    m_edit = 0;
    setGeometry( 0, 0, 320, 240 );

    m_title = new QLabel( this, 0, 0 );
    m_title->setGeometry( 0, 0, 320, 28 );
    QPixmap bg = Resource::loadPixmap( "public/control/header_bg.png" );
    m_title->setBackgroundPixmap( bg );
    QPalette pal( m_title->palette() );
    pal.setColor( QColorGroup::Foreground, QColor( Qt::white ) );
    m_title->setPalette( pal );
    m_title->setAlignment( AlignCenter );
    m_title->setText( title );

    m_edit = new QMultiLineEdit( this, 0 );
    r = bodyRect();
    m_edit->setGeometry( r.x(), r.y() + 28, r.width(), r.height() - 80 );
    m_edit->setWrapPolicy( QMultiLineEdit::Anywhere );
    m_edit->setWordWrap( QMultiLineEdit::WidgetWidth );
    m_edit->setFocus();
}

// Vendor D2 0x17ec8 (164 B).
NMInputDialog::~NMInputDialog()
{
    delete m_edit;
    delete m_title;
}

// Vendor 0x19d88 (512 B). The 6th argument is the password switch (it goes to
// setEditMode); the last two are unused. The text is copied back whatever exec() returns,
// and exec()'s result is returned. The vendor's CHECK_PTR names nmmessagedialog.cpp:1766
// (the function lived in that file); the #line below reproduces its __FILE__/__LINE__.
int NMInputDialog::inputDialog( QWidget *parent, const QString &title, QString &text,
                                const QString &leftText, const QString &rightText,
                                bool password, int maxLength, QValidator *validator, int, int )
{
    NMInputDialog *dlg = new NMInputDialog( parent, title, leftText, rightText );
#line 1766 "nmmessagedialog.cpp"
    CHECK_PTR( dlg );
#line 61 "nminputdialog.cpp"
    dlg->setEditText( text );
    dlg->setEditMode( password );
    if ( maxLength != -1 )
        dlg->setEditMaxLength( maxLength );
    if ( validator )
        dlg->setEditValidator( validator );
    int r = dlg->exec();
    text = dlg->getInputText();
    delete dlg;
    return r;
}

// Vendor 0x198d8 (312 B). The vendor creates nothing when the edit is missing: it calls
// setEditText(""), which itself dereferences the edit. The constructor always creates it,
// so that path is unreachable; it is kept literally.
void NMInputDialog::setEditMode( bool on )
{
    if ( !m_edit )
        setEditText( QString( "" ) );
    if ( on )
        m_edit->setEchoMode( QMultiLineEdit::Password );
    else
        m_edit->setEchoMode( QMultiLineEdit::Normal );
}

// Vendor 0x19420 (320 B): a null text becomes "".
void NMInputDialog::setEditText( const QString &text )
{
    if ( text.isNull() )
        m_edit->setText( QString( "" ) );
    else
        m_edit->setText( text );
    m_edit->setEdited( TRUE );
    m_edit->setFocus();
}

// Vendor 0x17cc0 (128 B).
QString NMInputDialog::getInputText()
{
    if ( m_edit )
        return m_edit->text();
    return QString::null;
}

// Vendor 0x17c48 (48 B).
void NMInputDialog::setEditValidator( QValidator *validator )
{
    if ( m_edit )
        m_edit->setValidator( validator );
}

// Vendor 0x17d40 (44 B).
void NMInputDialog::setEditMaxLength( int length )
{
    if ( m_edit )
        m_edit->setMaxLength( length );
}

void NMInputDialog::clickSoftLeft()
{
    accept();
}

void NMInputDialog::clickSoftRight()
{
    reject();
}
