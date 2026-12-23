/*
 * libtouch-bushou.so (NP1501): busInput and busInputQWS (businput.h).
 * Reconstructed from the vendor binary. The definitions are in the vendor's .text
 * order; gcc 4.1 emits them in another order (its call-graph walk; np1501 notes 43),
 * a layout residue that also moves acPinyin, ptCurPart and ptParts in .bss and the
 * strings in .rodata.
 *
 * "Residue" comments mark the functions that still compile differently from the
 * vendor's (strict disassembly diff). gcc 4.1's register allocation and scheduling in
 * one function also depend on the declarations and temporaries created for the rest
 * of the file, so small residues remain in functions whose source is the same as
 * libtouch-wubi's (identical there).
 */
#include "businput.h"
#include "keywidget.h"
#include "nmime_bushou.h"

#include <qpe/qpeapplication.h>
#include <qpe/resource.h>
#include <qfile.h>
#include <qtextcodec.h>
#include <qdatastream.h>
#include <qcopchannel_qws.h>

#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// The picture name suffix and the candidate layout per screen flag.
static const char *s_pcScreenFlag[] = { "", "_e" };
static const int s_aMaxCountPerpage[] = { 9, 9 };  // vendor: 9 on both screens

static QRect r_arrow[4];        // [0] page-up and [1] page-down key areas
static QString bushou( "" );    // the radical picked (for the bar prompt)
static char acPinyin[20];       // the stroke counts typed, as text
static char acResult[2532];     // the radicals or characters shown (GBK)
static BushouPart *ptCurPart;   // the radical picked
static BushouPart *ptParts;     // the radicals with that stroke count (new[])

static busInputQWS *input_qws;
static busInput *inputUI;

void busInputQWS::reset()
{
    if ( inputUI )
        inputUI->resetState();
}

bool busInputQWS::filter( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat )
{
    bool ret = FALSE;
    if ( inputUI )
        ret = inputUI->filter( unicode, keycode, modifiers, isPress, autoRepeat );
    return ret;
}

// The key under (x, y): entries 1.. of the key map, enabled ones only; 0 if none.
// Residue: a constant hoisted differently and an `andi` on the return value.
ushort busInput::CheckClickArea( int x, int y )
{
    for ( T_NMSoftKeymap *k = m_pKeymap + 1; k->key != 0xffff; k++ ) {
        if ( k->enabled && x >= k->rect.left() && x <= k->rect.right()
             && y >= k->rect.top() && y <= k->rect.bottom() )
            return k->key;
    }
    return 0;
}

void busInput::mouseMoveEvent( QMouseEvent * )
{
}

void busInput::keyPressEvent( QKeyEvent * )
{
}

void busInput::resizeEvent( QResizeEvent *e )
{
    QWidget::resizeEvent( e );
}

// Deletes the key pictures (shared by consecutive entries); `full` also drops the
// paint buffer.
void busInput::releasePics( bool full )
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

void busInput::initKeyEngine()
{
    BUSHOU_Initialise();
}

// Residue: register allocation and spills (355 lines).
// Draws one key on the widget (not on `p`): a candidate slot with its candidate
// (highlighted while pressed or picked); the other keys up, down or (disabled)
// gray. Keys 0xf050..0xf057 are not drawn.
void busInput::drawKeyPixmap( QPainter *p, T_NMSoftKeymap *k )
{
    if ( k == 0 || k->key == 0 || m_pKeymap->pm[0] == 0 )
        return;
    QPainter painter( this );
    ushort key = k->key;
    if ( (ushort)( key - KEY_CAND0 ) < 9 ) {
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
        QPixmap *pm;
        if ( !k->enabled )
            pm = k->pm[2];
        else if ( !k->toggled && !k->pressed )
            pm = k->pm[1];
        else
            pm = k->pm[0];
        painter.drawPixmap( k->rect.x(), k->rect.y(), *pm, k->rect.x(), k->rect.y(),
                            k->rect.width(), k->rect.height() );
    }
}

// Residue: the loop test's compare operand order (2 lines).
void busInput::toggleKey( ushort key, bool on )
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
void busInput::DrawKeyboard( QPainter &p )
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

// The top row: the candidate slots, the prompt box (entry 1) with the stroke count
// typed centred, and (with candidates) the page arrows, enabled when there is a page
// that way.
void busInput::DrawCandidate( QPainter &p, bool )
{
    if ( m_pKeymap->pm[0] == 0 )
        return;
    QRect r( r_arrow[0].topLeft(), r_arrow[1].bottomRight() );
    p.drawPixmap( r.x(), r.y(), *m_pCandKey->pm[1], r.x(), r.y(), r.width(), r.height() );
    for ( int i = 0; i < s_aMaxCountPerpage[m_screenFlag]; i++ ) {
        m_pCandKey[i].pressed = FALSE;
        drawKeyPixmap( &p, &m_pCandKey[i] );
    }
    QPainter painter( this );
    T_NMSoftKeymap *box = m_pKeymap + 1;
    painter.drawPixmap( box->rect.x(), box->rect.y(), *box->pm[1], box->rect.x(), box->rect.y(),
                        box->rect.width(), box->rect.height() );
    painter.drawText( box->rect.x(), box->rect.y(), 59, 26, AlignHCenter | AlignVCenter,
                      m_pinyinList.first() );
    if ( !m_bNoCandidates ) {
        if ( m_pageStart > 0 ) {
            T_NMSoftKeymap *k = m_pPageUpKey;
            k->enabled = TRUE;
            k->key = KEY_PAGEUP;
            painter.drawPixmap( k->rect.x(), k->rect.y(), *k->pm[1],
                                k->rect.x(), k->rect.y(),
                                k->rect.width(), k->rect.height() );
        } else {
            T_NMSoftKeymap *k = m_pPageUpKey;
            k->enabled = FALSE;
            k->key = 0;
            painter.drawPixmap( k->rect.x(), k->rect.y(), *k->pm[2],
                                k->rect.x(), k->rect.y(),
                                k->rect.width(), k->rect.height() );
        }
        if ( m_pageEnd + 1 >= (int)m_candList.count() ) {
            T_NMSoftKeymap *k = m_pPageDownKey;
            k->enabled = FALSE;
            k->key = 0;
            painter.drawPixmap( k->rect.x(), k->rect.y(), *k->pm[2],
                                k->rect.x(), k->rect.y(),
                                k->rect.width(), k->rect.height() );
        } else {
            T_NMSoftKeymap *k = m_pPageDownKey;
            k->enabled = TRUE;
            k->key = KEY_PAGEDOWN;
            painter.drawPixmap( k->rect.x(), k->rect.y(), *k->pm[1],
                                k->rect.x(), k->rect.y(),
                                k->rect.width(), k->rect.height() );
        }
    }
}

void busInput::DrawFunction()
{
    if ( m_pKeymap->pm[0] != 0 ) {
        DrawKeyboard( m_painter );
        DrawCandidate( m_painter, TRUE );
    }
}

void busInput::paintEvent( QPaintEvent * )
{
    DrawFunction();
}

// Residue: compare operand order in the key search (4 lines).
void busInput::InvertSelectArea()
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
void busInput::mousePressEvent( QMouseEvent *e )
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

// Residue: compare operand order in the key search (2 lines).
void busInput::UnInvertSelectArea()
{
    QPainter p( this );
    if ( m_pressedKey != 0 ) {
        for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
            if ( m_pressedKey == m_pKeymap[i].key ) {
                m_pKeymap[i].pressed = FALSE;
                drawKeyPixmap( &p, &m_pKeymap[i] );
                return;
            }
        }
    }
}

void busInput::hide()
{
    if ( isVisible() ) {
        releasePics( TRUE );
        QCopChannel::send( "QPE/IMEStatus", "imeHide()" );
    }
    if ( parentWidget() )
        parentWidget()->hide();
    QWidget::hide();
}

// Candidate `index` of the page picked. In step 2 it is a radical: its glyph goes to
// acPinyin and the remaining strokes are asked for (step 1). Otherwise the character
// is sent to the focus widget and it starts over (step 0).
void busInput::candidateClicked( int index )
{
    if ( index < 0 ) {
        if ( m_selected >= 0 )
            m_selected = -1;
        return;
    }
    m_selected = index;
    if ( m_state == 2 ) {
        bushou = m_candList[index + m_pageStart];
        m_state = 1;
        memset( acPinyin, 0, sizeof( acPinyin ) );
        ptCurPart = &ptParts[m_selected + m_pageStart];
        memcpy( acPinyin, ptCurPart, 3 );
        emit signalUpdate( m_state );
    } else {
        QString s = m_candList[index + m_pageStart];
        qwsServer->sendIMEvent( QWSServer::IMCompose, s, 0, s.length() );
        qwsServer->sendIMEvent( QWSServer::IMEnd, s, s.length(), 0 );
        m_state = 0;
        memset( acPinyin, 0, sizeof( acPinyin ) );
        emit signalUpdate( m_state );
    }
}

// The remaining stroke count typed (step 1/3): the characters of the radical picked
// with that many more strokes (step 3); out of range, back to step 1.
void busInput::slotSearchByRestCnt( int rest )
{
    QPainter p( this );
    QString s( acPinyin );
    if ( rest < 41 && s.length() < 3 ) {
        memset( acResult, 0, sizeof( acResult ) );
        if ( BUSHOU_GetCharsByRestCount( ptCurPart, rest, acResult ) != 0 ) {
            m_pKeymap[2].key = KEY_PAGEUP;
            m_pKeymap[3].key = KEY_PAGEDOWN;
            m_state = 3;
            emit signalUpdate( m_state );
        } else {
            emit signalUpdate( m_state );
        }
    } else {
        memset( acPinyin, 0, sizeof( acPinyin ) );
        memset( acResult, 0, sizeof( acResult ) );
        m_state = 1;
        emit signalUpdate( m_state );
    }
}

// Residue: s4/s5 swapped, and ptParts' .bss offset (layout).
// The stroke count typed (step 0/2): the radicals with that many strokes into
// ptParts and their glyphs into acResult (step 2); out of range (1..18), back to
// step 0.
void busInput::slotSearchByStrokeCnt( int strokes )
{
    QPainter p( this );
    if ( ptParts ) {
        delete ptParts;         // vendor quirk kept: new[] freed with delete
        ptParts = NULL;
    }
    QString s( acPinyin );
    if ( s.toInt() < 19 && s.toInt() != 0 ) {
        int n = BUSHOU_GetPartNumByStrokeCnt( strokes );
        if ( n < 1 ) {
            memset( acPinyin, 0, sizeof( acPinyin ) );
            emit signalUpdate( m_state );
        } else {
            ptParts = new BushouPart[n];
            memset( ptParts, 0, n * sizeof( BushouPart ) );
            if ( BUSHOU_GetPartByStrokeCount( strokes, ptParts ) < 1 ) {
                memset( acResult, 0, sizeof( acResult ) );
                delete ptParts;
                ptParts = NULL;
                emit signalUpdate( m_state );
            } else {
                // The glyphs as GBK pairs; private ones keep their 0xff prefix.
                char *q = acResult;
                char *g = (char *)ptParts;
                memset( acResult, 0, sizeof( acResult ) );
                while ( *g != 0 ) {
                    if ( *g == (char)0xff ) {
                        memcpy( q, g, 3 );
                        g += sizeof( BushouPart );
                        q += 3;
                    } else {
                        memcpy( q, g, 2 );
                        g += sizeof( BushouPart );
                        q += 2;
                    }
                }
                m_pKeymap[2].key = KEY_PAGEUP;
                m_pKeymap[3].key = KEY_PAGEDOWN;
                m_state = 2;
                emit signalUpdate( m_state );
            }
        }
    } else {
        memset( acPinyin, 0, sizeof( acPinyin ) );
        memset( acResult, 0, sizeof( acResult ) );
        m_state = 0;
        emit signalUpdate( m_state );
    }
}

// A key of the touch keyboard (or a hardware digit/Backspace): digits are typed into
// acPinyin (the stroke count, or in steps 1/3 the remaining strokes) and searched on
// the press; Backspace removes one, or with nothing typed goes back one step.
// Releases of those keys are swallowed. Returns whether the key was taken.
int busInput::acceptByImeEngine( ushort key, bool isPress )
{
    if ( !isPress && ( ( key >= '0' && key <= '9' ) || key == Qt::Key_Backspace ) )
        return 1;
    // The radical's glyph is still in acPinyin (see candidateClicked()).
    if ( ptCurPart && memcmp( acPinyin, ptCurPart, 2 ) == 0 )
        memset( acPinyin, 0, sizeof( acPinyin ) );
    if ( !isPress )
        return 0;
    if ( ( key >= '0' && key <= '9' ) || key == Qt::Key_Backspace ) {
        if ( key != Qt::Key_Backspace ) {
            int len = strlen( acPinyin );
            if ( m_state == 0 && len == 0 && key == '0' )
                return 1;
            acPinyin[len] = key;
            QString s( acPinyin );
            if ( m_state == 2 || m_state == 0 )
                emit signalSearchByStrokeCnt( s.toInt() );
            else
                emit signalSearchByRestCnt( s.toInt() );
            return 1;
        } else {
            if ( acPinyin[0] == 0 ) {
                // Vendor quirk kept: step 1 returns 1, the others 0.
                switch ( m_state ) {
                case 1:
                    m_state = 0;
                    emit signalUpdate( 0 );
                    return 1;
                case 0:
                    return 0;
                case 2:
                    m_state = 0;
                    break;
                case 3:
                    m_state = 1;
                    break;
                }
                emit signalUpdate( m_state );
                return 0;
            }
            int len = strlen( acPinyin );
            if ( len > 0 )
                len--;
            acPinyin[len] = 0;
            QString s( acPinyin );
            if ( len > 0 ) {
                if ( m_state == 0 || m_state == 2 )
                    emit signalSearchByStrokeCnt( s.toInt() );
                else
                    emit signalSearchByRestCnt( s.toInt() );
                return 1;
            }
            switch ( m_state ) {
            case 1:
                m_state = 0;
                break;
            case 0:
                return 0;
            case 2:
                m_state = 0;
                break;
            case 3:
                m_state = 1;
                break;
            }
            emit signalUpdate( m_state );
            return 1;
        }
    }
    return 0;
}

// A hardware key pressed while the keyWidget bar is up: Backspace to the engine;
// a digit picks a candidate of the bar, or (none there) is typed as a stroke count;
// the rest to the bar.
bool busInput::callKeyInputWidget( int unicode, int keycode, int modifiers, bool, bool autoRepeat )
{
    ushort key = keycode;
    if ( key == Qt::Key_Backspace )
        return acceptByImeEngine( Qt::Key_Backspace, TRUE );
    if ( key >= '0' && key <= '9' ) {
        int index = m_keyWidget->candidateClicked( key - '0', &m_pageStart );
        if ( index >= 0 ) {
            candidateClicked( index );
            return TRUE;
        }
        return acceptByImeEngine( key, TRUE );
    }
    // keyWidget::filter() acts on releases only: the press is passed as one.
    return m_keyWidget->filter( unicode, keycode, modifiers, FALSE, autoRepeat );
}

// A key of the touch keyboard: to the engine (by its character or its key code),
// otherwise to the server.
void busInput::sendKeyEvent( ushort unicode, ushort keycode, ushort modifiers, bool isPress, bool autoRepeat )
{
    if ( !acceptByImeEngine( unicode, isPress ) && !acceptByImeEngine( keycode, isPress ) )
        QWSServer::sendKeyEvent( unicode, keycode, modifiers, isPress, autoRepeat );
}

// Residue: register coalescing in the inlined QStringList destructors (D0, D1;
// D2 is identical).
busInput::~busInput()
{
    BUSHOU_Uninitialise();
    m_pKeymap[2].key = KEY_PAGEUP;
    m_pKeymap[3].key = KEY_PAGEDOWN;
    if ( m_keyWidget ) {
        delete m_keyWidget;
        m_keyWidget = 0;
    }
    if ( input_qws ) {
        delete input_qws;
        input_qws = 0;
        inputUI = 0;
    }
    releasePics( FALSE );
}

// Residue: load order around the .bss statics (6 lines).
// Loads the key pictures pics/np1000/inputmethod/bushou{,_e}_{down,up,gray}.png
// (all four modifier cases name the same pictures) into entry 0 and shares them
// with all keys; finds the special keys; sizes the paint buffer.
void busInput::initPics()
{
    releasePics( FALSE );
    QString dir = QPEApplication::qpeDir();
    dir += "pics/np1000/inputmethod/";
    QString path( dir );
    if ( m_modifiers & 0x1024 ) {
        if ( m_modifiers & 8 )
            path += "bushou";
        else
            path += "bushou";
    } else {
        if ( m_modifiers & 8 )
            path += "bushou";
        else
            path += "bushou";
    }
    path += s_pcScreenFlag[m_screenFlag];
    m_pKeymap->pm[0] = new QPixmap( path + "_down.png" );
    m_pKeymap->pm[1] = new QPixmap( path + "_up.png" );
    m_pKeymap->pm[2] = new QPixmap( path + "_gray.png" );
    QPixmap *down = m_pKeymap->pm[0];
    QPixmap *up = m_pKeymap->pm[1];
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
        m_pKeymap[i].pm[0] = down;
        m_pKeymap[i].pm[1] = up;
        m_pKeymap[i].pm[2] = up;        // vendor quirk kept: the gray picture is not shared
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

void busInput::show()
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

busInput::busInput( QWidget *parent, const char *name, WFlags f )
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
    m_state = 0;
    m_pPageUpKey = 0;
    m_pPageDownKey = 0;
    m_screenFlag = 0;
    input_qws = new busInputQWS;
    inputUI = this;
    setBackgroundMode( NoBackground );
    setGeometry( m_pKeymap->rect );
    initKeyEngine();
    initPics();
    connect( this, SIGNAL(signalSearchByPinyin(int)), this, SLOT(slotSearchByPinyin(int)) );
    connect( this, SIGNAL(signalSearchByChar(int)), this, SLOT(slotSearchByChar(int)) );
    connect( this, SIGNAL(signalUpdate(int)), this, SLOT(slotUpdate(int)) );
    connect( this, SIGNAL(signalSearchByStrokeCnt(int)), this, SLOT(slotSearchByStrokeCnt(int)) );
    connect( this, SIGNAL(signalSearchByRestCnt(int)), this, SLOT(slotSearchByRestCnt(int)) );
    QPainter p( this );
    p.begin( this );
    emit signalUpdate( m_state );
}

// Residue: register allocation in the page loop (106 lines). The vendor's
// second loop loads s_aMaxCountPerpage's address from a constant-pool word in
// .data.rel.ro (8 bytes with padding), which ours does not emit; that shifts .data,
// .got and .bss by 16 bytes.
// Lays the candidates of the page from m_pageStart out in the candidate slots (as
// many as fit between x 89 and 235, at most s_aMaxCountPerpage); the unused slots get
// width 0.
void busInput::updateCandidateRegion()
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

// Residue: block placement and QStringList::clear() coalescing (186 lines);
// the case order 0, 2, 1, 3 gives the fewest differences of the 24 orders.
// Shows the state: the stroke count typed and the list in acResult (one entry if
// `whole`: a prompt); in the touch keyboard, or in the keyWidget bar while it is up,
// with a prompt per step (radical picked, remaining strokes typed). Unlike in the other
// keyboards, the candidates here are laid out and drawn in both cases.
void busInput::updateCandidatesBar( bool whole )
{
    m_pinyinList.clear();
    m_pinyinList.append( QTextCodec::codecForName( "gbk" )->toUnicode( acPinyin ) );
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
        switch ( m_state ) {
        case 0:
            m_keyWidget->setTitle( QTextCodec::codecForName( "gbk" )->toUnicode( "部首" ) );
            m_keyWidget->setPromoteString( QTextCodec::codecForName( "gbk" )->toUnicode( "常：请输入汉字部首笔画数" ) );
            m_keyWidget->setCandidates( QString( "" ), FALSE );
            break;
        case 2:
            m_keyWidget->setPromoteString( QTextCodec::codecForName( "gbk" )->toUnicode( "常： " ) + acPinyin );
            m_keyWidget->setCandidates( cands, FALSE );
            break;
        case 1:
            m_keyWidget->setPromoteString( QTextCodec::codecForName( "gbk" )->toUnicode( "常： " ) + bushou
                                           + QTextCodec::codecForName( "gbk" )->toUnicode( " [余]" ) );
            m_keyWidget->setCandidates( cands, TRUE );
            break;
        case 3:
            m_keyWidget->setPromoteString( QTextCodec::codecForName( "gbk" )->toUnicode( "常： " ) + bushou
                                           + QTextCodec::codecForName( "gbk" )->toUnicode( "[余] " )
                                           + QTextCodec::codecForName( "gbk" )->toUnicode( acPinyin ) );
            m_keyWidget->setCandidates( cands, FALSE );
            bushou = "";
            break;
        }
        m_keyWidget->repaint();
    }
    updateCandidateRegion();
    DrawCandidate( p, TRUE );
}

// Shows step `state`'s prompt: 0 the stroke count of the radical, 1 the remaining
// strokes (both as one entry that cannot be picked); otherwise the list in acResult.
void busInput::slotUpdate( int state )
{
    switch ( state ) {
    case 0:
        memset( acPinyin, 0, sizeof( acPinyin ) );
        strcpy( acResult, "请输入部首画数：" );
        m_bNoCandidates = TRUE;
        break;
    case 1:
        strcpy( acResult, "请输入余画数：" );
        m_bNoCandidates = TRUE;
        break;
    default:
        m_bNoCandidates = FALSE;
        break;
    }
    updateCandidatesBar( m_bNoCandidates );
}

void busInput::slotSearchByChar( int )
{
    memset( acPinyin, 0, sizeof( acPinyin ) );
    memset( acResult, 0, sizeof( acResult ) );
    m_bLianXiang = TRUE;
    updateCandidatesBar( FALSE );
}

// Returns 0 (vendor: an int slot).
int busInput::slotSearchByPinyin( int )
{
    memset( acResult, 0, sizeof( acResult ) );
    m_bLianXiang = FALSE;
    updateCandidatesBar( FALSE );
    return 0;
}

// The hardware keys (through busInputQWS). F2 (released) switches input methods
// (or shows one); a digit typed with the keyboard up brings up the keyWidget bar
// instead; while the bar is up, keys go to callKeyInputWidget().
bool busInput::filter( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat )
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
            m_keyWidget->setTitle( QTextCodec::codecForName( "gbk" )->toUnicode( "部首" ) );
            m_keyWidget->setPromoteString( QTextCodec::codecForName( "gbk" )->toUnicode( "常：请输入汉字部首笔画数" ) );
            m_keyWidget->setCandidates( QString( "" ), FALSE );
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
void busInput::leafCandidate( bool next )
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

void busInput::subCandidatePage()
{
    if ( m_pageStart > 0 )
        leafCandidate( FALSE );
}

void busInput::addCandidatePage()
{
    if ( m_pageEnd + 1 < (int)m_candList.count() )
        leafCandidate( TRUE );
}

// Residue: register coalescing in the inlined QStringList::clear()s.
// Clears the candidates and goes back to step 0; `full` also the pressed key and a
// set modifier (pictures reloaded, shift keys let go, page arrow keys restored),
// otherwise just the picked candidate.
void busInput::HWReset( bool full )
{
    if ( full ) {
        m_pressedKey = 0;
        if ( m_modifiers & 0x102c ) {
            m_modifiers = 0;
            initPics();
            toggleKey( 0x1020, FALSE );
            toggleKey( 0x1024, FALSE );
            m_pKeymap[2].key = KEY_PAGEUP;
            m_pKeymap[3].key = KEY_PAGEDOWN;
        }
    } else {
        candidateClicked( -1 );
    }
    m_selected = -1;
    m_pageStart = 0;
    m_pageEnd = 0;
    m_state = 0;
    m_bNoCandidates = TRUE;
    m_bLianXiang = FALSE;
    m_pinyinList.clear();
    m_candList.clear();
    updateCandidateRegion();
}

// A key let go (on the key it went down on): candidate slots pick, the arrows
// page, the hide key hides; the keyboard keys are typed (lower case unless shifted;
// a toggled modifier applies to one key).
void busInput::mouseReleaseEvent( QMouseEvent *e )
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

void busInput::resetState()
{
    HWReset( TRUE );
    DrawFunction();
    emit signalUpdate( m_state );
}
