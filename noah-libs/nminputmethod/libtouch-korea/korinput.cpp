/*
 * libtouch-korea.so (NP1501): korInput and korInputQWS (korinput.h).
 * Reconstructed from the vendor binary. The definitions are in the vendor's .text
 * order (but for korInputQWS::reset(), first here: the static initialiser is named
 * after the file's first function); gcc 4.1 emits them in another order (its
 * call-graph walk; np1501 notes 43), a layout residue.
 *
 * "Residue" comments mark the functions that still compile differently from the
 * vendor's (strict disassembly diff).
 */
#include "korinput.h"
#include "keywidget.h"
#include "nmime_korea.h"

#include <qpe/qpeapplication.h>
#include <qtextcodec.h>
#include <qcopchannel_qws.h>

#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// The picture name suffix and the number of candidate slots per screen flag. There are no
// pictures of their own for the wide layout.
static const char *s_pcScreenFlag[] = { "", "" };
static const int s_aMaxCountPerpage[] = { 1, 1 };

static QRect r_arrow[4];        // [0] page-up and [1] page-down key areas (no such keys)
static char acPinyin[20];       // the keys typed (the engine's), as text
static char acResult[20];       // the engine's result: UTF-16LE syllables

static korInputQWS *input_qws;
static korInput *inputUI;

void korInputQWS::reset()
{
    if ( inputUI )
        inputUI->resetState();
}

bool korInputQWS::filter( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat )
{
    bool ret = FALSE;
    if ( inputUI )
        ret = inputUI->filter( unicode, keycode, modifiers, isPress, autoRepeat );
    return ret;
}

// The key under (x, y): entries 2.. of the key map, enabled ones only; 0 if none.
// Residue: a constant hoisted differently and an `andi` on the return value (8 lines;
// the same as in the other plugins).
ushort korInput::CheckClickArea( int x, int y )
{
    for ( T_NMSoftKeymap *k = m_pKeymap + 2; k->key != 0xffff; k++ ) {
        if ( k->enabled && x >= k->rect.left() && x <= k->rect.right()
             && y >= k->rect.top() && y <= k->rect.bottom() )
            return k->key;
    }
    return 0;
}

void korInput::mouseMoveEvent( QMouseEvent * )
{
}

void korInput::keyPressEvent( QKeyEvent * )
{
}

void korInput::slotUpdate( int )
{
}

// No keyWidget bar in this plugin.
bool korInput::callKeyInputWidget( int, int, int, bool, bool )
{
    return FALSE;
}

// The same as acceptByImeEngine() (not used).
int korInput::acceptByImeEngine2( ushort key, bool isPress )
{
    if ( !isPress ) {
        if ( ( key >= 'a' && key <= 'z' ) || ( key >= 'A' && key <= 'Z' ) )
            return TRUE;
        return key == Qt::Key_Backspace;
    }
    if ( ( key >= 'a' && key <= 'z' ) || ( key >= 'A' && key <= 'Z' ) || key == Qt::Key_Backspace ) {
        if ( key == Qt::Key_Backspace ) {
            if ( acPinyin[0] == 0 )
                return FALSE;
            emit signalSearchByPinyin( Qt::Key_Backspace );
            return TRUE;
        }
        emit signalSearchByPinyin( key );
        return TRUE;
    }
    return FALSE;
}

// A key of the touch keyboard: letters and, with keys typed, Backspace go to the engine
// on the press, and are swallowed on the release.
bool korInput::acceptByImeEngine( ushort key, bool isPress )
{
    if ( !isPress ) {
        if ( ( key >= 'a' && key <= 'z' ) || ( key >= 'A' && key <= 'Z' ) )
            return TRUE;
        return key == Qt::Key_Backspace;
    }
    if ( ( key >= 'a' && key <= 'z' ) || ( key >= 'A' && key <= 'Z' ) || key == Qt::Key_Backspace ) {
        if ( key == Qt::Key_Backspace ) {
            if ( acPinyin[0] == 0 )
                return FALSE;
            emit signalSearchByPinyin( Qt::Key_Backspace );
            return TRUE;
        }
        emit signalSearchByPinyin( key );
        return TRUE;
    }
    return FALSE;
}

void korInput::resizeEvent( QResizeEvent *e )
{
    QWidget::resizeEvent( e );
}

// A key of the touch keyboard: to the engine (by its character), otherwise to the
// server.
void korInput::sendKeyEvent( ushort unicode, ushort keycode, ushort modifiers, bool isPress, bool autoRepeat )
{
    if ( !acceptByImeEngine( unicode, isPress ) )
        QWSServer::sendKeyEvent( unicode, keycode, modifiers, isPress, autoRepeat );
}

// Deletes the key pictures (shared by consecutive entries); `full` also drops the
// paint buffer.
void korInput::releasePics( bool full )
{
    QPixmap *last = 0;
    for ( int i = 0; m_pKeymap[i].key != 0xffff; i++ ) {
        QPixmap *pm = m_pKeymap[i].pm[0];
        if ( pm != last ) {
            delete pm;
            delete m_pKeymap[i].pm[1];
            delete m_pKeymap[i].pm[2];
        }
        last = pm;
        m_pKeymap[i].pm[0] = 0;
        m_pKeymap[i].pm[1] = 0;
        m_pKeymap[i].pm[2] = 0;
    }
    if ( full ) {
        m_painter.end();
        m_buffer.resize( 0, 0 );
    }
}

void korInput::initKeyEngine()
{
    Kor_InitDataEngine();
}

// Draws one key on the widget (not on `p`): the syllable in its slot (highlighted while
// pressed or picked), a disabled key grayed out, the others up or down.
// Residue: register allocation/spill choice (351 lines; as in the other plugins).
void korInput::drawKeyPixmap( QPainter *p, T_NMSoftKeymap *k )
{
    if ( k == 0 || m_pKeymap->pm[0] == 0 )
        return;
    QPainter painter( this );
    ushort key = k->key;
    if ( (ushort)( key - KEY_CAND0 ) < 8 ) {
        int index = key - KEY_CAND0;
        if ( index < (int)m_candList.count() ) {
            if ( !k->pressed && index != m_selected ) {
                if ( k->rect.isValid() ) {
                    painter.drawPixmap( k->rect.x(), k->rect.y(), *k->pm[1], k->rect.x(), k->rect.y(),
                                        k->rect.width(), k->rect.height() );
                    painter.drawText( k->rect.x(), k->rect.y() + 19, m_candList[index + m_pageStart] );
                }
            } else {
                QPen pen( p->pen() );
                painter.setPen( Qt::white );
                painter.fillRect( k->rect.x(), k->rect.y(), k->rect.width(), k->rect.height(),
                                  QBrush( QColor( 0x22, 0x5a, 0xa8 ) ) );
                painter.drawText( k->rect.x(), k->rect.y() + 19, m_candList[index + m_pageStart] );
                painter.setPen( pen );
            }
        }
    } else if ( (ushort)( key - KEY_FUNC ) > 7 ) {
        if ( !k->enabled ) {
            painter.drawPixmap( k->rect.x(), k->rect.y(), *k->pm[2], k->rect.x(), k->rect.y(),
                                k->rect.width(), k->rect.height() );
        } else {
            QPixmap *pm;
            if ( !k->toggled && !k->pressed )
                pm = k->pm[1];
            else
                pm = k->pm[0];
            painter.drawPixmap( k->rect.x(), k->rect.y(), *pm, k->rect.x(), k->rect.y(),
                                k->rect.width(), k->rect.height() );
        }
    }
}

// Shift on or off: the keys without a doubled letter disabled or put back, and all keys
// drawn again.
void korInput::setUpBarsChars( bool on )
{
    if ( on ) {
        for ( int i = 0; i < KEYS_DIFF; i++ ) {
            m_pKeymap[i + 2].key = 0;
            m_pKeymap[i + 2].enabled = FALSE;
        }
    } else {
        for ( int i = 0; i < KEYS_DIFF; i++ ) {
            m_pKeymap[i + 2].key = s_tKeymap_trans_diff[i].key;
            m_pKeymap[i + 2].enabled = TRUE;
        }
    }
    for ( int i = 2; m_pKeymap[i].key != 0xffff; i++ )
        drawKeyPixmap( 0, &m_pKeymap[i] );
}

// Residue: the loop test's compare operand order (2 lines).
void korInput::toggleKey( ushort key, bool on )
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

// The keyboard picture and all the keys.
void korInput::DrawKeyboard( QPainter &p )
{
    if ( m_pKeymap->pm[0] == 0 )
        return;
    QPixmap pix;
    QPainter painter( this );
    painter.fillRect( 0, 0, width(), height(), QBrush( Qt::white ) );
    painter.drawPixmap( 0, 0, *m_pKeymap->pm[1] );
    for ( int i = 2; m_pKeymap[i].key != 0xffff; i++ )
        drawKeyPixmap( &p, &m_pKeymap[i] );
}

// The key under the pen drawn down (not the page keys).
// Residue: compare operand order in the key search (2 lines).
void korInput::InvertSelectArea()
{
    if ( m_pressedKey == 0 )
        return;
    if ( m_pressedKey == KEY_PAGEUP || m_pressedKey == KEY_PAGEDOWN )
        return;
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
        if ( m_pressedKey == m_pKeymap[i].key ) {
            m_pKeymap[i].pressed = TRUE;
            drawKeyPixmap( &m_keyPainter, &m_pKeymap[i] );
            break;
        }
    }
}

// The candidate slot without a candidate does not take the pen.
void korInput::mousePressEvent( QMouseEvent *e )
{
    ushort key = CheckClickArea( e->x(), e->y() );
    switch ( key ) {
    case KEY_CAND0:     case KEY_CAND0 + 1: case KEY_CAND0 + 2: case KEY_CAND0 + 3:
    case KEY_CAND0 + 4: case KEY_CAND0 + 5: case KEY_CAND0 + 6: case KEY_CAND0 + 7:
        if ( key - KEY_CAND0 < (int)m_candList.count() ) {
            m_pressedKey = key;
            if ( key != 0 )
                InvertSelectArea();
        } else {
            m_pressedKey = 0;
        }
        break;
    default:
        m_pressedKey = key;
        if ( key != 0 )
            InvertSelectArea();
        break;
    }
}

// The key let go: drawn up again.
// Residue: compare operand order in the key search (2 lines).
void korInput::UnInvertSelectArea()
{
    if ( m_pressedKey == 0 )
        return;
    if ( m_pressedKey == KEY_PAGEUP || m_pressedKey == KEY_PAGEDOWN )
        return;
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
        if ( m_pressedKey == m_pKeymap[i].key ) {
            m_pKeymap[i].pressed = FALSE;
            drawKeyPixmap( &m_keyPainter, &m_pKeymap[i] );
            break;
        }
    }
}

// The hardware keys (through korInputQWS). F2 (released) switches input methods (or
// shows one); with the keyboard up, any other key but Space hides it (and goes on to the
// focus widget). Vendor quirk kept: the characters are compared with key codes, so
// Backspace and Enter hide the keyboard too.
bool korInput::filter( int unicode, int keycode, int, bool isPress, bool )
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
    if ( unicode == Qt::Key_Backspace || unicode == Qt::Key_Space || unicode == Qt::Key_Enter )
        return FALSE;
    if ( isVisible() )
        hide();
    return FALSE;
}

// Residue: register coalescing in the inlined QStringList destructors (D0 88, D1 71
// lines; which of D0/D1/D2 match follows the rest of the file).
korInput::~korInput()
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
    for ( int i = 0; i < KEYS_DIFF; i++ ) {
        m_pKeymap[i + 2].key = s_tKeymap_trans_diff[i].key;
        m_pKeymap[i + 2].enabled = TRUE;
    }
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
        if ( m_pKeymap[i].key == Qt::Key_Shift ) {
            m_pKeymap[i].toggled = FALSE;
            break;
        }
    }
    releasePics( FALSE );
    Kor_UninitDataEngine();
}

// Loads the key pictures pics/np1000/inputmethod/korea_{lower,upper}_{down,up,
// gray}.png into entry 0 and shares them with all keys; finds the special keys; sizes the
// paint buffer.
// Residue: a .bss offset (r_arrow), 1 instruction.
void korInput::initPics()
{
    releasePics( FALSE );
    QString dir = QPEApplication::qpeDir();
    dir += "pics/np1000/inputmethod/";
    QString path( dir );
    if ( m_modifiers & 0x1024 ) {
        if ( m_modifiers & 8 )
            path += "korea_lower";
        else
            path += "korea_upper";
    } else {
        if ( m_modifiers & 8 )
            path += "korea_upper";
        else
            path += "korea_lower";
    }
    path += s_pcScreenFlag[m_screenFlag];
    m_pKeymap->pm[0] = new QPixmap( path + "_down.png" );
    m_pKeymap->pm[1] = new QPixmap( path + "_up.png" );
    m_pKeymap->pm[2] = new QPixmap( path + "_gray.png" );
    QPixmap *down = m_pKeymap->pm[0];
    QPixmap *up = m_pKeymap->pm[1];
    QPixmap *gray = m_pKeymap->pm[2];
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
        m_pKeymap[i].pm[0] = down;
        m_pKeymap[i].pm[1] = up;
        m_pKeymap[i].pm[2] = gray;
        if ( m_pKeymap[i].key == KEY_CAND0 ) {
            m_pCandKey = &m_pKeymap[i];
        } else if ( m_pKeymap[i].key == KEY_FUNC ) {
            m_pFuncKey = &m_pKeymap[i];
        } else if ( m_pKeymap[i].key == KEY_PAGEUP ) {
            r_arrow[0] = m_pKeymap[i].rect;
        } else if ( m_pKeymap[i].key == KEY_PAGEDOWN ) {
            r_arrow[1] = m_pKeymap[i].rect;
        }
    }
    if ( m_buffer.size() != size() ) {
        m_buffer.resize( size() );
        m_painter.begin( &m_buffer );
    }
}

korInput::korInput( QWidget *parent, const char *name, WFlags f )
    : QWidget( parent, name, f )
{
    m_pKeymapList[0] = s_tKeymap_trans;
    m_pKeymap = s_tKeymap_trans;
    m_pKeymapList[1] = s_tKeymap_erect;
    m_keyWidget = 0;
    m_modifiers = 0;
    m_pressedKey = 0;
    m_selected = 0;
    m_pageStart = 0;
    m_pageEnd = 0;
    m_bLianXiang = FALSE;
    m_screenFlag = 0;
    input_qws = new korInputQWS;
    inputUI = this;
    setBackgroundMode( NoBackground );
    setGeometry( m_pKeymap->rect );
    initKeyEngine();
    initPics();
    connect( this, SIGNAL(signalSearchByPinyin(int)), this, SLOT(slotSearchByPinyin(int)) );
    connect( this, SIGNAL(signalSearchByChar(int)), this, SLOT(slotSearchByChar(int)) );
    connect( this, SIGNAL(signalUpdate(int)), this, SLOT(slotUpdate(int)) );
    m_keyPainter.begin( this );
    connect( this, SIGNAL(signalSetUpbars(bool)), this, SLOT(setUpBarsChars(bool)) );
}

// Lays the candidate of the page from m_pageStart out in its slot, from the middle of
// the bar on (as many as fit, 8 apart, at most s_aMaxCountPerpage); unused slots get
// width 0.
// Residue: stack slots and scheduling (38 lines, the same size).
void korInput::updateCandidateRegion()
{
    if ( m_candList.count() == 0 ) {
        m_pageStart = 0;
        m_pageEnd = 0;
        return;
    }
    QRect r = s_tKeymap_trans[1].rect;
    QFontMetrics fm = m_keyPainter.fontMetrics();
    m_pageEnd = m_pageStart;
    QStringList::Iterator it = m_candList.at( m_pageStart );
    int i = 0;
    int x = r.x() + r.width() / 2;
    int y = r.y();
    int h = r.height();
    while ( it != m_candList.end() ) {
        int w = fm.width( m_candList[i + m_pageStart] );
        if ( x + w > r.right() || i >= s_aMaxCountPerpage[m_screenFlag] )
            break;
        m_pCandKey[i].rect.setRect( x, y, w, h );
        ++it;
        w += 8;
        x += w;
        m_pCandKey[i].pressed = FALSE;
        i++;
        m_pageEnd++;
    }
    m_pageEnd--;
    for ( ; i < s_aMaxCountPerpage[m_screenFlag]; i++ ) {
        m_pCandKey[i].pressed = FALSE;
        m_pCandKey[i].rect.setWidth( 0 );
    }
}

// The bar with the syllable.
void korInput::DrawCandidate( QPainter &, bool )
{
    if ( m_pKeymap->pm[0] == 0 )
        return;
    QPainter painter( this );
    QRect r = s_tKeymap_trans[1].rect;
    painter.drawPixmap( r.x(), r.y(), *m_pKeymap->pm[1], r.x(), r.y(), r.width(), r.height() );
    updateCandidateRegion();
    drawKeyPixmap( 0, m_pCandKey );
}

// Shows the engine's state: the syllable being typed in the bar.
// Residue: register coalescing in an inlined QStringList::clear() (20 lines).
void korInput::updateCandidatesBar()
{
    m_pinyinList.clear();
    m_pinyinList.append( QTextCodec::codecForName( "gbk" )->toUnicode( acPinyin ) );
    QString s( QChar( *(ushort *)acResult ) );
    m_candList.clear();
    m_candList.append( QString( QChar( *(ushort *)acResult ) ) );
    m_selected = -1;
    m_pageStart = 0;
    m_pageEnd = 0;
    updateCandidateRegion();
    DrawCandidate( m_keyPainter, TRUE );
}

void korInput::slotSearchByChar( int )
{
    memset( acPinyin, 0, sizeof( acPinyin ) );
    memset( acResult, 0, sizeof( acResult ) );
    m_bLianXiang = TRUE;
    updateCandidatesBar();
}

// A key for the engine; a finished syllable is sent to the focus widget and the new one
// becomes the candidate. Returns 0 (vendor: an int slot).
// Residue: register coalescing in the inlined QStringList::clear() (40 lines).
int korInput::slotSearchByPinyin( int key )
{
    memset( acPinyin, 0, sizeof( acPinyin ) );
    memset( acResult, 0, sizeof( acResult ) );
    int status = 0;
    Kor_keyProc( key, acPinyin, acResult, &status );
    if ( status ) {
        m_candList.clear();
        m_candList.append( QString( QChar( *(ushort *)acResult ) ) );
        QString s = m_candList.first();
        if ( s.at( 0 ).unicode() == 0 )
            return 0;
        qwsServer->sendIMEvent( QWSServer::IMCompose, s, 0, 1 );
        qwsServer->sendIMEvent( QWSServer::IMEnd, s, 1, 0 );
        acResult[0] = acResult[2];
        acResult[1] = acResult[3];
        acResult[2] = 0;
    }
    updateCandidatesBar();
    return 0;
}

// Candidate `index` of the page picked: sent to the focus widget, and the engine starts
// over.
void korInput::candidateClicked( int index )
{
    if ( index < 0 ) {
        if ( m_selected >= 0 )
            m_selected = -1;
        return;
    }
    m_selected = index;
    QString s = m_candList[index + m_pageStart];
    qwsServer->sendIMEvent( QWSServer::IMCompose, s, 0, s.length() );
    qwsServer->sendIMEvent( QWSServer::IMEnd, s, s.length(), 0 );
    Kor_ResteBuffer();
    m_candList.clear();
    updateCandidateRegion();
    DrawCandidate( m_painter, FALSE );
}

// Turns the page (never here: one candidate): the next page starts after the page end,
// the previous one ends before the page start; a page holds the candidates that fit
// between x 90 and 309 (the other plugins' figures).
// Residue: the vendor reloads x from its stack slot for the add (23 lines).
void korInput::leafCandidate( bool next )
{
    int cur = next ? m_pageEnd : m_pageStart;
    QFontMetrics fm = m_keyPainter.fontMetrics();
    int x = 90;
    int n;
    do {
        if ( next ) {
            n = cur + 1;
            if ( n >= (int)m_candList.count() )
                break;
        } else {
            n = cur - 1;
            if ( n < 0 )
                break;
        }
        int w = fm.width( m_candList[n] );
        if ( x + w > 309 )
            break;
        w += 8;
        x += w;
        cur = n;
    } while ( TRUE );
    if ( next ) {
        m_pageStart = m_pageEnd + 1;
        m_pageEnd = cur;
    } else {
        m_pageEnd = m_pageStart - 1;
        m_pageStart = cur;
    }
    updateCandidateRegion();
    DrawCandidate( m_keyPainter, TRUE );
}

void korInput::subCandidatePage()
{
    if ( m_pageStart > 0 )
        leafCandidate( FALSE );
}

void korInput::addCandidatePage()
{
    if ( m_pageEnd + 1 < (int)m_candList.count() )
        leafCandidate( TRUE );
}

void korInput::DrawFunction()
{
    if ( m_pKeymap->pm[0] == 0 )
        return;
    DrawKeyboard( m_painter );
    DrawCandidate( m_painter, TRUE );
    updateCandidatesBar();
}

// A key let go (on the key it went down on): the syllable's slot sends it, as does Space
// while there is one, the hide key hides, Shift toggles; the letters are typed (in upper
// case with Shift, which applies to one key).
// Residue: s0 and s1 swapped and two delay slots (130 lines, the same size).
void korInput::mouseReleaseEvent( QMouseEvent *e )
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
    case KEY_CAND0:     case KEY_CAND0 + 1: case KEY_CAND0 + 2: case KEY_CAND0 + 3:
    case KEY_CAND0 + 4: case KEY_CAND0 + 5: case KEY_CAND0 + 6: case KEY_CAND0 + 7:
        if ( key - KEY_CAND0 < (int)m_candList.count() )
            candidateClicked( key - KEY_CAND0 );
        break;
    case 0x1020:
    case 0x1024:
        if ( key == 0x1020 ) {
            if ( m_modifiers & 8 )
                m_modifiers &= ~8;
            else
                m_modifiers |= 8;
            initPics();
            DrawFunction();
        } else if ( key == 0x1024 ) {
            if ( m_modifiers & 0x1024 )
                m_modifiers &= ~0x1024;
            else
                m_modifiers |= 0x1024;
            initPics();
            DrawFunction();
        }
        toggleKey( 0x1020, m_modifiers & 8 );
        toggleKey( 0x1024, m_modifiers & 0x1024 );
        goto out;
    case KEY_HIDE:
        hide();
        break;
    case KEY_PAGEUP:
        subCandidatePage();
        break;
    case KEY_PAGEDOWN:
        addCandidatePage();
        break;
    default:
        if ( key < 0xf010 ) {
            bool shift = m_modifiers & 0x1024;
            bool reset = FALSE;
            if ( m_modifiers & 8 ) {
                m_modifiers &= ~8;
                initPics();
                toggleKey( 0x1020, FALSE );
                if ( shift )
                    shift = FALSE;
                else
                    shift = TRUE;
                reset = TRUE;
            }
            if ( key == 0xf000 )
                key = '.';
            if ( key == ' ' ) {
                if ( m_candList.count() != 0 ) {
                    candidateClicked( 0 );
                    break;
                }
            }
            ushort keycode = key;
            if ( !shift ) {
                if ( key <= 'Z' ) {
                    if ( key >= 'A' )
                        key += 0x20;
                }
            }
            sendKeyEvent( key, keycode, 0, TRUE, FALSE );
            sendKeyEvent( key, keycode, 0, FALSE, FALSE );
            if ( reset )
                DrawFunction();
        }
        break;
    }
    UnInvertSelectArea();
out:
    emit signalSetUpbars( m_modifiers & 8 );
}

void korInput::paintEvent( QPaintEvent * )
{
    DrawFunction();
}

// Clears the syllable; `full` also resets the keyboard state.
void korInput::HWReset( bool full )
{
    if ( full ) {
        m_pressedKey = 0;
        m_modifiers = 0;
        initPics();
    } else {
        candidateClicked( -1 );
    }
    m_selected = -1;
    m_pageStart = 0;
    m_pageEnd = 0;
    m_bLianXiang = FALSE;
    memset( acPinyin, 0, strlen( acPinyin ) );
    memset( acResult, 0, strlen( acResult ) );
    m_pinyinList.clear();
    m_candList.clear();
    updateCandidateRegion();
}

void korInput::hide()
{
    if ( isVisible() ) {
        releasePics( TRUE );
        QCopChannel::send( "QPE/IMEStatus", "imeHide()" );
    }
    if ( parentWidget() )
        parentWidget()->hide();
    if ( m_keyWidget && m_keyWidget->isVisible() )
        m_keyWidget->hide();
    HWReset( FALSE );
    QWidget::hide();
}

void korInput::show()
{
    if ( !isVisible() ) {
        HWReset( TRUE );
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

void korInput::resetState()
{
    HWReset( TRUE );
    DrawFunction();
}
