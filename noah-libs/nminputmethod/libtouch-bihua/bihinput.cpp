/*
 * libtouch-bihua.so (NP1501): bihInput and bihInputQWS (bihinput.h).
 * Reconstructed from the vendor binary. The definitions are in the vendor's .text
 * order; gcc 4.1 emits them in another order (its call-graph walk; np1501 notes 43),
 * a layout residue.
 *
 * "Residue" comments mark the functions that still compile differently from the
 * vendor's (strict disassembly diff). gcc 4.1's register allocation and scheduling in
 * one function also depend on the declarations and temporaries created for the rest
 * of the file, so small residues remain in functions whose source is the same as
 * libtouch-wubi's or libtouch-bushou's (identical there).
 *
 * Nothing emits signalSearchByChar() in this plugin: slotSearchByChar() is connected
 * but never runs.
 */
#include "bihinput.h"
#include "keywidget.h"
#include "nmime_bihua.h"

#include <qpe/qpeapplication.h>
#include <qpe/resource.h>
// Not used: the vendor's include list had it (with it, gcc 4.1's choices in
// HWReset and the destructors come closer to the vendor's; np1501 notes 43).
#include <qfile.h>
#include <qtextcodec.h>
#include <qcopchannel_qws.h>

#include <stdlib.h>
#include <string.h>

// The picture name suffix and the candidate layout per screen flag.
static const char *s_pcScreenFlag[] = { "", "_e" };
static const int s_aMaxCountPerpage[] = { 9, 9 };  // vendor: 9 on both screens

static QRect r_arrow[4];        // [0] page-up and [1] page-down key areas
static char acPinyin[20];       // the stroke count typed, as text
static char acResult[3072];     // the characters shown, or the prompt (GBK)

static bihInputQWS *input_qws;
static bihInput *inputUI;

void bihInputQWS::reset()
{
    if ( inputUI )
        inputUI->resetState();
}

bool bihInputQWS::filter( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat )
{
    bool ret = FALSE;
    if ( inputUI )
        ret = inputUI->filter( unicode, keycode, modifiers, isPress, autoRepeat );
    return ret;
}

// The key under (x, y): entries 1.. of the key map, enabled ones only; 0 if none.
// Residue: a constant hoisted differently and an `andi` on the return value (8 lines;
// the same as in the other plugins).
ushort bihInput::CheckClickArea( int x, int y )
{
    for ( T_NMSoftKeymap *k = m_pKeymap + 1; k->key != 0xffff; k++ ) {
        if ( k->enabled && x >= k->rect.left() && x <= k->rect.right()
             && y >= k->rect.top() && y <= k->rect.bottom() )
            return k->key;
    }
    return 0;
}

void bihInput::mouseMoveEvent( QMouseEvent * )
{
}

void bihInput::keyPressEvent( QKeyEvent * )
{
}

// Residue: the leading-0 test branches to a block of its own where the vendor's goes to
// the emit path's epilogue (4 lines; two source forms tried).
// A digit or Backspace of the hardware keys (key releases): the stroke count typed is
// kept in acPinyin as text (a leading 0 is ignored); signalSearchByPinyin() looks it
// up, signalUpdate() shows the prompt again when it is erased. 1 if taken.
int bihInput::acceptByImeEngine2( ushort key, bool isPress )
{
    if ( !isPress && ( ( key >= '0' && key <= '9' ) || key == Qt::Key_Backspace ) ) {
        if ( key != Qt::Key_Backspace ) {
            int len = strlen( acPinyin );
            if ( len != 0 || key != '0' ) {
                acPinyin[len] = key;
                emit signalSearchByPinyin( key );
            }
            return 1;
        }
        if ( acPinyin[0] != 0 ) {
            int len = strlen( acPinyin );
            if ( len > 0 )
                len--;
            acPinyin[len] = 0;
            if ( len > 0 ) {
                emit signalSearchByPinyin( Qt::Key_Backspace );
                return 1;
            }
            emit signalUpdate( 0 );
            return 1;
        }
    }
    return 0;
}

// The same for the touch keypad (key presses); releases of those keys are taken too.
bool bihInput::acceptByImeEngine( ushort key, bool isPress )
{
    if ( !isPress ) {
        if ( key >= '0' && key <= '9' )
            return TRUE;
        return key == Qt::Key_Backspace;
    }
    if ( ( key >= '0' && key <= '9' ) || key == Qt::Key_Backspace ) {
        if ( key != Qt::Key_Backspace ) {
            int len = strlen( acPinyin );
            if ( len == 0 && key == '0' )
                return TRUE;
            acPinyin[len] = key;
            emit signalSearchByPinyin( key );
            return TRUE;
        }
        if ( acPinyin[0] == 0 )
            return FALSE;
        int len = strlen( acPinyin );
        if ( len > 0 )
            len--;
        acPinyin[len] = 0;
        if ( len > 0 ) {
            emit signalSearchByPinyin( Qt::Key_Backspace );
            return TRUE;
        }
        emit signalUpdate( 0 );
        return TRUE;
    }
    return FALSE;
}

void bihInput::resizeEvent( QResizeEvent *e )
{
    QWidget::resizeEvent( e );
}

// A key of the touch keyboard: to the engine (by its character or its key code),
// otherwise to the server.
void bihInput::sendKeyEvent( ushort unicode, ushort keycode, ushort modifiers, bool isPress, bool autoRepeat )
{
    if ( !acceptByImeEngine( unicode, isPress ) && !acceptByImeEngine( keycode, isPress ) )
        QWSServer::sendKeyEvent( unicode, keycode, modifiers, isPress, autoRepeat );
}

// Deletes the key pictures (shared by consecutive entries); `full` also drops the
// paint buffer.
void bihInput::releasePics( bool full )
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

void bihInput::initKeyEngine()
{
    BIHUA_Initialize();
}

void bihInput::hide()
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

// Candidate `index` of the page picked: sent to the focus widget; then the prompt
// again (signalUpdate -> slotUpdate()). -1 only forgets the slot.
void bihInput::candidateClicked( int index )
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
    emit signalUpdate( 0 );
}

// A hardware key pressed while the keyWidget bar is up: Backspace to the engine;
// a digit picks a candidate of the bar, or (none there) is typed as a stroke count;
// the rest to the bar.
bool bihInput::callKeyInputWidget( int unicode, int keycode, int modifiers, bool, bool autoRepeat )
{
    ushort key = keycode;
    if ( key == Qt::Key_Backspace )
        return acceptByImeEngine2( Qt::Key_Backspace, FALSE );
    if ( key >= '0' && key <= '9' ) {
        int index = m_keyWidget->candidateClicked( key - '0', &m_pageStart );
        if ( index >= 0 ) {
            candidateClicked( index );
            return TRUE;
        }
        return acceptByImeEngine2( key, FALSE );
    }
    // keyWidget::filter() acts on releases only: the press is passed as one.
    return m_keyWidget->filter( unicode, keycode, modifiers, FALSE, autoRepeat );
}

// Draws one key on the widget (not on `p`): a candidate slot with its candidate
// (highlighted while pressed or picked), a disabled key grayed out, the others up
// or down. Keys 0xf050..0xf057 are not drawn. Vendor quirk kept: the disabled
// picture and frame are one pixel narrower (and the frame lower) than the key.
// Residue: register allocation/spill choice (same structure and frame layout;
// 0x18 bytes longer than the vendor's; libtouch-pinyin's source, the same residue).
void bihInput::drawKeyPixmap( QPainter *p, T_NMSoftKeymap *k )
{
    if ( k == 0 || k->key == 0 || m_pKeymap->pm[0] == 0 )
        return;
    QPainter painter( this );
    ushort key = k->key;
    if ( (ushort)( key - KEY_CAND0 ) < 11 ) {
        int index = key - KEY_CAND0;
        if ( index < (int)m_candList.count() ) {
            if ( !k->pressed && index != m_selected ) {
                if ( k->rect.isValid() ) {
                    painter.drawPixmap( k->rect.x(), k->rect.y(), *k->pm[1], k->rect.x(), k->rect.y(),
                                        k->rect.width(), k->rect.height() );
                    painter.drawText( k->rect.x(), k->rect.y() + 17, m_candList[index + m_pageStart] );
                }
            } else {
                QPen pen( p->pen() );
                painter.setPen( Qt::white );
                painter.fillRect( k->rect.x(), k->rect.y(), k->rect.width(), k->rect.height(),
                                  QBrush( QColor( 0x22, 0x5a, 0xa8 ) ) );
                painter.drawText( k->rect.x(), k->rect.y() + 17, m_candList[index + m_pageStart] );
                painter.setPen( pen );
            }
        }
    } else if ( (ushort)( key - KEY_FUNC ) > 7 ) {
        if ( !k->enabled ) {
            painter.drawPixmap( k->rect.x(), k->rect.y(), Resource::loadPixmap( "public/ime/keyboard_disable_up.png" ),
                                0, 0, k->rect.right() - k->rect.left(), k->rect.height() );
            painter.setPen( QColor( "#797979" ) );
            painter.drawRect( k->rect.x(), k->rect.y(), k->rect.right() - k->rect.left(),
                              k->rect.bottom() - k->rect.top() );
            painter.setPen( Qt::black );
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

// Residue: the loop test's compare operand order (2 lines).
void bihInput::toggleKey( ushort key, bool on )
{
    QPainter p( this );
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
        if ( key == m_pKeymap[i].key ) {
            m_pKeymap[i].pressed = FALSE;
            if ( m_pKeymap[i].toggled != on ) {
                m_pKeymap[i].toggled = on;
                drawKeyPixmap( &p, &m_pKeymap[i] );
            }
            break;
        }
    }
}

// The keyboard picture and the keys, but for the top row (0xf030..0xf05d).
void bihInput::DrawKeyboard( QPainter &p )
{
    if ( m_pKeymap->pm[0] == 0 )
        return;
    QPixmap pix;
    QPainter painter( this );
    painter.fillRect( 0, 0, width(), height(), QBrush( Qt::white ) );
    painter.drawPixmap( 0, 0, *m_pKeymap->pm[1] );
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
        if ( (ushort)( m_pKeymap[i].key - 0xf030 ) < 0x2e )
            continue;
        drawKeyPixmap( &p, &m_pKeymap[i] );
    }
}

// The top row: the candidate slots, the stroke count typed in the prompt box (entry 1),
// and the page arrows (enabled when there is a page before/after; not with a prompt).
void bihInput::DrawCandidate( QPainter &p, bool )
{
    if ( m_pKeymap->pm[0] == 0 )
        return;
    QRect r( r_arrow[0].topLeft(), r_arrow[1].bottomRight() );
    p.drawPixmap( r.x(), r.y(), *m_pCandKey->pm[1], r.x(), r.y(), r.width(), r.height() );
    for ( int i = 0; i < s_aMaxCountPerpage[m_screenFlag]; i++ ) {
        m_pCandKey[i].pressed = FALSE;
        drawKeyPixmap( &p, &m_pCandKey[i] );
    }
    T_NMSoftKeymap *box = m_pKeymap + 1;
    QPainter painter( this );
    painter.drawPixmap( box->rect.x(), box->rect.y(), *box->pm[1], box->rect.x(), box->rect.y(),
                        box->rect.width(), box->rect.height() );
    painter.drawText( box->rect.x(), box->rect.y(), 59, 26, AlignHCenter | AlignVCenter,
                      m_pinyinList.first() );
    if ( !m_bNoCandidates ) {
        if ( m_pageStart > 0 ) {
            T_NMSoftKeymap *k = m_pPageUpKey;
            k->key = KEY_PAGEUP;
            k->enabled = TRUE;
            painter.drawPixmap( k->rect.x(), k->rect.y(), *k->pm[1],
                                k->rect.x(), k->rect.y(),
                                k->rect.width(), k->rect.height() );
        } else {
            T_NMSoftKeymap *k = m_pPageUpKey;
            k->key = 0;
            k->enabled = FALSE;
            painter.drawPixmap( k->rect.x(), k->rect.y(), *k->pm[2],
                                k->rect.x(), k->rect.y(),
                                k->rect.width(), k->rect.height() );
        }
        if ( m_pageEnd + 1 >= (int)m_candList.count() ) {
            T_NMSoftKeymap *k = m_pPageDownKey;
            k->key = 0;
            k->enabled = FALSE;
            painter.drawPixmap( k->rect.x(), k->rect.y(), *k->pm[2],
                                k->rect.x(), k->rect.y(),
                                k->rect.width(), k->rect.height() );
        } else {
            T_NMSoftKeymap *k = m_pPageDownKey;
            k->key = KEY_PAGEDOWN;
            k->enabled = TRUE;
            painter.drawPixmap( k->rect.x(), k->rect.y(), *k->pm[1],
                                k->rect.x(), k->rect.y(),
                                k->rect.width(), k->rect.height() );
        }
    }
}

// Residue: compare operand order in the key search (4 lines).
void bihInput::InvertSelectArea()
{
    if ( m_pressedKey == 0 )
        return;
    QPainter p( this );
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
        if ( m_pressedKey == m_pKeymap[i].key ) {
            m_pKeymap[i].pressed = TRUE;
            drawKeyPixmap( &p, &m_pKeymap[i] );
            break;
        }
    }
}

// Candidate slots without a candidate do not take the pen.
void bihInput::mousePressEvent( QMouseEvent *e )
{
    ushort key = CheckClickArea( e->x(), e->y() );
    switch ( key ) {
    case KEY_CAND0:     case KEY_CAND0 + 1: case KEY_CAND0 + 2: case KEY_CAND0 + 3:
    case KEY_CAND0 + 4: case KEY_CAND0 + 5: case KEY_CAND0 + 6: case KEY_CAND0 + 7:
    case KEY_CAND0 + 8:
        if ( !m_bNoCandidates && key - KEY_CAND0 < (int)m_candList.count() ) {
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

// Residue: compare operand order in the key search (4 lines).
// The key let go: drawn up again.
void bihInput::UnInvertSelectArea()
{
    if ( m_pressedKey == 0 )
        return;
    QPainter p( this );
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
        if ( m_pressedKey == m_pKeymap[i].key ) {
            m_pKeymap[i].pressed = FALSE;
            drawKeyPixmap( &p, &m_pKeymap[i] );
            break;
        }
    }
}

// Residue: register coalescing in the inlined QStringList destructors (D0 59, D1 51,
// D2 48 lines; which of them match follows the rest of the file).
bihInput::~bihInput()
{
    BIHUA_Uninitialize();
    releasePics( FALSE );
    m_pKeymap[2].key = KEY_PAGEUP;
    m_pKeymap[3].key = KEY_PAGEDOWN;
    if ( input_qws ) {
        delete input_qws;
        input_qws = 0;
        inputUI = 0;
    }
    if ( m_keyWidget ) {
        delete m_keyWidget;
        m_keyWidget = 0;
    }
}

// Residue: one load scheduled differently and the r_arrow .bss offset (6 lines).
// Loads the key pictures pics/np1000/inputmethod/bihua{,_e}_{down,up,gray}.png
// (all four modifier cases name the same pictures) into entry 0 and shares them
// with all keys; finds the special keys; sizes the paint buffer.
void bihInput::initPics()
{
    releasePics( FALSE );
    QString dir = QPEApplication::qpeDir();
    dir += "pics/np1000/inputmethod/";
    QString path( dir );
    if ( m_modifiers & 0x1024 ) {
        if ( m_modifiers & 8 )
            path += "bihua";
        else
            path += "bihua";
    } else {
        if ( m_modifiers & 8 )
            path += "bihua";
        else
            path += "bihua";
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
            m_pPageUpKey = &m_pKeymap[i];
            r_arrow[0] = m_pKeymap[i].rect;
        } else if ( m_pKeymap[i].key == KEY_PAGEDOWN ) {
            m_pPageDownKey = &m_pKeymap[i];
            r_arrow[1] = m_pKeymap[i].rect;
        }
    }
    if ( m_buffer.size() != size() ) {
        m_buffer.resize( size() );
        m_painter.begin( &m_buffer );
    }
}

bihInput::bihInput( QWidget *parent, const char *name, WFlags f )
    : QWidget( parent, name, f )
{
    m_pKeymapList[0] = s_tKeymap_trans;
    m_pKeymap = s_tKeymap_trans;
    m_bNoCandidates = TRUE;
    m_pKeymapList[1] = s_tKeymap_erect;
    m_keyWidget = 0;
    m_modifiers = 0;
    m_pressedKey = 0;
    m_selected = 0;
    m_pageStart = 0;
    m_pageEnd = 0;
    m_bLianXiang = FALSE;
    m_pPageUpKey = 0;
    m_pPageDownKey = 0;
    m_screenFlag = 0;
    input_qws = new bihInputQWS;
    inputUI = this;
    setBackgroundMode( NoBackground );
    setGeometry( m_pKeymap->rect );
    initKeyEngine();
    initPics();
    connect( this, SIGNAL(signalSearchByPinyin(int)), this, SLOT(slotSearchByPinyin(int)) );
    connect( this, SIGNAL(signalSearchByChar(int)), this, SLOT(slotSearchByChar(int)) );
    connect( this, SIGNAL(signalUpdate(int)), this, SLOT(slotUpdate(int)) );
    QPainter p( this );
    p.begin( this );
}

// Residue: register allocation in the page loop (106 lines; as in libtouch-bushou). The vendor's
// second loop loads s_aMaxCountPerpage's address from a constant-pool word in
// .data.rel.ro (8 bytes with padding), which ours does not emit; that shifts .data,
// .got and .bss by 16 bytes.
// Lays the candidates of the page from m_pageStart out in the candidate slots (as
// many as fit between x 89 and 235, at most s_aMaxCountPerpage); the unused slots get
// width 0.
void bihInput::updateCandidateRegion()
{
    if ( m_candList.count() == 0 ) {
        m_pageStart = 0;
        m_pageEnd = 0;
        return;
    }
    QPainter p( this );
    QFontMetrics fm = p.fontMetrics();
    m_pageEnd = m_pageStart;
    QStringList::Iterator it = m_candList.at( m_pageStart );
    int i = 0;
    int x = 89;
    while ( it != m_candList.end() ) {
        int w = fm.width( m_candList[i + m_pageStart] );
        if ( x + w > 235 || i >= s_aMaxCountPerpage[m_screenFlag] )
            break;
        m_pCandKey[i].rect.setRect( x - 40, 6, w, 17 );
        ++it;
        m_pCandKey[i].pressed = FALSE;
        i++;
        m_pageEnd++;
        x += w;
    }
    m_pageEnd--;
    for ( ; i < s_aMaxCountPerpage[m_screenFlag]; i++ ) {
        m_pCandKey[i].pressed = FALSE;
        m_pCandKey[i].rect.setWidth( 0 );
    }
}

// Residue: register coalescing in the inlined QStringList::clear()s (113 lines).
// The candidates of acResult: one per character, or (`whole`: the prompt) the whole
// string as one entry that cannot be picked. With the keyWidget bar up they go there;
// with nothing typed the bar shows the 笔画 title, a prompt and the common characters.
void bihInput::updateCandidatesBar( bool whole )
{
    m_pinyinList.clear();
    m_pinyinList.append( QTextCodec::codecForName( "gbk" )->toUnicode( acPinyin ) );
    if ( acPinyin[0] == 0 && m_keyWidget && m_keyWidget->isVisible() ) {
        memset( acResult, 0, sizeof( acResult ) );
        whole = FALSE;
        strcpy( acResult, "的一不是了可我人有" );
    }
    QString cands;
    m_candList.clear();
    cands = QTextCodec::codecForName( "gbk" )->toUnicode( acResult );
    int n = cands.length();
    if ( !whole ) {
        m_bNoCandidates = FALSE;
        for ( int i = 0; i < n; i++ )
            m_candList.append( QString( cands.at( i ) ) );
    } else {
        m_candList.append( cands );
    }
    m_selected = -1;
    m_pageStart = 0;
    m_pageEnd = 0;
    QPainter p( this );
    if ( m_keyWidget && m_keyWidget->isVisible() ) {
        m_keyWidget->setPromoteString( m_pinyinList.first() );
        m_keyWidget->setCandidates( cands, FALSE );
        if ( acPinyin[0] == 0 ) {
            m_keyWidget->setTitle( QTextCodec::codecForName( "gbk" )->toUnicode( "笔画" ) );
            m_keyWidget->setPromoteString( QTextCodec::codecForName( "gbk" )->toUnicode( "请输入汉字笔画数" ) );
            m_keyWidget->setCandidates( QTextCodec::codecForName( "gbk" )->toUnicode( "的一不是了可我人有" ), FALSE );
        }
        m_keyWidget->repaint();
        return;
    }
    updateCandidateRegion();
    DrawCandidate( p, TRUE );
}

// The prompt "请输入笔画数:" as the one (unpickable) entry; nothing typed.
void bihInput::slotUpdate( int )
{
    strcpy( acResult, "请输入笔画数:" );
    memset( acPinyin, 0, sizeof( acPinyin ) );
    m_bNoCandidates = TRUE;
    updateCandidatesBar( TRUE );
}

void bihInput::DrawFunction()
{
    if ( m_pKeymap->pm[0] == 0 )
        return;
    DrawKeyboard( m_painter );
    DrawCandidate( m_painter, TRUE );
    slotUpdate( 0 );
}

void bihInput::paintEvent( QPaintEvent * )
{
    DrawFunction();
}

// After a pick: nothing typed, no candidates (m_bLianXiang set: vendor quirk kept,
// nothing reads it).
void bihInput::slotSearchByChar( int )
{
    memset( acPinyin, 0, sizeof( acPinyin ) );
    memset( acResult, 0, sizeof( acResult ) );
    m_bLianXiang = TRUE;
    updateCandidatesBar( FALSE );
}

// The stroke count typed (acPinyin) changed: the characters with that many strokes,
// or (36 and more) the prompt again. The key is not used; the QPainter is not used
// (vendor quirk kept). Returns 0 (vendor: an int slot).
int bihInput::slotSearchByPinyin( int )
{
    QPainter p( this );
    memset( acResult, 0, sizeof( acResult ) );
    QString s( acPinyin );
    if ( s.toInt() >= 36 ) {
        memset( acPinyin, 0, sizeof( acPinyin ) );
        memset( acResult, 0, sizeof( acResult ) );
        emit signalUpdate( 0 );
    } else {
        BIHUA_GetCharsByStrokeCnt( s.toInt(), acResult );
        m_bLianXiang = FALSE;
        updateCandidatesBar( FALSE );
    }
    return 0;
}

// The hardware keys (through bihInputQWS). F2 (released) switches input methods
// (or shows one); a digit typed with the keyboard up brings up the keyWidget bar
// instead; while the bar is up, keys go to callKeyInputWidget().
bool bihInput::filter( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat )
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
                m_keyWidget = new keyWidget( 0, "keyinput", 0x2001810, 1 );
            hide();
            m_keyWidget->setTitle( QTextCodec::codecForName( "gbk" )->toUnicode( "笔画" ) );
            m_keyWidget->setPromoteString( QTextCodec::codecForName( "gbk" )->toUnicode( "请输入汉字笔画数" ) );
            m_keyWidget->setCandidates( QTextCodec::codecForName( "gbk" )->toUnicode( "的一不是了可我人有" ), FALSE );
            memset( acResult, 0, sizeof( acResult ) );
            strcpy( acResult, "的一不是了可我人有" );
            updateCandidatesBar( FALSE );
            m_keyWidget->show();
            return TRUE;
        }
        return FALSE;
    }
    if ( m_keyWidget && m_keyWidget->isVisible() && isPress )
        return callKeyInputWidget( unicode, keycode, modifiers, isPress, autoRepeat );
    return FALSE;
}

// Turns the page: the next page starts after the page end, the previous one ends
// before the page start; a page holds the candidates that fit between x 89 and 235.
void bihInput::leafCandidate( bool next )
{
    int cur = next ? m_pageEnd : m_pageStart;
    QPainter p( this );
    QFontMetrics fm = p.fontMetrics();
    int x = 89;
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
        x += fm.width( m_candList[n] );
        if ( x > 235 )
            break;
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
    DrawCandidate( p, TRUE );
}

void bihInput::subCandidatePage()
{
    if ( m_pageStart > 0 )
        leafCandidate( FALSE );
}

void bihInput::addCandidatePage()
{
    if ( m_pageEnd + 1 < (int)m_candList.count() )
        leafCandidate( TRUE );
}

// Clears the stroke count and the candidates; `full` also resets the keyboard state.
void bihInput::HWReset( bool full )
{
    if ( full ) {
        m_pressedKey = 0;
        m_modifiers = 0;
        initPics();
        m_pKeymap[2].key = KEY_PAGEUP;
        m_pKeymap[3].key = KEY_PAGEDOWN;
    } else {
        candidateClicked( -1 );
    }
    m_selected = -1;
    m_bNoCandidates = TRUE;
    m_pageStart = 0;
    m_pageEnd = 0;
    m_bLianXiang = FALSE;
    memset( acPinyin, 0, strlen( acPinyin ) );
    memset( acResult, 0, strlen( acResult ) );
    m_pinyinList.clear();
    m_candList.clear();
    updateCandidateRegion();
}

void bihInput::show()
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

// A key let go (on the key it went down on): candidate slots pick, the arrows
// page, the hide key hides; the keyboard keys are typed (lower case unless shifted;
// a toggled modifier applies to one key).
void bihInput::mouseReleaseEvent( QMouseEvent *e )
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
    case KEY_CAND0 + 8:
        if ( !m_bNoCandidates && key - KEY_CAND0 < (int)m_candList.count() )
            candidateClicked( key - KEY_CAND0 );
        break;
    case 0x1020:
    case 0x1024:
        // The shift (0x1020) and caps (0x1024) keys, which this keyboard has not:
        // toggle the modifier, start over keeping it, and redraw.
        if ( key == 0x1020 ) {
            if ( m_modifiers & 8 )
                m_modifiers &= ~8;
            else
                m_modifiers |= 8;
            ushort modifiers = m_modifiers;
            HWReset( TRUE );
            m_modifiers = modifiers;
            initPics();
            DrawFunction();
        } else if ( key == 0x1024 ) {
            if ( m_modifiers & 0x1024 )
                m_modifiers &= ~0x1024;
            else
                m_modifiers |= 0x1024;
            ushort modifiers = m_modifiers;
            HWReset( TRUE );
            m_modifiers = modifiers;
            initPics();
            DrawFunction();
        }
        toggleKey( 0x1020, m_modifiers & 8 );
        toggleKey( 0x1024, m_modifiers & 0x1024 );
        return;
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
            ushort keycode = key;
            ushort unicode = keycode;
            if ( !shift ) {
                if ( key <= 'Z' ) {
                    if ( key >= 'A' )
                        unicode = key + 0x20;
                }
            }
            sendKeyEvent( unicode, keycode, 0, TRUE, FALSE );
            sendKeyEvent( unicode, keycode, 0, FALSE, FALSE );
            if ( reset ) {
                HWReset( FALSE );
                DrawFunction();
            }
        }
        break;
    }
    UnInvertSelectArea();
}

void bihInput::resetState()
{
    HWReset( TRUE );
    DrawFunction();
    emit signalUpdate( 0 );
}
