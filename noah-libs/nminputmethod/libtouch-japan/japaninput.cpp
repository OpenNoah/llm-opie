/*
 * libtouch-japan.so (NP1501): japanInput and japanInputQWS (japaninput.h).
 * Reconstructed from the vendor binary. The definitions are in the vendor's .text
 * order (but for japanInputQWS::reset(), first here: the static initialiser is named
 * after the file's first function); gcc 4.1 emits them in another order (its
 * call-graph walk; np1501 notes 43), a layout residue.
 *
 * "Residue" comments mark the functions that still compile differently from the
 * vendor's (strict disassembly diff).
 *
 * The candidate code (slots, pages, the keyWidget bar) is the other plugins', kept
 * though nothing reaches it here: m_candList is never filled and m_keyWidget never
 * created; nothing emits signalSearchByChar() or signalUpdate().
 */
#include "japaninput.h"
#include "keywidget.h"
#include "nmime_japan.h"

#include <qpe/qpeapplication.h>
#include <qpe/resource.h>
#include <qtextcodec.h>
#include <qcopchannel_qws.h>

#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// The picture name suffix and the candidate layout per screen flag.
static const char *s_pcScreenFlag[] = { "", "_e" };
static const int s_aMaxCountPerpage[] = { 7, 7 };

static QRect r_arrow[4];        // [0] page-up and [1] page-down key areas
static char acPinyin[20];       // the romaji typed (the engine's), as text
static char acResult[1024];     // the engine's result: a status byte, then text (GBK)

static japanInputQWS *input_qws;
static japanInput *inputUI;

void japanInputQWS::reset()
{
    if ( inputUI )
        inputUI->resetState();
}

bool japanInputQWS::filter( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat )
{
    bool ret = FALSE;
    if ( inputUI )
        ret = inputUI->filter( unicode, keycode, modifiers, isPress, autoRepeat );
    return ret;
}

// No candidate row in this plugin.
void japanInput::DrawCandidate( QPainter &, bool )
{
}

// The key under (x, y): entries 1.. of the key map, enabled ones only; 0 if none.
// Residue: a constant hoisted differently and an `andi` on the return value (8 lines;
// the same as in the other plugins).
ushort japanInput::CheckClickArea( int x, int y )
{
    for ( T_NMSoftKeymap *k = m_pKeymap + 1; k->key != 0xffff; k++ ) {
        if ( k->enabled && x >= k->rect.left() && x <= k->rect.right()
             && y >= k->rect.top() && y <= k->rect.bottom() )
            return k->key;
    }
    return 0;
}

void japanInput::mouseMoveEvent( QMouseEvent * )
{
}

void japanInput::keyPressEvent( QKeyEvent * )
{
}

void japanInput::slotSearchByChar( int )
{
}

void japanInput::slotUpdate( int )
{
}

// The same as acceptByImeEngine() (reached only through callKeyInputWidget(), with
// isPress FALSE: the key is taken but not typed).
int japanInput::acceptByImeEngine2( ushort key, bool isPress )
{
    if ( !isPress ) {
        if ( ( key >= 'A' && key <= 'Z' ) || ( key >= 'a' && key <= 'z' ) || key == Qt::Key_Backspace )
            return TRUE;
        return key == Qt::Key_Shift;
    }
    if ( ( key >= 'A' && key <= 'Z' ) || ( key >= 'a' && key <= 'z' )
         || key == Qt::Key_Backspace || key == Qt::Key_Shift ) {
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

// A key of the touch keyboard: letters, Shift (the small-kana mark) and, with romaji
// typed, Backspace go to the engine on the press, and are swallowed on the release.
bool japanInput::acceptByImeEngine( ushort key, bool isPress )
{
    if ( !isPress ) {
        if ( ( key >= 'A' && key <= 'Z' ) || ( key >= 'a' && key <= 'z' ) || key == Qt::Key_Backspace )
            return TRUE;
        return key == Qt::Key_Shift;
    }
    if ( ( key >= 'A' && key <= 'Z' ) || ( key >= 'a' && key <= 'z' )
         || key == Qt::Key_Backspace || key == Qt::Key_Shift ) {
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

void japanInput::resizeEvent( QResizeEvent *e )
{
    QWidget::resizeEvent( e );
}

// A key of the touch keyboard: to the engine (by its character or its key code),
// otherwise to the server.
void japanInput::sendKeyEvent( ushort unicode, ushort keycode, ushort modifiers, bool isPress, bool autoRepeat )
{
    if ( !acceptByImeEngine( unicode, isPress ) && !acceptByImeEngine( keycode, isPress ) )
        QWSServer::sendKeyEvent( unicode, keycode, modifiers, isPress, autoRepeat );
}

// Deletes the key pictures (shared by consecutive entries); `full` also drops the
// paint buffer.
void japanInput::releasePics( bool full )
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

void japanInput::initKeyEngine()
{
    InitImeBuff();
}

// Lays the candidates of the page from m_pageStart out in the candidate slots (as
// many as fit between x 90 and 309, 8 apart, at most s_aMaxCountPerpage); the unused
// slots get width 0.
// Residue: register allocation and scheduling (123 lines; `w += 8; x += w;` took it from
// 233). As in libtouch-bihua, the vendor's second loop loads s_aMaxCountPerpage's
// address from a constant-pool word in .data.rel.ro (8 bytes with padding), which ours
// does not emit (ours reuses the address of the first test); that shifts .data, .got
// and .bss by 16 bytes, and the .bss offsets in initPics and slotSearchByPinyin.
void japanInput::updateCandidateRegion()
{
    if ( m_candList.count() == 0 ) {
        m_pageStart = 0;
        m_pageEnd = 0;
        return;
    }
    QFontMetrics fm = m_keyPainter.fontMetrics();
    m_pageEnd = m_pageStart;
    QStringList::Iterator it = m_candList.at( m_pageStart );
    int i = 0;
    int x = 90;
    while ( it != m_candList.end() ) {
        int w = fm.width( m_candList[i + m_pageStart] );
        if ( x + w > 309 || i >= s_aMaxCountPerpage[m_screenFlag] )
            break;
        m_pCandKey[i].rect.setRect( x, 2, w, 31 );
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

// Draws one key on the widget (not on `p`): a candidate slot with its candidate
// (highlighted while pressed or picked), a disabled key framed, the others up or
// down. Keys 0xf050..0xf057 are not drawn. Vendor quirk kept: the frame is one pixel
// smaller than the key.
// Residue: register allocation/spill choice (356 lines; the vendor's frame has one 8-byte
// slot more; the same residue as libtouch-pinyin's, whose code this is).
void japanInput::drawKeyPixmap( QPainter *p, T_NMSoftKeymap *k )
{
    if ( k == 0 || k->key == 0 || m_pKeymap->pm[0] == 0 )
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
                    painter.drawText( k->rect.x(), k->rect.y() + 15, m_candList[index + m_pageStart] );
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
void japanInput::toggleKey( ushort key, bool on )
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
void japanInput::DrawKeyboard( QPainter &p )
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

void japanInput::DrawFunction()
{
    if ( m_pKeymap->pm[0] == 0 )
        return;
    DrawKeyboard( m_painter );
    DrawCandidate( m_painter, TRUE );
}

void japanInput::paintEvent( QPaintEvent * )
{
    DrawFunction();
}

// The key under the pen drawn down (not the page keys).
// Residue: compare operand order in the key search (2 lines; the swapped source form
// gives the same).
void japanInput::InvertSelectArea()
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

// Candidate slots without a candidate do not take the pen.
void japanInput::mousePressEvent( QMouseEvent *e )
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
void japanInput::UnInvertSelectArea()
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

// Turns the page: the next page starts after the page end, the previous one ends
// before the page start; a page holds the candidates that fit between x 90 and 309.
// Residue: the vendor reloads x from its stack slot for the add (23 lines; four forms
// of the test and the add tried).
void japanInput::leafCandidate( bool next )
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

void japanInput::subCandidatePage()
{
    if ( m_pageStart > 0 )
        leafCandidate( FALSE );
}

void japanInput::addCandidatePage()
{
    if ( m_pageEnd + 1 < (int)m_candList.count() )
        leafCandidate( TRUE );
}

// The hardware keys (through japanInputQWS). F2 (released) switches input methods
// (or shows one); with the keyboard up, any other key but a digit, Backspace, Space
// or Enter hides it (and goes on to the focus widget).
bool japanInput::filter( int, int keycode, int, bool isPress, bool )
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
    if ( ( keycode >= Qt::Key_0 && keycode <= Qt::Key_9 ) || keycode == Qt::Key_Backspace
         || keycode == Qt::Key_Space || keycode == Qt::Key_Enter )
        return FALSE;
    if ( isVisible() )
        hide();
    return FALSE;
}

void japanInput::hide()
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

// A syllable completed (acResult: status 1, then the kana): sends the kana one at a
// time as IM events. An odd length means the text ends in the letter of a doubled
// consonant (the engine keeps it typed): that one is left composing (no IMEnd), and
// becomes the romaji shown.
void japanInput::updateCandidatesBar()
{
    m_bLetterLeft = FALSE;
    if ( strlen( acResult + 1 ) % 2 ) {
        m_bLetterLeft = TRUE;
        acPinyin[0] = acResult[strlen( acResult ) - 1];
    }
    // The vendor's statement orders (n and i signed, the letter case first, m_pageEnd
    // before m_pageStart: gcc 4.1 emits the two stores the other way round).
    QString kana;
    QString ch;
    kana = QTextCodec::codecForName( "gbk" )->toUnicode( acResult + 1 );
    int n = kana.length();
    for ( int i = 0; i < n; i++ ) {
        ch = QString( kana.at( i ) );
        qwsServer->sendIMEvent( QWSServer::IMCompose, ch, 0, ch.length() );
        if ( m_bLetterLeft && i == n - 1 )
            break;
        qwsServer->sendIMEvent( QWSServer::IMEnd, ch, ch.length(), 0 );
    }
    if ( m_keyWidget && m_keyWidget->isVisible() ) {
        if ( m_bLetterLeft ) {
            m_keyWidget->setPromoteString( QString( kana.at( n - 1 ) ) );
            m_keyWidget->setCandidates( kana, TRUE );
        } else {
            m_keyWidget->setPromoteString( QTextCodec::codecForName( "gbk" )->toUnicode( "请输入日文拼音" ) );
            m_keyWidget->setCandidates( QString( "" ), TRUE );
        }
        m_keyWidget->repaint();
    }
    m_selected = -1;
    m_pageEnd = 0;
    m_pageStart = 0;
}

// A key for the engine: still typing (status 0) keeps the romaji in acPinyin (when
// they are erased after a left letter, that letter's composition is ended); a
// syllable (status 1) goes out through updateCandidatesBar(). Returns 0 (vendor: an
// int slot).
int japanInput::slotSearchByPinyin( int key )
{
    memset( acResult, 0, sizeof( acResult ) );
    JHImeKeyApp( key, (unsigned char *)acResult );
    if ( m_skip == 1 ) {
        m_skip = 2;
        return 0;
    }
    if ( m_skip == 2 )
        m_skip = 0;
    if ( acResult[0] == 0 ) {
        strcpy( acPinyin, acResult + 1 );
        if ( m_bLetterLeft && acPinyin[0] == 0 ) {
            QString s( "" );
            qwsServer->sendIMEvent( QWSServer::IMEnd, s, 1, 0 );
        }
        if ( m_keyWidget && m_keyWidget->isVisible() ) {
            if ( acPinyin[0] != 0 )
                m_keyWidget->setPromoteString( QString( acPinyin ) );
            else
                m_keyWidget->setPromoteString( QTextCodec::codecForName( "gbk" )->toUnicode( "请输入日文拼音" ) );
            m_keyWidget->setCandidates( QString( "" ), TRUE );
            m_keyWidget->repaint();
            return 0;
        }
    } else {
        acPinyin[0] = 0;
        updateCandidatesBar();
    }
    return 0;
}

// Candidate `index` of the page picked: sent to the focus widget (libtouch-pinyin's
// code: with associations, signalUpdate first; then signalSearchByChar with the
// character's code).
void japanInput::candidateClicked( int index )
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
    if ( m_bLianXiang ) {
        emit signalUpdate( index + m_pageStart );
        usleep( 500 );
    }
    emit signalSearchByChar( ( (ushort *)acResult )[index + m_pageStart] );
}

// A hardware key pressed while the keyWidget bar is up (never here): capital letters
// and Backspace to acceptByImeEngine2(), digits pick a candidate of the bar, the rest
// to the bar.
bool japanInput::callKeyInputWidget( int unicode, int keycode, int modifiers, bool, bool autoRepeat )
{
    if ( m_bLianXiang )
        m_bLianXiang = FALSE;
    ushort key = keycode;
    if ( key >= 'A' && key <= 'Z' )
        return acceptByImeEngine2( key, FALSE );
    if ( key == Qt::Key_Backspace )
        return acceptByImeEngine2( Qt::Key_Backspace, FALSE );
    if ( key >= '0' && key <= '9' ) {
        int index = m_keyWidget->candidateClicked( unicode - '0', &m_pageStart );
        if ( index >= 0 ) {
            candidateClicked( index );
            return TRUE;
        }
        return FALSE;
    }
    // keyWidget::filter() acts on releases only: the press is passed as one.
    return m_keyWidget->filter( unicode, keycode, modifiers, FALSE, autoRepeat );
}

// Residue: register coalescing in the inlined QStringList destructors (D1 105, D2 97
// lines; which of D0/D1/D2 match follows the include list and the rest of the file).
japanInput::~japanInput()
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
    releasePics( FALSE );
}

// Loads the key pictures pics/np1000/inputmethod/japan{,_e}_{down,up}.png (all four
// modifier cases name the same pictures) into entry 0 and shares them with all keys;
// finds the special keys; sizes the paint buffer.
void japanInput::initPics()
{
    releasePics( FALSE );
    QString dir = QPEApplication::qpeDir();
    dir += "pics/np1000/inputmethod/";
    QString path( dir );
    if ( m_modifiers & 0x1024 ) {
        if ( m_modifiers & 8 )
            path += "japan";
        else
            path += "japan";
    } else {
        if ( m_modifiers & 8 )
            path += "japan";
        else
            path += "japan";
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

// Clears the romaji and the candidates; `full` also resets the keyboard state.
// Residue: register coalescing in the inlined QStringList::clear()s (38 lines).
void japanInput::HWReset( bool full )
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

void japanInput::show()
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

// A key let go (on the key it went down on): candidate slots pick, the arrows page,
// the hide key hides; the keyboard keys are typed (the key code as the character: the
// letters in upper case, which the engine takes as well; a toggled modifier applies
// to one key).
void japanInput::mouseReleaseEvent( QMouseEvent *e )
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
            bool reset = FALSE;
            if ( m_modifiers & 8 ) {
                m_modifiers &= ~8;
                initPics();
                toggleKey( 0x1020, FALSE );
                reset = TRUE;
            }
            if ( key == 0xf000 )
                key = '.';
            sendKeyEvent( key, key, 0, TRUE, FALSE );
            sendKeyEvent( key, key, 0, FALSE, FALSE );
            if ( reset ) {
                HWReset( FALSE );
                DrawFunction();
            }
        }
        break;
    }
    UnInvertSelectArea();
}

void japanInput::resetState()
{
    HWReset( TRUE );
    DrawFunction();
}

japanInput::japanInput( QWidget *parent, const char *name, WFlags f )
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
    m_skip = 0;
    m_screenFlag = 0;
    input_qws = new japanInputQWS;
    inputUI = this;
    setBackgroundMode( NoBackground );
    setGeometry( m_pKeymap->rect );
    initKeyEngine();
    initPics();
    connect( this, SIGNAL(signalSearchByPinyin(int)), this, SLOT(slotSearchByPinyin(int)) );
    connect( this, SIGNAL(signalSearchByChar(int)), this, SLOT(slotSearchByChar(int)) );
    connect( this, SIGNAL(signalUpdate(int)), this, SLOT(slotUpdate(int)) );
    m_keyPainter.begin( this );
}
