/*
 * libtouch-symbol.so (NP1501): symbInput and symbInputQWS (symbinput.h). Reconstructed
 * from the vendor binary. The definitions are in the vendor's .text order (but for
 * symbInputQWS::reset(), first here: the static initialiser is named after the file's
 * first function).
 *
 * "Residue" comments mark the functions that still compile differently from the
 * vendor's (strict disassembly diff).
 */
#include "symbinput.h"
#include "keywidget.h"

#include <qpe/qpeapplication.h>
#include <qcopchannel_qws.h>
#include <qtextcodec.h>

#include <stdio.h>

// The picture name suffix per screen flag.
static const char *s_pcScreenFlag[] = { "", "_e" };

// The symbols of the candidate bar. This file is in GBK, as the string is in the vendor's
#define SYMBOLS "!@#$%^&*()-+~`[]{}:;'\"<>,.?/\\|_√×÷◎※≈№⊙±≤≥！＃￥％‘’＊（）－＋〖〗【】『』：；“”〈〉，。？／、…—＝☆★○●◇◆↓↑←→"

static symbInputQWS *input_qws;
static symbInput *inputUI;

void symbInputQWS::reset()
{
    if ( inputUI )
        inputUI->resetState();
}

bool symbInputQWS::filter( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat )
{
    bool ret = FALSE;
    if ( inputUI )
        ret = inputUI->filter( unicode, keycode, modifiers, isPress, autoRepeat );
    return ret;
}

// The key under (x, y), enabled ones only; 0 if none.
// Residue: a constant hoisted differently and an `andi` on the return value (8 lines;
// the same as in the other plugins).
ushort symbInput::CheckClickArea( int x, int y )
{
    for ( T_NMSoftKeymap *k = m_pKeymap + 1; k->key != 0xffff; k++ ) {
        if ( k->enabled && x >= k->rect.left() && x <= k->rect.right()
             && y >= k->rect.top() && y <= k->rect.bottom() )
            return k->key;
    }
    return 0;
}

void symbInput::mouseMoveEvent( QMouseEvent * )
{
}

void symbInput::keyPressEvent( QKeyEvent * )
{
}

void symbInput::screenFormatUpdate( int )
{
}

// Puts the codes of the second page (Greek and mathematical) or the first into the keys.
void symbInput::slotSwitchQuanjiao( bool on )
{
    if ( m_screenFlag == 1 )
        return;
    T_NMSoftKeymap *k = on ? s_quanjiao : s_banjiao;
    for ( int i = 0; i < KEYS_SYMBOL; i++ )
        m_pKeymap[i + 1].key = k[i].key;
}

void symbInput::resizeEvent( QResizeEvent *e )
{
    QWidget::resizeEvent( e );
}

void symbInput::sendKeyEvent( ushort unicode, ushort keycode, ushort modifiers, bool isPress, bool autoRepeat )
{
    QWSServer::sendKeyEvent( unicode, keycode, modifiers, isPress, autoRepeat );
}

// Draws one key on the widget (not on `p`; only the outline of a disabled key, of which
// there are none, is).
void symbInput::drawKeyPixmap( QPainter *p, T_NMSoftKeymap *k )
{
    if ( !k || !k->key || !m_pKeymap->pm[0] )
        return;
    if ( !k->enabled ) {
        p->setPen( QColor( "#797979" ) );
        p->drawRect( k->rect.x(), k->rect.y(), k->rect.right() - k->rect.left(),
                     k->rect.bottom() - k->rect.top() );
        p->setPen( Qt::black );
        return;
    }
    QPixmap *pm;
    if ( !k->pressed )
        pm = k->pm[1];
    else
        pm = k->pm[0];
    int x = k->rect.x();
    int y = k->rect.y();
    QPainter painter( this );
    painter.drawPixmap( k->rect.x(), k->rect.y(), *pm, x, y, k->rect.width(), k->rect.height() );
}

// Residue: compare operand order in the key search (2 lines).
void symbInput::toggleKey( ushort key, bool on )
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
void symbInput::InvertSelectArea()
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

void symbInput::mousePressEvent( QMouseEvent *e )
{
    ushort key = CheckClickArea( e->x(), e->y() );
    m_pressedKey = key;
    if ( key != 0 )
        InvertSelectArea();
}

// The key let go: drawn up again.
// Residue: compare operand order in the key search (2 lines).
void symbInput::UnInvertSelectArea()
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
void symbInput::DrawKeyboard( QPainter &p )
{
    if ( m_pKeymap->pm[0] == 0 )
        return;
    QPainter painter( this );
    painter.fillRect( 0, 0, width(), height(), QBrush( Qt::white ) );
    painter.drawPixmap( 0, 0, *m_pKeymap->pm[1] );
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ )
        drawKeyPixmap( &p, &m_pKeymap[i] );
}

void symbInput::DrawFunction()
{
    if ( m_pKeymap->pm[0] == 0 ) {
        printf( "----drawFunction: load key-pic fail\n" );
        return;
    }
    DrawKeyboard( m_painter );
}

void symbInput::paintEvent( QPaintEvent * )
{
    DrawFunction();
}

void symbInput::resetState()
{
    DrawFunction();
}

// Deletes the key pictures (shared by consecutive entries); `full` also drops the
// paint buffer.
void symbInput::releasePics( bool full )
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

symbInput::~symbInput()
{
    if ( input_qws ) {
        delete input_qws;
        input_qws = 0;
        inputUI = 0;
    }
    if ( m_keyWidget ) {
        delete m_keyWidget;
        m_keyWidget = 0;
    }
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
        if ( m_pKeymap[i].key == Qt::Key_CapsLock ) {
            m_pKeymap[i].toggled = FALSE;
            break;
        }
    }
    releasePics( FALSE );
    slotSwitchQuanjiao( FALSE );
}

// Sends candidate `index` (over all pages) of the candidate bar.
void symbInput::candidateClicked( int index )
{
    if ( m_candidates.length() == 0 )
        m_candidates = QTextCodec::codecForName( "gbk" )->toUnicode( SYMBOLS );
    if ( index < m_candidates.length() ) {
        QString s( m_candidates[index] );
        qwsServer->sendIMEvent( QWSServer::IMCompose, s, 0, s.length() );
        qwsServer->sendIMEvent( QWSServer::IMEnd, s, s.length(), 0 );
    }
}

// A hardware key pressed while the candidate bar is up: digits pick a candidate, the rest
// goes to the bar.
bool symbInput::callKeyInputWidget( int unicode, int keycode, int modifiers, bool, bool autoRepeat )
{
    ushort key = keycode;
    if ( key >= '0' && key <= '9' ) {
        int start = 0;
        int index = m_keyWidget->candidateClicked( unicode - '0', &start );
        if ( index >= 0 ) {
            candidateClicked( index + start );
            return TRUE;
        }
        return FALSE;
    }
    // keyWidget::filter() acts on releases only: the press is passed as one.
    return m_keyWidget->filter( unicode, keycode, modifiers, FALSE, autoRepeat );
}

// Loads the key pictures pics/np1000/inputmethod/symbol[_upper]_{down,up}.png into
// entry 0 and shares them with all keys; sizes the paint buffer.
void symbInput::initPics()
{
    releasePics( FALSE );
    QString dir = QPEApplication::qpeDir();
    dir += "pics/np1000/inputmethod/";
    QString path( dir );
    if ( m_modifiers & 0x1024 ) {
        if ( m_modifiers & 8 )
            path += "symbol";
        else
            path += "symbol_upper";
    } else {
        if ( m_modifiers & 8 )
            path += "symbol_upper";
        else
            path += "symbol";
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

symbInput::symbInput( QWidget *parent, const char *name, WFlags f )
    : QWidget( parent, name, f ), m_keyWidget( 0 )
{
    m_pKeymapList[0] = s_tKeymap_trans;
    m_pKeymapList[1] = s_tKeymap_erect;
    m_pKeymap = s_tKeymap_trans;
    m_modifiers = 0;
    m_pressedKey = 0;
    m_screenFlag = 0;
    input_qws = new symbInputQWS;
    inputUI = this;
    setBackgroundMode( NoBackground );
    setGeometry( m_pKeymap->rect );
    initPics();
    m_keyPainter.begin( this );
    connect( this, SIGNAL( signalSwitchQuanjiao(bool) ), this, SLOT( slotSwitchQuanjiao(bool) ) );
    m_candidates = "";
}

// A key let go (on the key it went down on): the hide key hides, Caps Lock switches the
// page, the symbols are typed. Vendor leftover: letters would be typed in lower case.
void symbInput::mouseReleaseEvent( QMouseEvent *e )
{
    ushort key = CheckClickArea( e->x(), e->y() );
    if ( m_pressedKey != key ) {
        UnInvertSelectArea();
        m_pressedKey = 0;
        return;
    }
    switch ( key ) {
    case 0:
        break;
    case Qt::Key_Shift:
    case Qt::Key_CapsLock:
        UnInvertSelectArea();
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
        emit signalSwitchQuanjiao( m_modifiers & 0x1024 );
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
            if ( key == Qt::Key_Backspace || key == Qt::Key_Space || key == Qt::Key_Enter ) {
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
    emit signalSwitchQuanjiao( m_modifiers & 0x1024 );
}

// The hardware keys (through symbInputQWS). F2 (released) switches input methods (or shows
// one). With the keyboard up, a digit (pressed) brings up the candidate bar in its place;
// with the bar up, the keys go to it.
bool symbInput::filter( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat )
{
    if ( keycode == Qt::Key_F2 ) {
        if ( !isPress ) {
            if ( isVisible() || ( m_keyWidget && m_keyWidget->isVisible() ) )
                QCopChannel::send( "QPE/IME", "swicthIME()" );
            else
                QCopChannel::send( "QPE/IME", "showInputMethod()" );
            if ( m_keyWidget && m_keyWidget->isVisible() )
                m_keyWidget->hide();
        }
        return TRUE;
    }
    if ( isVisible() ) {
        if ( keycode >= Qt::Key_0 && keycode <= Qt::Key_9 && isPress ) {
            if ( !m_keyWidget )
                m_keyWidget = new keyWidget( 0, "keyinput", 0x2001810, 0 );
            hide();
            m_keyWidget->setCandidates( QTextCodec::codecForName( "gbk" )->toUnicode( SYMBOLS ), FALSE );
            m_keyWidget->show();
            return TRUE;
        }
        return FALSE;
    }
    if ( m_keyWidget && m_keyWidget->isVisible() && isPress )
        return callKeyInputWidget( unicode, keycode, modifiers, isPress, autoRepeat );
    return FALSE;
}

void symbInput::hide()
{
    if ( isVisible() ) {
        releasePics( TRUE );
        QCopChannel::send( "QPE/IMEStatus", "imeHide()" );
    }
    if ( parentWidget() )
        parentWidget()->hide();
    if ( m_keyWidget && m_keyWidget->isVisible() )
        m_keyWidget->hide();
    QWidget::hide();
}

void symbInput::show()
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
    if ( m_keyWidget && m_keyWidget->isVisible() )
        m_keyWidget->hide();
}
