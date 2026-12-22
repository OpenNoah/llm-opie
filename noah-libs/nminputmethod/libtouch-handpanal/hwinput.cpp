/*
 * libtouch-handpanal.so (NP1501): HWinput and HWinputQWS (hwinput.h).
 * Reconstructed from the vendor binary. The definitions are in the vendor's .text
 * order; gcc 4.1 emits them in another order (its call-graph walk; np1501 notes 43),
 * a layout residue.
 *
 * "Residue" comments mark the functions that still compile differently from the
 * vendor's (strict disassembly diff).
 */
#include "hwinput.h"
#include "hwwidget.h"
#include "nmime_pinyin.h"

#include <qpe/qpeapplication.h>
#include <qfile.h>
#include <qtextcodec.h>
#include <qdatastream.h>
#include <qcopchannel_qws.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Default candidates per character set. Not used (SetDefaultCandidate() is empty).
ushort m_candidate[5][11] = {
    { 0x7684, 0x4e00, 0x4e0d, 0x662f, 0x4e86, 0x6211, 0x4eba, 0x5728 },     // 的一不是了我人在
    { 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h' },
    { '0', '1', '2', '3', '4', '5', '6', '7' },
    { 0x7684, 0x4e00, 0x4e0d, 0x662f, 0x4e86, 0x6211, 0x4eba, 0x5728 },
    { '.', ',', '?', '!', '@', '*', '(', ')' }
};

// The picture name suffixes, and the number of candidate slots per screen flag and style.
static const char *s_pcScreenFlag[] = { "", "_e" };
static const char *s_pcStyleFlag[] = { "", "_full" };
static const int s_aMaxCountPerpage[2][2] = { { 9, 9 }, { 6, 5 } };

static QRect s_rCandidatesArea[2] = {    // not used
    QRect( 89, 3, 195, 18 ),
    QRect( 24, 11, 144, 18 )
};
static QRect r_arrow[4];        // [0] page-up and [1] page-down key areas
static QString pre_candidate_char;      // not used
static ushort HWR_Candidates[1026];     // the recogniser's candidates, or associations (GBK)
static QWidget *origion_parent;         // the parent out of full screen
static HWinputQWS *hwinput_qws;
static char HWR_Phrase[20];
static char HWR_WorkBuffer[14336];
static HWinput *hwinput;

void HWinputQWS::reset()
{
}

bool HWinputQWS::filter( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat )
{
    bool ret = FALSE;
    if ( hwinput )
        ret = hwinput->filter( unicode, keycode, modifiers, isPress, autoRepeat );
    return ret;
}

// Deletes the key pictures (shared by consecutive entries) and resets the keys' states.
// Residue: the place of one store (2 lines).
void HWinput::releasePics( bool )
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
        m_pKeymap[i].pressed = FALSE;
        m_pKeymap[i].pm[0] = 0;
        m_pKeymap[i].pm[1] = 0;
        m_pKeymap[i].pm[2] = 0;
        m_pKeymap[i].toggled = FALSE;
        m_pKeymap[i].enabled = TRUE;
    }
}

void HWinput::selectIM( const QString & )
{
}

void HWinput::SetDefaultCandidate()
{
}

bool HWinput::XYinRect( int &x, int &y, const QRect &r )
{
    int px = x;
    int py = y;
    return px >= r.left() && px <= r.right() && py >= r.top() && py <= r.bottom();
}

void HWinput::mouseMoveEvent( QMouseEvent * )
{
}

void HWinput::keyPressEvent( QKeyEvent * )
{
}

void HWinput::charFeedback( QString )
{
}

void HWinput::screenFormatUpdate( int )
{
}

// The writing panels; initPics() gives them their places and pictures.
void HWinput::initHandPanal()
{
    m_panel = new HWWidget( this, "left hwwidget" );
    m_panel->setGeometry( -1, -1, 1, 1 );
    connect( m_panel, SIGNAL(writingStart()), this, SLOT(writingStart()) );
    connect( m_panel, SIGNAL(writingEnd(SamplePoint*,int)), this, SLOT(writingEnd(SamplePoint*,int)) );
    m_panel->hide();
    m_panelFull = new HWWidget( this, "full hwwidget" );
    m_panelFull->setGeometry( -1, -1, 1, 1 );
    connect( m_panelFull, SIGNAL(writingStart()), this, SLOT(writingStart()) );
    connect( m_panelFull, SIGNAL(writingEnd(SamplePoint*,int)), this, SLOT(writingEnd(SamplePoint*,int)) );
    m_panelFull->hide();
    connect( this, SIGNAL(signalSetLeftBg(QPixmap*)), m_panel, SLOT(slotSettingBg(QPixmap*)) );
    connect( this, SIGNAL(signalSetFullBg(QPixmap*)), m_panelFull, SLOT(slotSettingBg(QPixmap*)) );
}

// Association `index` picked: the engine moves it to the front.
void HWinput::slotUpdate( int index )
{
    NMIME_UpdateLianXiangLib( index );
}

void HWinput::resizeEvent( QResizeEvent *e )
{
    QWidget::resizeEvent( e );
}

void HWinput::sendKeyEvent( ushort unicode, ushort keycode, ushort modifiers, bool isPress, bool autoRepeat )
{
    QWSServer::sendKeyEvent( unicode, keycode, modifiers, isPress, autoRepeat );
}

// Residue: the vendor addresses two members through the other copy of `this` (4 lines).
void HWinput::ShowHandWrite( bool on )
{
    if ( on ) {
        if ( !isVisible() ) {
            m_hw->state = 0;
            show();
        }
    } else if ( !isVisible() ) {        // vendor quirk kept: hides a hidden keyboard
        m_hw->state = 0;
        m_panel->reset();
        hide();
    }
}

// The key under (x, y): entries 1.. of the key map, enabled ones only; 0 if none.
// Residue: a constant hoisted differently and an `andi` on the return value (8 lines;
// the same as in the other plugins).
ushort HWinput::CheckClickArea( int x, int y )
{
    for ( T_NMSoftKeymap *k = m_pKeymap + 1; k->key != 0xffff; k++ ) {
        if ( k->enabled && x >= k->rect.left() && x <= k->rect.right()
             && y >= k->rect.top() && y <= k->rect.bottom() )
            return k->key;
    }
    return 0;
}

// Finds the page end from m_pageStart (at most s_aMaxCountPerpage candidates) and enables
// the slots in use.
void HWinput::updateCandidateRegion()
{
    m_pageEnd = m_pageStart;
    QStringList::Iterator it = m_candList.at( m_pageStart );
    int i = 0;
    while ( it != m_candList.end() ) {
        if ( i >= s_aMaxCountPerpage[m_screenFlag][m_style] )
            break;
        m_pCandKey[i].enabled = TRUE;
        ++it;
        i++;
        m_pageEnd++;
    }
    m_pageEnd--;
    for ( ; i < s_aMaxCountPerpage[m_screenFlag][m_style]; i++ )
        m_pCandKey[i].enabled = FALSE;
}

// The hardware keys (through HWinputQWS). F2 (released) switches input methods (or shows
// one); with the keyboard up, any other key but Space hides it (and goes on to the focus
// widget). Vendor quirk kept: the characters are compared with key codes, so Backspace and
// Enter hide the keyboard too.
bool HWinput::filter( int unicode, int keycode, int, bool isPress, bool )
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

// Sets the recogniser up with its dictionary (kept in memory), and the association
// library, copied to /Settings on the first run.
// Vendor quirk kept: without the dictionary the null FILE goes on to fseek().
// Residue: the order of two stores (4 lines).
void HWinput::initHanWang()
{
    HWContext *hw = new HWContext;
    m_hw = hw;
    hw->candidates = HWR_Candidates;
    hw->phrase = HWR_Phrase;
    hw->flag = 0;
    hw->attr = 0;
    *(char *)&hw->flag = 1;
    hw->state = 0;
    hw->pointNum = 0;
    hw->points = 0;
    hw->attr = new THWAttribute;
    m_hw->attr->pRam = HWR_WorkBuffer;
    m_hw->attr->iCandidateNum = 9;
    m_hw->attr->iRange = 3;
    m_pressedKey = KEY_CHINESE;
    m_rangeKey = KEY_CHINESE;
    m_curKey = KEY_CHINESE;
    m_history = "";
    QString path = QPEApplication::qpeDir() + "3rdParty/";
    path += "CHS_Unicode_LittleEndian.dic";
    FILE *fp = fopen( path.ascii(), "rb" );
    if ( !fp )
        printf( "--hanwang: cann't open %s!!\n", path.ascii() );
    fseek( fp, 0, SEEK_END );
    int len = ftell( fp );
    fseek( fp, 0, SEEK_SET );
    m_pDic = new char[len + 3];
    memset( m_pDic, 0, len + 3 );
    int n = fread( m_pDic, 1, len, fp );
    if ( len != n )
        printf( "--hanwang: read dic fail, length=%d!\n", len );
    fclose( fp );
    m_hw->attr->pRom = m_pDic;
    if ( !QFile::exists( "/Settings/lianXiang.mb" ) ) {
        QString cmd( "cp " );
        cmd += QPEApplication::qpeDir() + "3rdParty/lianXiang.mb /Settings/ ; chmod a+w /Settings/lianXiang.mb;sync;";
        system( cmd.ascii() );
    }
    NMIME_InitDataEngine1();
}

// Residue: D0 6 and D1 2 lines (operand order); D2 107, register coalescing in an
// inlined QStringList destructor (which of D0/D1/D2 match follows the rest of the
// file).
HWinput::~HWinput()
{
    if ( m_rangeKey != 0 ) {
        for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
            if ( m_rangeKey == m_pKeymap[i].key ) {
                m_pKeymap[i].pressed = FALSE;
                m_pKeymap[i].toggled = FALSE;
                m_pKeymap[i].enabled = TRUE;
                break;
            }
        }
    }
    releasePics( FALSE );
    if ( m_panel ) {
        delete m_panel;
        m_panel = 0;
    }
    if ( m_panelFull ) {
        delete m_panelFull;
        m_panelFull = 0;
    }
    m_pKeymap[2].enabled = TRUE;
    m_pKeymap[1].enabled = TRUE;
    if ( m_pDic ) {
        delete m_pDic;          // vendor quirk kept: new[] freed with delete
        m_pDic = 0;
    }
    if ( m_hw ) {
        if ( m_hw->attr ) {
            delete m_hw->attr;
            m_hw->attr = 0;
        }
        delete m_hw;
        m_hw = 0;
    }
    if ( hwinput_qws ) {
        delete hwinput_qws;
        hwinput_qws = 0;
    }
    NMIME_UninitDataEngine1();
}

// Loads the key pictures pics/np1000/inputmethod/hw{,_e}{,_full}_{down,up,gray}.png into
// entry 0 and shares them with all keys; finds the special keys; puts the writing panels in
// their places and hands them their parts of the picture.
void HWinput::initPics()
{
    releasePics( FALSE );
    QString path = QPEApplication::qpeDir();
    path += "pics/np1000/inputmethod/";
    path += "hw";
    path += s_pcScreenFlag[m_screenFlag];
    path += s_pcStyleFlag[m_style];
    if ( m_pKeymap->pm[0] == 0 ) {
        m_pKeymap->pm[0] = new QPixmap( path + "_down.png" );
        m_pKeymap->pm[1] = new QPixmap( path + "_up.png" );
        m_pKeymap->pm[2] = new QPixmap( path + "_gray.png" );
    }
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
            m_pPageUpKey = &m_pKeymap[i];
        } else if ( m_pKeymap[i].key == KEY_PAGEDOWN ) {
            r_arrow[1] = m_pKeymap[i].rect;
            m_pPageDownKey = &m_pKeymap[i];
        } else if ( m_pKeymap[i].key == KEY_PANEL ) {
            m_panel->setGeometry( m_pKeymap[i].rect );
            m_panelBg.resize( m_pKeymap[i].rect.size() );
            bitBlt( &m_panelBg, QPoint( 0, 0 ), up, m_pKeymap[i].rect );
            emit signalSetLeftBg( &m_panelBg );
        } else if ( m_pKeymap[i].key == KEY_PANEL_FULL ) {
            m_panelFull->setGeometry( m_pKeymap[i].rect );
            m_panelFullBg.resize( m_pKeymap[i].rect.size() );
            bitBlt( &m_panelFullBg, QPoint( 0, 0 ), up, m_pKeymap[i].rect );
            emit signalSetFullBg( &m_panelFullBg );
        }
    }
}

void HWinput::show()
{
    if ( !isVisible() ) {
        initPics();
        QWSServer::setCurrentInputMethod( hwinput_qws );
        QByteArray data;
        QDataStream stream( data, IO_WriteOnly );
        stream << height();
        QCopChannel::send( "QPE/IMEStatus", "imeShow(int)", data );
    }
    QWidget::show();
}

// Residue: the place of one store (2 lines).
HWinput::HWinput( QWidget *parent, const char *name, WFlags f )
    : QWidget( parent, name, f ), m_unusedPoint( 0, 0 ), m_pDic( 0 ),
      m_imeState( QWSServer::IMEnd ), m_rangeKey( 0 ), m_unused3( 0 )
{
    m_selected = -1;
    m_curKey = 0;
    m_pressedKey = 0;
    m_pageStart = 0;
    m_pageEnd = 0;
    m_bLianXiang = FALSE;
    m_hw = 0;
    hwinput_qws = new HWinputQWS;
    hwinput = this;
    m_pKeymapList[0][0] = s_tKeymap_trans;
    m_pKeymapList[0][1] = s_tKeymap_trans_full;
    m_pKeymap = s_tKeymap_trans;
    m_screenFlag = 0;
    m_style = 0;
    setBackgroundMode( NoBackground );
    setGeometry( m_pKeymap->rect );
    initHanWang();
    initHandPanal();
    initPics();
    connect( this, SIGNAL(signalSearchByChar(int)), this, SLOT(slotSearchByChar(int)) );
    connect( this, SIGNAL(signalUpdate(int)), this, SLOT(slotUpdate(int)) );
    m_keyPainter.begin( this );
    QCopChannel *channel = new QCopChannel( "QPE/handwrite", this );
    connect( channel, SIGNAL(received(const QCString&,const QByteArray&)),
             this, SLOT(qcopReceive(const QCString&,const QByteArray&)) );
    origion_parent = parent;
    m_bSaved = FALSE;
    connect( &m_timer, SIGNAL(timeout()), this, SLOT(slotConfirmDefChar()) );
    QWSServer::setCurrentInputMethod( hwinput_qws );
}

// Draws one key on the widget (not on `p`): a candidate slot with its candidate in the
// middle (highlighted while pressed or picked); the other keys up, down or (disabled) gray.
// Residue: register allocation/spill choice (144 lines; as in the other plugins).
void HWinput::drawKeyPixmap( QPainter *p, T_NMSoftKeymap *k )
{
    if ( k == 0 || k->key == 0 || k->pm[0] == 0 || k->pm[1] == 0 )
        return;
    QPainter painter( this );
    if ( (ushort)( k->key - KEY_CAND0 ) < 10 && k->key - KEY_CAND0 < (int)m_candList.count() ) {
        int index = k->key - KEY_CAND0;
        int x = ( k->rect.width() - 20 ) / 2;
        int y = ( k->rect.height() - 20 ) / 2;
        if ( !k->pressed && index != m_selected ) {
            if ( k->enabled ) {
                painter.drawPixmap( k->rect.x(), k->rect.y(), *k->pm[1], k->rect.x(), k->rect.y(),
                                    k->rect.width(), k->rect.height() );
                painter.drawText( k->rect.x() + x + 2, k->rect.y() + y + 19, m_candList[index + m_pageStart] );
            } else {
                painter.drawPixmap( k->rect.x(), k->rect.y(), *k->pm[2], k->rect.x(), k->rect.y(),
                                    k->rect.width(), k->rect.height() );
            }
        } else {
            QPen pen( p->pen() );
            painter.setPen( Qt::white );
            painter.drawPixmap( k->rect.x(), k->rect.y(), *k->pm[0], k->rect.x(), k->rect.y(),
                                k->rect.width(), k->rect.height() );
            painter.drawText( k->rect.x() + x + 2, k->rect.y() + y + 19, m_candList[index + m_pageStart] );
            painter.setPen( pen );
        }
    } else {
        QPixmap *pm;
        if ( !k->enabled ) {
            if ( k->toggled )
                pm = k->pm[0];
            else
                pm = k->pm[2];
        } else if ( k->toggled || k->pressed ) {
            pm = k->pm[0];
        } else {
            pm = k->pm[1];
        }
        painter.drawPixmap( k->rect.x(), k->rect.y(), *pm, k->rect.x(), k->rect.y(),
                            k->rect.width(), k->rect.height() );
    }
}

// Residue: the loop test's compare operand order (2 lines).
void HWinput::toggleKey( ushort key, bool on )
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

// The keyboard picture and the keys, but for the candidate slots and page arrows
// (0xf030..0xf05d); the character set key down.
void HWinput::DrawKeyboard( QPainter & )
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
        drawKeyPixmap( &painter, &m_pKeymap[i] );
    }
    toggleKey( m_rangeKey, TRUE );
}

// The candidate slots and the page arrows (enabled when there is a page that way); in full
// screen also the last characters entered.
// Residue: operand order of an add (2 lines).
void HWinput::DrawCandidate( QPainter &, bool )
{
    if ( m_pKeymap->pm[0] == 0 )
        return;
    QPainter painter( this );
    if ( m_style == 1 ) {
        QPixmap pix( 224, 20 );
        bitBlt( &pix, 0, 0, m_pKeymap->pm[1], 92, 190, 224, 20 );
        painter.drawPixmap( 92, 190, pix );
        painter.drawText( 97, 207, m_history );
    }
    if ( m_pageStart >= 0 || m_selected >= 0 ) {
        for ( int i = 0; i < s_aMaxCountPerpage[m_screenFlag][m_style]; i++ ) {
            m_pCandKey[i].pressed = FALSE;
            drawKeyPixmap( &painter, &m_pCandKey[i] );
        }
        if ( m_pageStart > 0 ) {
            m_pPageUpKey->enabled = TRUE;
            painter.drawPixmap( r_arrow[0].x(), r_arrow[0].y(), *m_pPageUpKey->pm[1],
                                r_arrow[0].x(), r_arrow[0].y(), r_arrow[0].width(), r_arrow[0].height() );
        } else {
            painter.drawPixmap( r_arrow[0].x(), r_arrow[0].y(), *m_pPageUpKey->pm[2],
                                r_arrow[0].x(), r_arrow[0].y(), r_arrow[0].width(), r_arrow[0].height() );
            m_pPageUpKey->enabled = FALSE;
        }
        if ( m_pageEnd + 1 >= (int)m_candList.count() ) {
            painter.drawPixmap( r_arrow[1].x(), r_arrow[1].y(), *m_pPageDownKey->pm[2],
                                r_arrow[1].x(), r_arrow[1].y(), r_arrow[1].width(), r_arrow[1].height() );
            m_pPageDownKey->enabled = FALSE;
        } else {
            m_pPageDownKey->enabled = TRUE;
            painter.drawPixmap( r_arrow[1].x(), r_arrow[1].y(), *m_pPageDownKey->pm[1],
                                r_arrow[1].x(), r_arrow[1].y(), r_arrow[1].width(), r_arrow[1].height() );
        }
    }
}

// Shows the associations (GBK) in HWR_Candidates.
void HWinput::updateCandidatesBar()
{
    QString s;
    m_candList.clear();
    s = QTextCodec::codecForName( "gbk" )->toUnicode( (char *)m_hw->candidates );
    int n = s.length();
    for ( int i = 0; i < n; i++ )
        m_candList.append( QString( s.at( i ) ) );
    if ( n == 0 )
        m_phrase = "";
    m_selected = -1;
    m_pageStart = 0;
    m_pageEnd = 0;
    updateCandidateRegion();
    DrawCandidate( m_keyPainter, TRUE );
}

// The associations of the GBK character `ch`.
void HWinput::slotSearchByChar( int ch )
{
    char key[3] = { 0 };
    memset( m_hw->candidates, 0, sizeof( HWR_Candidates ) );
    NMIME_LianXiangImeApp( ch, key, (char *)m_hw->candidates );
    NMIME_InitAllBuff();
    m_phrase = QTextCodec::codecForName( "gbk" )->toUnicode( key );
    m_bLianXiang = TRUE;
    updateCandidatesBar();
}

// Turns the page: the next page starts after the page end, the previous one ends before the
// page start.
void HWinput::leafCandidate( bool next )
{
    int cur;
    if ( next )
        cur = m_pageEnd;
    else
        cur = m_pageStart;
    int n;
    while ( TRUE ) {
        int num;
        n = next ? cur + 1 : cur - 1;
        if ( next ) {
            if ( n >= (int)m_candList.count() )
                break;
            num = n - m_pageStart;
        } else {
            if ( n < 0 )
                break;
            num = m_pageStart - n;
        }
        if ( num > s_aMaxCountPerpage[m_screenFlag][m_style] )
            break;
        cur = n;
    }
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

void HWinput::subCandidatePage()
{
    if ( m_pageStart > 0 )
        leafCandidate( FALSE );
}

void HWinput::addCandidatePage()
{
    if ( m_pageEnd + 1 < (int)m_candList.count() )
        leafCandidate( TRUE );
}

void HWinput::DrawFunction( int )
{
    if ( m_pKeymap->pm[0] == 0 ) {
        printf( "----DrawFunction: pic is null\n" );
        return;
    }
    if ( m_hw->state == 0 )
        SetDefaultCandidate();
    DrawKeyboard( m_painter );
    updateCandidateRegion();
    DrawCandidate( m_painter, TRUE );
    if ( m_style == 0 ) {
        m_panel->reset();
        m_panel->show();
    } else if ( m_style == 1 ) {
        m_panelFull->reset();
        m_panelFull->show();
    }
}

void HWinput::paintEvent( QPaintEvent * )
{
    DrawFunction( 0 );
}

// Residue: compare operand order in the key search (2 lines).
void HWinput::InvertSelectArea()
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

// Slots without a candidate do not take the pen; another character set key lets the one
// that is down go.
void HWinput::mousePressEvent( QMouseEvent *e )
{
    ushort key = CheckClickArea( e->x(), e->y() );
    switch ( key ) {
    case KEY_CAND0:     case KEY_CAND0 + 1: case KEY_CAND0 + 2: case KEY_CAND0 + 3:
    case KEY_CAND0 + 4: case KEY_CAND0 + 5: case KEY_CAND0 + 6: case KEY_CAND0 + 7:
    case KEY_CAND0 + 8: case KEY_CAND0 + 9:
        if ( m_hw->state != 1 && m_hw->state != 2 && key - KEY_CAND0 < (int)m_candList.count() ) {
            m_pressedKey = key;
            if ( key != 0 ) {
                if ( key >= KEY_CHINESE && key <= KEY_DIGIT && key != m_rangeKey )
                    toggleKey( m_rangeKey, FALSE );
                InvertSelectArea();
            }
        } else {
            m_pressedKey = 0;
        }
        break;
    case KEY_FUNC:      case KEY_FUNC + 1:  case KEY_FUNC + 2:  case KEY_FUNC + 3:
    case KEY_FUNC + 4:  case KEY_FUNC + 5:  case KEY_FUNC + 6:  case KEY_FUNC + 7:
    case KEY_FUNC + 8:  case KEY_FUNC + 9:
        if ( m_hw->state != 1 && m_hw->state != 2 && key - KEY_FUNC < (int)m_phrase.length() ) {
            m_pressedKey = key;
            if ( key != 0 ) {
                if ( key >= KEY_CHINESE && key <= KEY_DIGIT && key != m_rangeKey )
                    toggleKey( m_rangeKey, FALSE );
                InvertSelectArea();
            }
        } else {
            m_pressedKey = 0;
        }
        break;
    default:
        m_pressedKey = key;
        if ( key != 0 ) {
            if ( key >= KEY_CHINESE && key <= KEY_DIGIT && key != m_rangeKey )
                toggleKey( m_rangeKey, FALSE );
            InvertSelectArea();
        }
        break;
    }
}

// Residue: compare operand order in the key search (2 lines).
void HWinput::UnInvertSelectArea()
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

// Candidate `index` of the page picked: composed in the focus widget. -1 confirms the one
// picked, if it is not yet: it is entered, and goes to the history.
// Residue: the load of m_history scheduled differently around the m_imeState store (21
// lines).
void HWinput::candidateClicked( int index )
{
    if ( index < 0 ) {
        if ( m_selected < 0 || m_imeState == QWSServer::IMEnd ) {
            updateCandidateRegion();
            DrawCandidate( m_painter, FALSE );
            return;
        }
    } else {
        m_selected = index;
    }
    QString s = m_candList[m_selected + m_pageStart];
    qwsServer->sendIMEvent( QWSServer::IMCompose, s, 0, s.length() );
    m_imeState = QWSServer::IMCompose;
    if ( index < 0 ) {
        qwsServer->sendIMEvent( QWSServer::IMEnd, s, s.length(), 0 );
        m_imeState = QWSServer::IMEnd;
        if ( m_history.length() > 11 )
            m_history.remove( 0, 1 );
        m_history.remove( m_history.length() - 1, 1 );
        m_history += s;
        m_history += "|";
        m_selected = -1;
        m_pageStart = 0;
        m_pageEnd = 0;
        if ( m_rangeKey != KEY_CHINESE )
            updateCandidateRegion();
    } else if ( m_bLianXiang ) {
        emit signalUpdate( index + m_pageStart );
        usleep( 500 );
    }
}

// Recognises the character written and shows its candidates.
void HWinput::Recognize()
{
    m_hw->state = 2;
    m_curKey = 0;
    candidateClicked( -1 );
    m_candList.clear();
    m_selected = -1;
    m_pageStart = 0;
    m_pageEnd = 0;
    m_phrase.truncate( 0 );
    m_bLianXiang = FALSE;
    int n = HWRecognize( m_hw->points, m_hw->attr, m_hw->candidates );
    if ( n < 1 ) {
        qWarning( "Recognize Error!" );
    } else {
        for ( int i = 0; i < n; i++ ) {
            if ( m_hw->candidates[i] == 0xffff )
                break;
            QString s;
            s += QChar( m_hw->candidates[i] );
            m_candList.append( s );
        }
    }
    m_hw->state = 3;
    m_hw->pointNum = 0;
    updateCandidateRegion();
    DrawCandidate( m_keyPainter, TRUE );
}

// A character has been written (more than 3 points, with the end marks).
void HWinput::writingEnd( SamplePoint *points, int count )
{
    m_hw->points = points;
    m_hw->pointNum = count;
    if ( count > 3 )
        Recognize();
    m_hw->points = 0;
    m_hw->pointNum = 0;
}

void HWinput::writingStart()
{
    candidateClicked( -1 );
    if ( m_timer.isActive() )
        m_timer.stop();
}

// Out of full screen first.
void HWinput::hide()
{
    if ( m_style == 1 ) {
        reparent( origion_parent, QPoint( 0, 0 ), TRUE );
        m_style = 0;
        releasePics( FALSE );
        m_pKeymap = m_pKeymapList[m_screenFlag][m_style];
        setGeometry( m_pKeymap->rect );
    }
    candidateClicked( -1 );
    if ( isVisible() ) {
        releasePics( TRUE );
        QCopChannel::send( "QPE/IMEStatus", "imeHide()" );
    }
    if ( parentWidget() )
        parentWidget()->hide();
    QWidget::hide();
}

// Looks the associations of the character `s` up (if it is a GBK pair).
void HWinput::findAssociates( const QString &s )
{
    candidateClicked( -1 );
    QString g( QTextCodec::codecForName( "gbk" )->fromUnicode( s ) );
    ushort ch = *(ushort *)g.ascii();
    if ( !( ch & 0xff00 ) || !( ch & 0xff ) )
        return;
    emit signalSearchByChar( ch );
}

// Residue: the order of two stores (4 lines).
void HWinput::qcopReceive( const QCString &msg, const QByteArray &data )
{
    QDataStream stream( data, IO_ReadOnly );
    if ( msg == "charFeedback(QString)" ) {
        QString s;
        stream >> s;
        findAssociates( s );
    } else if ( msg == "setDefaultLowerEng()" ) {
        m_savedRange = m_hw->attr->iRange;
        m_bSaved = TRUE;
        m_savedRangeKey = m_rangeKey;
        m_curKey = KEY_LOWER;
        m_hw->attr->iRange = HW_RANGE_LOWER;
        m_rangeKey = KEY_LOWER;
    } else if ( msg == "restoreDefaultSettings()" ) {
        if ( m_bSaved ) {
            m_rangeKey = m_savedRangeKey;
            m_curKey = m_savedRangeKey;
            m_hw->attr->iRange = m_savedRange;
            m_bSaved = FALSE;
        }
    } else if ( msg == "hideFullScreenWidget()" ) {
        if ( m_style == 1 )
            hide();
    }
}

// Association slot `index` picked (no key does): entered, and its own associations shown.
void HWinput::associateClicked( int index )
{
    m_candList.clear();
    updateCandidateRegion();
    QString s( m_phrase.at( index ) );
    qwsServer->sendIMEvent( QWSServer::IMCompose, s, s.length(), 0 );
    qwsServer->sendIMEvent( QWSServer::IMEnd, s, s.length(), 0 );
    findAssociates( s );
}

// Clears the candidates and the panels; `full` also the pressed key, otherwise a candidate
// picked is confirmed first.
// Residue: register coalescing in the inlined QStringList::clear() (20 lines).
void HWinput::HWReset( bool full )
{
    m_hw->state = 0;
    m_hw->pointNum = 0;
    if ( full ) {
        m_pressedKey = 0;
        m_curKey = 0;
    } else {
        candidateClicked( -1 );
    }
    m_panel->reset();
    m_panelFull->hide();
    m_selected = -1;
    m_pageStart = 0;
    m_pageEnd = 0;
    m_candList.clear();
    updateCandidateRegion();
}

// A key let go (on the key it went down on). A candidate picked is composed; in the Chinese
// set its associations follow, in the others it is confirmed at once. Backspace drops the
// candidate that is composed.
// Vendor quirk kept: for that the list is emptied before candidate 0 is confirmed, which
// reads past its end (an empty string is sent).
// Residue: register coalescing in the inlined QStringList::clear(), one delay slot and
// the place of the QTimer::stop() block (75 lines).
void HWinput::mouseReleaseEvent( QMouseEvent *e )
{
    ushort key = CheckClickArea( e->x(), e->y() );
    if ( m_pressedKey != key ) {
        UnInvertSelectArea();
        toggleKey( m_rangeKey, TRUE );
        m_pressedKey = 0;
        return;
    }
    if ( key == 0 )
        return;
    switch ( key ) {
    case 0:
        break;
    case KEY_CAND0:     case KEY_CAND0 + 1: case KEY_CAND0 + 2: case KEY_CAND0 + 3:
    case KEY_CAND0 + 4: case KEY_CAND0 + 5: case KEY_CAND0 + 6: case KEY_CAND0 + 7:
    case KEY_CAND0 + 8: case KEY_CAND0 + 9:
        if ( m_hw->state != 1 && m_hw->state != 2 && key - KEY_CAND0 < (int)m_candList.count() ) {
            int index = key - KEY_CAND0;
            if ( m_timer.isActive() )
                m_timer.stop();
            QString s = m_candList[index + m_pageStart];
            m_panel->reset();
            m_panelFull->reset();
            candidateClicked( index );
            if ( m_rangeKey == KEY_CHINESE ) {
                findAssociates( s );
            } else {
                candidateClicked( -1 );
                HWR_Candidates[0] = 0;
                updateCandidatesBar();
            }
        }
        break;
    case KEY_FUNC:      case KEY_FUNC + 1:  case KEY_FUNC + 2:  case KEY_FUNC + 3:
    case KEY_FUNC + 4:  case KEY_FUNC + 5:  case KEY_FUNC + 6:  case KEY_FUNC + 7:
    case KEY_FUNC + 8:  case KEY_FUNC + 9:
        if ( m_hw->state != 1 && m_hw->state != 2 && key - KEY_FUNC < (int)m_phrase.length() ) {
            candidateClicked( -1 );
            associateClicked( key - KEY_FUNC );
        }
        break;
    case KEY_CHINESE:
        m_hw->attr->iRange = HW_RANGE_CHINESE;
        m_rangeKey = KEY_CHINESE;
        break;
    case KEY_ALPHA:
        m_hw->attr->iRange = HW_RANGE_ALPHA;
        m_rangeKey = KEY_ALPHA;
        break;
    case KEY_LOWER:
        m_hw->attr->iRange = HW_RANGE_LOWER;
        m_rangeKey = KEY_LOWER;
        break;
    case KEY_SYMBOL:
        m_hw->attr->iRange = HW_RANGE_SYMBOL;
        m_rangeKey = KEY_SYMBOL;
        break;
    case KEY_DIGIT:
        m_hw->attr->iRange = HW_RANGE_DIGIT;
        m_rangeKey = KEY_DIGIT;
        break;
    case KEY_FULL:
        m_pKeymap[2].enabled = TRUE;
        m_pKeymap[1].enabled = TRUE;
        if ( m_style != 1 ) {
            m_style = 1;
            reparent( 0, QPoint( 0, 0 ), TRUE );
        } else {
            m_style = 0;
            reparent( origion_parent, QPoint( 0, 0 ), TRUE );
        }
        releasePics( FALSE );
        m_pKeymap = m_pKeymapList[m_screenFlag][m_style];
        setGeometry( m_pKeymap->rect );
        initPics();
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
        if ( key >= 0xf010 && key < 0xf100 )
            break;
        if ( m_selected >= 0 && ( key == Qt::Key_Enter || key == Qt::Key_Space ) ) {
            candidateClicked( -1 );
        } else {
            if ( key == Qt::Key_Space ) {
                if ( m_history.length() > 11 )
                    m_history.remove( 0, 1 );
                m_history.remove( m_history.length() - 1, 1 );
                m_history += " |";
            } else if ( key == Qt::Key_Backspace ) {
                if ( m_history.length() )
                    m_history.remove( m_history.length() - 1, 1 );
                m_history.remove( m_history.length() - 1, 1 );
                m_history += "|";
                if ( m_imeState != QWSServer::IMEnd ) {
                    m_candList.clear();
                    m_selected = 0;
                    candidateClicked( -1 );
                    goto done;
                }
            }
            candidateClicked( -1 );
            sendKeyEvent( key, key, 0, TRUE, FALSE );
            sendKeyEvent( key, key, 0, FALSE, FALSE );
        }
done:
        if ( m_hw->state == 3 ) {
            HWReset( FALSE );
            DrawFunction( 0 );
        }
        break;
    }
    UnInvertSelectArea();
    toggleKey( m_rangeKey, TRUE );
}

void HWinput::resetState()
{
    if ( m_style == 1 )
        return;
    HWReset( TRUE );
    DrawFunction( 0 );
}

// Confirms the candidate picked, then as after a pick (m_timer; never started).
void HWinput::slotConfirmDefChar()
{
    candidateClicked( -1 );
    updateCandidateRegion();
    DrawCandidate( m_painter, FALSE );
    m_panel->reset();
    m_panelFull->reset();
    if ( m_rangeKey == KEY_CHINESE ) {
        QString s = m_candList.first();
        findAssociates( s );
    } else {
        HWR_Candidates[0] = 0;
        updateCandidatesBar();
    }
}
