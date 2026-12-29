/*
 * libengnum.so (NP1501): engInput and engInputQWS (enginput.h). Reconstructed
 * from the vendor binary. The definitions are in the vendor's .text order (but for
 * engInputQWS::reset(), first here: the static initialiser is named after the file's
 * first function).
 *
 * "Residue" comments mark the functions that still compile differently from the
 * vendor's (strict disassembly diff).
 */
#include "enginput.h"

#include <qpe/qpeapplication.h>
#include <qcopchannel_qws.h>

#include <stdio.h>

// The picture name suffix per screen flag.
static const char *s_pcScreenFlag[] = { "", "_e" };

static engInputQWS *input_qws;
// The digit row's pictures on the upright screen: never loaded.
static QPixmap *s_pUpBar_focusIn;
static QPixmap *s_pUpBar_focusOut;

static engInput *inputUI;

void engInputQWS::reset()
{
    if ( inputUI )
        inputUI->resetState();
}

bool engInputQWS::filter( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat )
{
    bool ret = FALSE;
    if ( inputUI )
        ret = inputUI->filter( unicode, keycode, modifiers, isPress, autoRepeat );
    return ret;
}

// The key under (x, y), enabled ones only; 0 if none.
// Residue: a constant hoisted differently and an `andi` on the return value (8 lines;
// the same as in the other plugins).
ushort engInput::CheckClickArea( int x, int y )
{
    int key = 0;
    for ( T_NMSoftKeymap *k = m_pKeymap + 1; k->key != 0xffff; k++ ) {
        if ( k->enabled && k->rect.contains( x, y ) ) {
            key = k->key;
            break;
        }
    }
    return key;
}

void engInput::mouseMoveEvent( QMouseEvent * )
{
}

void engInput::keyPressEvent( QKeyEvent * )
{
}

void engInput::screenFormatUpdate( int )
{
}

// Puts the codes of the digit row in place: punctuation with Caps Lock, digits without.
void engInput::setUpBarsChars( bool caps )
{
    if ( caps ) {
        for ( int i = 0; i < KEYS_BAR; i++ )
            m_pKeymap[i + 1].key = s_tKeymap_upbar[i].key;
    } else {
        for ( int i = 0; i < KEYS_BAR; i++ )
            m_pKeymap[i + 1].key = s_tKeymap_lowbar[i].key;
    }
}

void engInput::resizeEvent( QResizeEvent *e )
{
    QWidget::resizeEvent( e );
}

void engInput::sendKeyEvent( ushort unicode, ushort keycode, ushort modifiers, bool isPress, bool autoRepeat )
{
    QWSServer::sendKeyEvent( unicode, keycode, modifiers, isPress, autoRepeat );
}

// Draws one key on the widget (not on `p`).
void engInput::drawKeyPixmap( QPainter *, T_NMSoftKeymap *k )
{
    if ( !k || !k->key || !m_pKeymap->pm[0] )
        return;
    if ( !k->enabled )
        return;
    QPixmap *pm;
    if ( k->toggled || k->pressed )
        pm = k->pm[0];
    else
        pm = k->pm[1];
    int x = k->rect.x();
    int y = k->rect.y();
    QPainter painter( this );
    painter.drawPixmap( k->rect.x(), k->rect.y(), *pm, x, y, k->rect.width(), k->rect.height() );
}

// Residue: compare operand order in the key search (1 line).
void engInput::toggleKey( ushort key, bool on )
{
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
        if ( key == m_pKeymap[i].key ) {
            m_pKeymap[i].pressed = FALSE;
            if ( m_pKeymap[i].toggled != on ) {
                m_pKeymap[i].toggled = on;
                drawKeyPixmap( &m_keyPainter, &m_pKeymap[i] );
            }
            break;
        }
    }
}

// The key under the pen drawn down.
// Residue: compare operand order in the key search (1 line).
void engInput::InvertSelectArea()
{
    if ( m_pressedKey == 0 )
        return;
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
        if ( m_pressedKey == m_pKeymap[i].key ) {
            m_pKeymap[i].pressed = TRUE;
            drawKeyPixmap( &m_keyPainter, &m_pKeymap[i] );
            break;
        }
    }
}

void engInput::mousePressEvent( QMouseEvent *e )
{
    ushort key = CheckClickArea( e->x(), e->y() );
    m_pressedKey = key;
    if ( key != 0 )
        InvertSelectArea();
}

// The key let go: drawn up again.
// Residue: compare operand order in the key search (1 line).
void engInput::UnInvertSelectArea()
{
    if ( m_pressedKey == 0 )
        return;
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
        if ( m_pressedKey == m_pKeymap[i].key ) {
            m_pKeymap[i].pressed = FALSE;
            drawKeyPixmap( &m_keyPainter, &m_pKeymap[i] );
            break;
        }
    }
}

// The keyboard picture and the keys.
void engInput::DrawKeyboard( QPainter &p )
{
    if ( m_pKeymap->pm[0] == 0 )
        return;
    QPainter painter( this );
    painter.fillRect( 0, 0, width(), height(), QBrush( Qt::white ) );
    painter.drawPixmap( 0, 0, *m_pKeymap->pm[1] );
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ )
        drawKeyPixmap( &p, &m_pKeymap[i] );
}

void engInput::DrawFunction()
{
    if ( m_pKeymap->pm[0] == 0 )
        return;
    DrawKeyboard( m_painter );
}

void engInput::paintEvent( QPaintEvent * )
{
    DrawFunction();
}

void engInput::resetState()
{
    DrawFunction();
}

// Deletes the key pictures (shared by consecutive entries); `full` also drops the
// paint buffer.
// Residue: operand order (4 lines).
void engInput::releasePics( bool full )
{
    QPixmap *last = 0;
    for ( int i = 0; m_pKeymap[i].key != 0xffff; i++ ) {
        QPixmap *pm = m_pKeymap[i].pm[0];
        if ( pm != last ) {
            delete pm;
            delete m_pKeymap[i].pm[1];
        }
        last = pm;
        m_pKeymap[i].pm[0] = 0;
        m_pKeymap[i].pm[1] = 0;
    }
    if ( s_pUpBar_focusIn ) {
        delete s_pUpBar_focusIn;
        s_pUpBar_focusIn = 0;
    }
    if ( s_pUpBar_focusOut ) {
        delete s_pUpBar_focusOut;
        s_pUpBar_focusOut = 0;
    }
    if ( full ) {
        m_painter.end();
        m_buffer.resize( 0, 0 );
    }
}

engInput::~engInput()
{
    if ( s_pUpBar_focusIn ) {
        delete s_pUpBar_focusIn;
        s_pUpBar_focusIn = 0;
    }
    if ( s_pUpBar_focusOut ) {
        delete s_pUpBar_focusOut;
        s_pUpBar_focusOut = 0;
    }
    if ( input_qws ) {
        delete input_qws;
        input_qws = 0;
        inputUI = 0;
    }
    releasePics( FALSE );
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
        if ( m_pKeymap[i].key == Qt::Key_CapsLock ) {
            m_pKeymap[i].toggled = FALSE;
            break;
        }
    }
    setUpBarsChars( FALSE );
}

// Loads the key pictures pics/np1000/inputmethod/eng_{lower,upper}_{down,up}.png into
// entry 0 and shares them with all keys; sizes the paint buffer.
void engInput::initPics()
{
    releasePics( FALSE );
    QString dir = QPEApplication::qpeDir();
    dir += "pics/np1000/inputmethod/";
    QString path( dir );
    if ( m_modifiers & 0x1024 ) {
        if ( m_modifiers & 8 )
            path += "eng_lower";
        else
            path += "eng_upper";
    } else {
        if ( m_modifiers & 8 )
            path += "eng_upper";
        else
            path += "eng_lower";
    }
    path += s_pcScreenFlag[m_screenFlag];
    m_pKeymap->pm[0] = new QPixmap( path + "_down.png" );
    m_pKeymap->pm[1] = new QPixmap( path + "_up.png" );
    QPixmap *down = m_pKeymap->pm[0];
    QPixmap *up = m_pKeymap->pm[1];
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
        m_pKeymap[i].pm[0] = down;
        m_pKeymap[i].pm[1] = up;
    }
    if ( m_screenFlag == 1 && ( m_modifiers & 8 ) && s_pUpBar_focusIn && s_pUpBar_focusOut ) {
        for ( int i = 1; i <= KEYS_BAR; i++ ) {
            m_pKeymap[i].pm[0] = s_pUpBar_focusIn;
            m_pKeymap[i].pm[1] = s_pUpBar_focusOut;
        }
    }
    if ( m_buffer.size() != size() ) {
        m_buffer.resize( size() );
        m_painter.begin( &m_buffer );
    }
}

engInput::engInput( QWidget *parent, const char *name, WFlags f )
    : QWidget( parent, name, f ), m_unused( 0 )
{
    setFocusPolicy( NoFocus );
    m_pKeymapList[0] = s_tKeymap_trans;
    m_pKeymapList[1] = s_tKeymap_erect;
    m_pKeymap = s_tKeymap_trans;
    m_modifiers = 0;
    m_pressedKey = 0;
    m_screenFlag = 0;
    input_qws = new engInputQWS;
    inputUI = this;
    setBackgroundMode( NoBackground );
    setGeometry( m_pKeymap->rect );
    initPics();
    m_keyPainter.begin( this );
    connect( this, SIGNAL( signalSetUpbars(bool) ), this, SLOT( setUpBarsChars(bool) ) );
}

// A key let go (on the key it went down on): the hide key hides, Caps Lock toggles; the
// others are typed (letters in upper case with Caps Lock or, for one key, Shift).
// Residue: instruction order around two constants and a tail call (8 lines).
void engInput::mouseReleaseEvent( QMouseEvent *e )
{
    ushort key = CheckClickArea( e->x(), e->y() );
    if ( m_pressedKey != key ) {
        UnInvertSelectArea();
        m_pressedKey = 0;
        return;
    }
    switch ( key ) {
    case 0:
        return;
    case Qt::Key_Shift:
    case Qt::Key_CapsLock:
        if ( key == Qt::Key_Shift ) {
            if ( m_modifiers & 8 )
                m_modifiers &= ~8;
            else
                m_modifiers |= 8;
            initPics();
            DrawFunction();
        } else if ( key == Qt::Key_CapsLock ) {
            if ( m_modifiers & 0x1024 )
                m_modifiers &= ~0x1024;
            else
                m_modifiers |= 0x1024;
            initPics();
            DrawFunction();
        }
        toggleKey( Qt::Key_Shift, m_modifiers & 8 );
        toggleKey( Qt::Key_CapsLock, m_modifiers & 0x1024 );
        goto end;
    case KEY_HIDE:
        hide();
        break;
    default:
        if ( key < 0xf010 ) {
            bool shift = m_modifiers & 0x1024;
            bool reset = FALSE;
            if ( m_modifiers & 8 ) {
                m_modifiers &= ~8;
                initPics();
                toggleKey( Qt::Key_Shift, FALSE );
                if ( shift )
                    shift = FALSE;
                else
                    shift = TRUE;
                reset = TRUE;
            }
            if ( key == 0xf000 )
                key = '.';
            ushort keycode = key;
            if ( !shift && key <= 'Z' ) {
                if ( key >= 'A' )
                    key += 0x20;
            }
            if ( keycode == Qt::Key_Backspace || keycode == Qt::Key_Space || keycode == Qt::Key_Enter ) {
                sendKeyEvent( key, keycode, 0, TRUE, FALSE );
                sendKeyEvent( key, keycode, 0, FALSE, FALSE );
            } else {
                QString s( QChar( (ushort)key ) );
                qwsServer->sendIMEvent( QWSServer::IMCompose, s, 0, s.length() );
                qwsServer->sendIMEvent( QWSServer::IMEnd, s, s.length(), 0 );
            }
            if ( reset )
                DrawFunction();
        }
        break;
    }
    UnInvertSelectArea();
end:
    emit signalSetUpbars( m_modifiers & 0x1024 );
}

void engInput::show()
{
    if ( !isVisible() ) {
        initPics();
        QWSServer::setCurrentInputMethod( input_qws );
        QByteArray data;
        QDataStream stream( data, IO_WriteOnly );
        stream << height();
        QCopChannel::send( "QPE/IMEStatus", "imeShow(int)", data );
    }
    QWidget::show();
}

// The hardware keys (through engInputQWS). F2 (released) switches input methods (or
// shows one); with the keyboard up, any other key but Space hides it (and goes on to the
// focus widget). Vendor quirk kept: the characters are compared with key codes, so
// Backspace and Enter hide the keyboard too.
bool engInput::filter( int unicode, int keycode, int, bool isPress, bool )
{
    if ( keycode == Qt::Key_F2 ) {
        if ( !isPress ) {
            if ( isVisible() )
                QCopChannel::send( "QPE/IME", "swicthIME()" );
            else
                QCopChannel::send( "QPE/IME", "showInputMethod()" );
        }
        return TRUE;
    }
    if ( unicode == Qt::Key_Backspace || unicode == Qt::Key_Space || unicode == Qt::Key_Enter )
        return FALSE;
    if ( isVisible() )
        hide();
    return FALSE;
}

void engInput::hide()
{
    if ( isVisible() ) {
        releasePics( TRUE );
        QCopChannel::send( "QPE/IMEStatus", "imeHide()" );
    }
    if ( parentWidget() )
        parentWidget()->hide();
    QWidget::hide();
}
