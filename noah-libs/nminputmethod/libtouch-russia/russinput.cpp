/*
 * libtouch-russia.so (NP1501): russInput and russInputQWS (russinput.h). Reconstructed
 * from the vendor binary. The definitions are in the vendor's .text order (but for
 * russInputQWS::reset(), first here: the static initialiser is named after the file's
 * first function).
 *
 * "Residue" comments mark the functions that still compile differently from the
 * vendor's (strict disassembly diff).
 */
#include "russinput.h"

#include <qpe/qpeapplication.h>
#include <qcopchannel_qws.h>

#include <stdio.h>

// The picture name suffix per screen flag (the other plugins have "_e" for the second).
static const char *s_pcScreenFlag[] = { "", "" };

static QString str;             // the T's typed on the hardware keyboard: see filter()
static russInputQWS *input_qws;
static russInput *inputUI;

void russInputQWS::reset()
{
    if ( inputUI )
        inputUI->resetState();
}

bool russInputQWS::filter( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat )
{
    bool ret = FALSE;
    if ( inputUI )
        ret = inputUI->filter( unicode, keycode, modifiers, isPress, autoRepeat );
    return ret;
}

// The key under (x, y), enabled ones only; 0 if none.
// Residue: a constant hoisted differently and an `andi` on the return value (8 lines;
// the same as in the other plugins).
ushort russInput::CheckClickArea( int x, int y )
{
    for ( T_NMSoftKeymap *k = m_pKeymap + 1; k->key != 0xffff; k++ ) {
        if ( k->enabled && x >= k->rect.left() && x <= k->rect.right()
             && y >= k->rect.top() && y <= k->rect.bottom() )
            return k->key;
    }
    return 0;
}

void russInput::mouseMoveEvent( QMouseEvent * )
{
}

void russInput::keyPressEvent( QKeyEvent * )
{
}

void russInput::screenFormatUpdate( int )
{
}

void russInput::resizeEvent( QResizeEvent *e )
{
    QWidget::resizeEvent( e );
}

void russInput::sendKeyEvent( ushort unicode, ushort keycode, ushort modifiers, bool isPress, bool autoRepeat )
{
    QWSServer::sendKeyEvent( unicode, keycode, modifiers, isPress, autoRepeat );
}

// Draws one key on the widget (not on `p`).
void russInput::drawKeyPixmap( QPainter *, T_NMSoftKeymap *k )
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

// Residue: compare operand order in the key search (2 lines).
void russInput::toggleKey( ushort key, bool on )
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
// Residue: compare operand order in the key search (2 lines).
void russInput::InvertSelectArea()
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

void russInput::mousePressEvent( QMouseEvent *e )
{
    ushort key = CheckClickArea( e->x(), e->y() );
    m_pressedKey = key;
    if ( key != 0 )
        InvertSelectArea();
}

// The key let go: drawn up again.
// Residue: compare operand order in the key search (2 lines).
void russInput::UnInvertSelectArea()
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
void russInput::DrawKeyboard( QPainter &p )
{
    if ( m_pKeymap->pm[0] == 0 )
        return;
    QPixmap pix;
    QPainter painter( this );
    painter.fillRect( 0, 0, width(), height(), QBrush( Qt::white ) );
    painter.drawPixmap( 0, 0, *m_pKeymap->pm[1] );
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ )
        drawKeyPixmap( &p, &m_pKeymap[i] );
}

void russInput::DrawFunction()
{
    if ( m_pKeymap->pm[0] == 0 )
        return;
    DrawKeyboard( m_painter );
}

void russInput::paintEvent( QPaintEvent * )
{
    DrawFunction();
}

void russInput::resetState()
{
    DrawFunction();
}

// Deletes the key pictures (shared by consecutive entries); `full` also drops the
// paint buffer.
void russInput::releasePics( bool full )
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
    if ( full ) {
        m_painter.end();
        m_buffer.resize( 0, 0 );
    }
}

russInput::~russInput()
{
    if ( input_qws ) {
        delete input_qws;
        input_qws = 0;
        inputUI = 0;
    }
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
        if ( m_pKeymap[i].key == Qt::Key_CapsLock ) {
            m_pKeymap[i].toggled = FALSE;
            break;
        }
    }
    releasePics( FALSE );
}

// Loads the key pictures pics/np1000/inputmethod/russia_{lower,upper}_{down,up}.png into
// entry 0 and shares them with all keys; sizes the paint buffer.
void russInput::initPics()
{
    releasePics( FALSE );
    QString dir = QPEApplication::qpeDir();
    dir += "pics/np1000/inputmethod/";
    QString path( dir );
    if ( m_modifiers & 0x1024 ) {
        if ( m_modifiers & 8 )
            path += "russia_lower";
        else
            path += "russia_upper";
    } else {
        if ( m_modifiers & 8 )
            path += "russia_upper";
        else
            path += "russia_lower";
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
    if ( m_buffer.size() != size() ) {
        m_buffer.resize( size() );
        m_painter.begin( &m_buffer );
    }
}

// A key let go (on the key it went down on): the hide key hides, Caps Lock toggles; the
// others are typed (letters in upper case with Caps Lock or, for one key, Shift).
void russInput::mouseReleaseEvent( QMouseEvent *e )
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
        return;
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
            if ( shift && key <= 0x451 ) {
                if ( key >= 0x430 ) {
                    if ( key == 0x451 )
                        key = 0x401;
                    else
                        key -= 0x20;
                }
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
}

russInput::russInput( QWidget *parent, const char *name, WFlags f )
    : QWidget( parent, name, f )
{
    m_pKeymapList[0] = s_tKeymap_trans;
    m_pKeymapList[1] = s_tKeymap_erect;
    m_pKeymap = s_tKeymap_trans;
    m_modifiers = 0;
    m_pressedKey = 0;
    m_screenFlag = 0;
    input_qws = new russInputQWS;
    inputUI = this;
    setBackgroundMode( NoBackground );
    setGeometry( m_pKeymap->rect );
    initPics();
    m_keyPainter.begin( this );
}

void russInput::show()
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
    str = "";
}

// The hardware keys (through russInputQWS). F2 (released) switches input methods (or
// shows one); with the keyboard up, any other key but Space hides it (and goes on to the
// focus widget). A test aid: T six times in a row starts the mode bar's switchTest(), and
// those T's are swallowed. Vendor quirk kept: the characters are compared with key codes,
// so Backspace and Enter hide the keyboard too.
bool russInput::filter( int unicode, int keycode, int, bool isPress, bool )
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
    if ( isPress ) {
        if ( keycode == 't' || unicode == 't' ) {
            if ( str.length() < 6 ) {
                str += QChar( keycode );
                printf( "---str=%s \n", str.ascii() );
                if ( str == "TTTTTT" ) {
                    printf( "---str=%s \n", str.ascii() );
                    QCopChannel::send( "QPE/IME", "switchTest()" );
                }
                return TRUE;
            }
        } else {
            str = "";
        }
    }
    if ( unicode == Qt::Key_Backspace || unicode == Qt::Key_Space || unicode == Qt::Key_Enter )
        return FALSE;
    if ( isVisible() )
        hide();
    return FALSE;
}

void russInput::hide()
{
    if ( isVisible() ) {
        releasePics( TRUE );
        QCopChannel::send( "QPE/IMEStatus", "imeHide()" );
    }
    if ( parentWidget() )
        parentWidget()->hide();
    QWidget::hide();
}
