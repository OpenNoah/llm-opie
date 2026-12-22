/*
 * libtouch-wubi.so (NP1501): wubInput and wubInputQWS (wubinput.h).
 * Reconstructed from the vendor binary. The definitions are in the vendor's .text
 * order; gcc 4.1 emits them in another order (its call-graph walk; np1501 notes 43),
 * a layout residue that also swaps acPinyin/acResult in .bss.
 *
 * "Residue" comments mark the functions that still compile differently from the
 * vendor's (strict disassembly diff). gcc 4.1's register allocation and scheduling in
 * one function also depend on the declarations and temporaries created for the rest
 * of the file, so the destructors and updateCandidatesBar (the inlined QStringList
 * teardown) match or not depending on other functions' bodies.
 */
#include "wubinput.h"
#include "keywidget.h"
#include "nmime_wubi.h"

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
static const int s_aMaxCountPerpage[] = { 9, 11 };

static QRect r_arrow[4];        // [0] page-up and [1] page-down key areas
static QRect s_rCandidatesArea[] = { QRect( 89, 3, 195, 17 ), QRect( 21, 7, 199, 18 ) };
static char acPinyin[20];       // the engine's pinyin buffer
static char acResult[1024];     // the engine's candidates (GBK)

static wubInputQWS *input_qws;
static wubInput *inputUI;

void wubInputQWS::reset()
{
}

bool wubInputQWS::filter( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat )
{
    bool ret = FALSE;
    if ( inputUI )
        ret = inputUI->filter( unicode, keycode, modifiers, isPress, autoRepeat );
    return ret;
}

// The key under (x, y): entries 1.. of the key map, enabled ones only; 0 if none.
// Residue: a constant hoisted differently and an `andi` on the return value.
ushort wubInput::CheckClickArea( int x, int y )
{
    for ( T_NMSoftKeymap *k = m_pKeymap + 1; k->key != 0xffff; k++ ) {
        if ( k->enabled && x >= k->rect.left() && x <= k->rect.right()
             && y >= k->rect.top() && y <= k->rect.bottom() )
            return k->key;
    }
    return 0;
}

void wubInput::mouseMoveEvent( QMouseEvent * )
{
}

void wubInput::keyPressEvent( QKeyEvent * )
{
}

void wubInput::screenFormatUpdate( int flag )
{
    if ( (unsigned)flag < 2 && flag != m_screenFlag ) {
        releasePics( TRUE );
        m_pKeymap[2].key = KEY_PAGEUP;
        m_pKeymap[3].key = KEY_PAGEDOWN;
        m_screenFlag = flag != 0;
        m_pKeymap = m_pKeymapList[m_screenFlag];
        setGeometry( m_pKeymap->rect );
        initPics();
    }
}

// A hardware key typed while the keyWidget bar is up (released keys only): a-z and,
// with pinyin typed, Backspace go to the engine.
int wubInput::acceptByImeEngine2( ushort key, bool isPress )
{
    if ( !isPress && ( ( key >= 'a' && key <= 'z' ) || key == Qt::Key_Backspace ) ) {
        if ( key == Qt::Key_Backspace ) {
            if ( acPinyin[0] != 0 ) {
                emit signalSearchByPinyin( Qt::Key_Backspace );
                return 1;
            }
        } else {
            emit signalSearchByPinyin( key );
            return 1;
        }
    }
    return 0;
}

// A key of the touch keyboard: a-z, 0/1/2 (zh/ch/sh) and, with pinyin typed,
// Backspace go to the engine on the press, and are swallowed on the release.
// Residue: block layout (8 bytes shorter than the vendor's; several forms tried).
bool wubInput::acceptByImeEngine( ushort key, bool isPress )
{
    if ( !isPress )
        return ( key >= 'a' && key <= 'z' ) || key == Qt::Key_Backspace
               || key == '0' || key == '1' || key == '2';
    if ( ( key >= 'a' && key <= 'z' ) || key == Qt::Key_Backspace
         || key == '0' || key == '1' || key == '2' ) {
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

void wubInput::slotUpdate( int )
{
    memset( acPinyin, 0, sizeof( acPinyin ) );
    memset( acResult, 0, sizeof( acResult ) );
    NMIME_WbInitAllBuff();
    m_bNoCandidates = TRUE;
    updateCandidatesBar( TRUE );
}

void wubInput::resizeEvent( QResizeEvent *e )
{
    QWidget::resizeEvent( e );
}

void wubInput::sendKeyEvent( ushort unicode, ushort keycode, ushort modifiers, bool isPress, bool autoRepeat )
{
    if ( !acceptByImeEngine( unicode, isPress ) )
        QWSServer::sendKeyEvent( unicode, keycode, modifiers, isPress, autoRepeat );
}

// Deletes the key pictures (shared by consecutive entries); `full` also drops the
// paint buffer.
// Residue: commutative operand order in two instructions (4 lines).
void wubInput::releasePics( bool full )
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

// Lays the candidates of the page from m_pageStart out in the candidate slots (as
// many as fit, at most s_aMaxCountPerpage); the unused slots get width 0.
void wubInput::updateCandidateRegion()
{
    if ( m_candList.count() == 0 ) {
        m_pageStart = 0;
        m_pageEnd = 0;
        return;
    }
    QRect r = s_rCandidatesArea[m_screenFlag];
    QPainter p( this );
    QFontMetrics fm = p.fontMetrics();
    m_pageEnd = m_pageStart;
    QStringList::Iterator it = m_candList.at( m_pageStart );
    int i = 0;
    int x = r.left();
    while ( it != m_candList.end() ) {
        int w = fm.width( m_candList[i + m_pageStart] );
        if ( x + w > r.right() || i >= s_aMaxCountPerpage[m_screenFlag] )
            break;
        m_pCandKey[i].rect.setRect( x + 10, r.top() + 3, w, r.height() );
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

void wubInput::hide()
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

void wubInput::initKeyEngine()
{
    NMIME_WbInitDataEngine();
}

// QPE/PinYinKeyBD charFeedback(QString): a character typed elsewhere; a GBK
// character brings up its associations.
// Residue: scheduling/register choice (`this` in another saved register).
void wubInput::charFeedback( QString str )
{
    if ( str.length() ) {
        QString s = QTextCodec::codecForName( "gbk" )->fromUnicode( str );
        ushort ch = *(const ushort *)s.ascii();
        if ( ( ch & 0xff00 ) && ( ch & 0xff ) )
            emit signalSearchByChar( ch );
    }
}

void wubInput::qcopReceive( const QCString &msg, const QByteArray &data )
{
    QDataStream stream( data, IO_ReadOnly );
    if ( msg == "charFeedback(QString)" ) {
        QString str;
        stream >> str;
        charFeedback( str );
    }
}

// Candidate `index` of the page picked: sent to the focus widget; an association
// moves to the front of the engine's list; the associations of the character
// follow.
void wubInput::candidateClicked( int index )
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

// A hardware key pressed while the keyWidget bar is up: letters and Backspace to
// the engine, digits pick a candidate of the bar, the rest to the bar.
bool wubInput::callKeyInputWidget( int unicode, int keycode, int modifiers, bool, bool autoRepeat )
{
    if ( m_bLianXiang )
        m_bLianXiang = FALSE;
    ushort key = keycode;
    if ( key >= 'A' && key <= 'Z' )
        key += 0x20;
    if ( key >= 'a' && key <= 'z' )
        return acceptByImeEngine2( key, FALSE );
    if ( key == Qt::Key_Backspace )
        return acceptByImeEngine2( Qt::Key_Backspace, FALSE );
    if ( key >= '0' && key <= '9' ) {
        int index = m_keyWidget->candidateClicked( unicode - '0', &m_pageStart );
        if ( index >= 0 )
            candidateClicked( index );
        return TRUE;
    }
    // keyWidget::filter() acts on releases only: the press is passed as one.
    return m_keyWidget->filter( unicode, keycode, modifiers, FALSE, autoRepeat );
}

// Draws one key on the widget (not on `p`): a candidate slot with its candidate
// (highlighted while pressed or picked), a disabled key grayed out, the others up
// or down. Keys 0xf050..0xf057 are not drawn. Vendor quirk kept: the disabled
// picture and frame are one pixel narrower (and the frame lower) than the key.
// Residue: register allocation/spill choice (same structure and frame layout;
// 0x18 bytes longer than the vendor's).
void wubInput::drawKeyPixmap( QPainter *p, T_NMSoftKeymap *k )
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
void wubInput::toggleKey( ushort key, bool on )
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
void wubInput::DrawKeyboard( QPainter &p )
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

// Residue: register allocation (the vendor's frame has one more spill slot; same
// code otherwise).
// The top row: the candidate slots, the pinyin box (entry 1) with the pinyin
// centred, the page arrows (enabled when there is a page that way).
void wubInput::DrawCandidate( QPainter &p, bool )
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
    QPainter painter2( this );
    painter.drawPixmap( box->rect.x(), box->rect.y(), *box->pm[1], box->rect.x(), box->rect.y(),
                        box->rect.width(), box->rect.height() );
    QFontMetrics fm = painter2.fontMetrics();
    painter.drawText( ( box->rect.width() - fm.width( m_pinyinList.first() ) ) / 2 + box->rect.x(), box->rect.y() + 20, m_pinyinList.first() );
}

// Turns the page: the next page starts after the page end, the previous one ends
// before the page start; a page holds the candidates that fit the candidate area.
void wubInput::leafCandidate( bool next )
{
    QRect r = s_rCandidatesArea[m_screenFlag];
    int x = r.left();
    QPainter p( this );
    int cur = next ? m_pageEnd : m_pageStart;
    QFontMetrics fm = p.fontMetrics();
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
        if ( x > r.right() )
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

void wubInput::subCandidatePage()
{
    if ( m_pageStart > 0 )
        leafCandidate( FALSE );
}

void wubInput::addCandidatePage()
{
    if ( m_pageEnd + 1 < (int)m_candList.count() )
        leafCandidate( TRUE );
}

void wubInput::DrawFunction()
{
    if ( m_pKeymap->pm[0] != 0 ) {
        DrawKeyboard( m_painter );
        DrawCandidate( m_painter, TRUE );
    }
}

void wubInput::paintEvent( QPaintEvent * )
{
    DrawFunction();
}

// Residue: the loop test's compare operand order (2 lines).
void wubInput::InvertSelectArea()
{
    QPainter p( this );
    if ( m_pressedKey != 0 ) {
        if ( m_screenFlag == 0 ) {
            if ( m_pressedKey == KEY_PAGEUP ) {
                m_pKeymap[2].pressed = TRUE;
                p.drawPixmap( r_arrow[0].topLeft(), m_pageUpDown );
                return;
            }
            if ( m_pressedKey == KEY_PAGEDOWN ) {
                m_pKeymap[3].pressed = TRUE;
                p.drawPixmap( r_arrow[1].topLeft(), m_pageDownDown );
                return;
            }
        }
        for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
            if ( m_pressedKey == m_pKeymap[i].key ) {
                m_pKeymap[i].pressed = TRUE;
                drawKeyPixmap( &p, &m_pKeymap[i] );
                return;
            }
        }
    }
}

// Candidate slots without a candidate do not take the pen.
void wubInput::mousePressEvent( QMouseEvent *e )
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

// Residue: the loop test's compare operand order (2 lines).
void wubInput::UnInvertSelectArea()
{
    QPainter p( this );
    if ( m_pressedKey != 0 ) {
        if ( m_screenFlag == 0 ) {
            if ( m_pressedKey == KEY_PAGEUP ) {
                if ( m_pageStart > 0 ) {
                    m_pKeymap[2].pressed = FALSE;
                    p.drawPixmap( r_arrow[0].topLeft(), m_pageUpUp );
                    return;
                }
            } else if ( m_pressedKey == KEY_PAGEDOWN && m_pageEnd + 1 < (int)m_candList.count() ) {
                m_pKeymap[3].pressed = FALSE;
                p.drawPixmap( r_arrow[1].topLeft(), m_pageDownUp );
                return;
            }
        }
        for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
            if ( m_pressedKey == m_pKeymap[i].key ) {
                m_pKeymap[i].pressed = FALSE;
                drawKeyPixmap( &p, &m_pKeymap[i] );
                return;
            }
        }
    }
}

// Loads the key pictures pics/np1000/inputmethod/pinyin{,_e}_{down,up,gray}.png
// (all four modifier cases name the same pictures) into entry 0 and shares them
// with all keys; finds the special keys; sizes the paint buffer.
// Residue: the .bss shift (r_arrow) and the load order of one rect copy (6 lines).
void wubInput::initPics()
{
    releasePics( FALSE );
    QString dir = QPEApplication::qpeDir();
    dir += "pics/np1000/inputmethod/";
    QString path( dir );
    if ( m_modifiers & 0x1024 ) {
        if ( m_modifiers & 8 )
            path += "wubi";
        else
            path += "wubi";
    } else {
        if ( m_modifiers & 8 )
            path += "wubi";
        else
            path += "wubi";
    }
    path += s_pcScreenFlag[m_screenFlag];
    m_pKeymap->pm[0] = new QPixmap( path + "_down.png" );
    m_pKeymap->pm[1] = new QPixmap( path + "_up.png" );
    QPixmap *down = m_pKeymap->pm[0];
    QPixmap *up = m_pKeymap->pm[1];
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
        m_pKeymap[i].pm[0] = down;
        m_pKeymap[i].pm[1] = up;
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

wubInput::wubInput( QWidget *parent, const char *name, WFlags f )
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
    input_qws = new wubInputQWS;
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

// Clears the pinyin and the candidates; `full` also the modifiers, the pictures and
// the page arrow keys, otherwise just the picked candidate.
void wubInput::HWReset( bool full )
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
    NMIME_WbInitAllBuff();
    m_pinyinList.clear();
    m_candList.clear();
    updateCandidateRegion();
}

void wubInput::show()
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
void wubInput::mouseReleaseEvent( QMouseEvent *e )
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
    case KEY_CAND0 + 8: case KEY_CAND0 + 9: case KEY_CAND0 + 10:
        if ( !m_bNoCandidates && key - KEY_CAND0 < (int)m_candList.count() )
            candidateClicked( key - KEY_CAND0 );
        break;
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

void wubInput::resetState()
{
    HWReset( TRUE );
    DrawFunction();
}

// Residue: register coalescing in the inlined QStringList destructors (D0/D1/D2).
wubInput::~wubInput()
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
    m_pKeymap[2].key = KEY_PAGEUP;
    m_pKeymap[3].key = KEY_PAGEDOWN;
    releasePics( FALSE );
    NMIME_WbUninitDataEngine();
}

// Residue: register coalescing in the inlined QStringList::clear() loops (95 lines).
// Shows the engine's state: the code typed, the candidates (one entry if `whole`:
// "查无此字"); in the touch keyboard, or in the keyWidget bar while it is up (with no
// code: the most frequent characters).
void wubInput::updateCandidatesBar( bool whole )
{
    m_pinyinList.clear();
    m_pinyinList.append( QTextCodec::codecForName( "gbk" )->toUnicode( acPinyin ) );
    if ( acPinyin[0] == 0 && m_keyWidget && m_keyWidget->isVisible() ) {
        memset( acResult, 0, sizeof( acResult ) );
        whole = FALSE;
        strcpy( acResult, "的一不是了可我人有" );
    }
    QString cands;
    QPainter p( this );
    m_candList.clear();
    cands = QTextCodec::codecForName( "gbk" )->toUnicode( acResult );
    int n = cands.length();
    if ( !whole ) {
        for ( int i = 0; i < n; i++ )
            m_candList.append( QString( cands.at( i ) ) );
    } else {
        m_candList.append( cands );
    }
    m_selected = -1;
    m_pageStart = 0;
    m_pageEnd = 0;
    if ( m_keyWidget && m_keyWidget->isVisible() ) {
        m_keyWidget->setPromoteString( m_pinyinList.first() );
        m_keyWidget->setCandidates( cands, FALSE );
        if ( acPinyin[0] == 0 ) {
            m_keyWidget->setTitle( QTextCodec::codecForName( "gbk" )->toUnicode( "五笔" ) );
            m_keyWidget->setPromoteString( QTextCodec::codecForName( "gbk" )->toUnicode( "请输入五笔或按▼键选择汉字" ) );
            m_keyWidget->setCandidates( QTextCodec::codecForName( "gbk" )->toUnicode( "的一不是了可我人有" ), FALSE );
        }
        if ( m_bLianXiang )
            m_keyWidget->setTitle( QTextCodec::codecForName( "gbk" )->toUnicode( "联想" ) );
        else
            m_keyWidget->setTitle( QTextCodec::codecForName( "gbk" )->toUnicode( "五笔" ) );
        m_keyWidget->repaint();
        return;
    }
    updateCandidateRegion();
    DrawCandidate( p, TRUE );
}

void wubInput::slotSearchByChar( int )
{
}

// Returns 0 (vendor: an int slot).
int wubInput::slotSearchByPinyin( int key )
{
    memset( acPinyin, 0, sizeof( acPinyin ) );
    memset( acResult, 0, sizeof( acResult ) );
    NMIME_WbImeKeyApp( key, acPinyin, acResult );
    m_bLianXiang = FALSE;
    if ( strcmp( "查无此字", acResult ) == 0 )
        m_bNoCandidates = TRUE;
    else
        m_bNoCandidates = FALSE;
    updateCandidatesBar( m_bNoCandidates );
    return 0;
}

// The hardware keys (through wubInputQWS). F2 (released) switches input methods
// (or shows one); a letter typed with the keyboard up brings up the keyWidget bar
// instead; while the bar is up, keys go to callKeyInputWidget().
bool wubInput::filter( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat )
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
        if ( keycode >= Qt::Key_A && keycode <= Qt::Key_Z && isPress ) {
            if ( !m_keyWidget )
                m_keyWidget = new keyWidget( 0, "keyinput", 0x2001810, 1 );
            hide();
            m_keyWidget->setTitle( QTextCodec::codecForName( "gbk" )->toUnicode( "五笔" ) );
            m_keyWidget->setPromoteString( QTextCodec::codecForName( "gbk" )->toUnicode( "请输入五笔或按▼键选择汉字" ) );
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
