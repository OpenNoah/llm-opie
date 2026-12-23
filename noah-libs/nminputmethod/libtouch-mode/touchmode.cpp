/*
 * libtouch-mode.so (NP1501): touchModeFrame, touchModeFrameChn and touchModeFrameSpec
 * (touchmode.h). Reconstructed from the vendor binary; the class order is the vendor's
 * (its printf()s report lines 401, 925, 1368 and 1550).
 *
 * "Residue" comments mark the functions that still compile differently from the
 * vendor's (strict disassembly diff).
 */
#include "touchmode.h"

#include <qpe/qpeapplication.h>
#include <qcopchannel_qws.h>
#include <qwindowsystem_qws.h>

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

ushort touchModeFrameSpec::curIME;
ushort touchModeFrameChn::curIME = 0x8;

// The input methods the focus widget accepts.
static ushort s_wAvailableId = 0x39ff;
// showInputMethodAlwaysOn(): the next showInputMethodFocusIn() counts.
static bool s_alwayOn_delay = FALSE;
// The input method loaded last (0 while there is none).
static ushort s_wCurInputId = 0;

// The plugins of touchModeFrameSpec's tabs. Not used.
static QString imename_special[] = {
    "reserved", "libtouch-gupinyin.so", "libtouch-japan.so", "libtouch-korea.so", "libtouch-russia.so"
};

// The order of switchIME(), and the ids per tab: the main column, ...
static const ushort imid2index1[] = { 0, 0x10, 0x3, 0x3908, 0x4, 0xe0 };
static const int switch_order_in_turns1[] = { 1, 2, 3, 4, 5 };
// ...the Chinese and...
static const ushort imid2index2[] = { 0, 0x108, 0x2000, 0x800, 0x1000 };
static const int switch_order_in_turns2[] = { 1, 2, 3, 4 };
// ...the special one.
static const ushort imid2index3[] = { 0, 0x20, 0x40, 0x80 };
static const int switch_order_in_turns3[] = { 1, 2, 3 };

// ---- touchModeFrameSpec ----

void touchModeFrameSpec::showInputMethod()
{
}

void touchModeFrameSpec::showInputMethod( ushort )
{
}

void touchModeFrameSpec::hideInputMethod()
{
}

void touchModeFrameSpec::hideInputMethod( ushort )
{
}

void touchModeFrameSpec::preLoadInputMethod()
{
}

void touchModeFrameSpec::FrameSize()
{
}

void touchModeFrameSpec::loadInputMethod()
{
}

void touchModeFrameSpec::unloadInputMethod()
{
}

// The tab under (x, y), enabled ones only; 0 if none.
// Residue: a constant hoisted differently and an `andi` on the return value (8 lines;
// the same as in the other plugins).
ushort touchModeFrameSpec::CheckClickArea( int x, int y )
{
    for ( T_NMSoftKeymap *k = m_pKeymap + 1; k->key != 0xffff; k++ ) {
        if ( k->enabled && x >= k->rect.left() && x <= k->rect.right()
             && y >= k->rect.top() && y <= k->rect.bottom() )
            return k->key;
    }
    return 0;
}

// Deletes the pictures (shared by consecutive entries).
// Residue: the order of the stores (4 lines).
void touchModeFrameSpec::releasePics( bool )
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
        m_pKeymap[i].pressed = FALSE;
        m_pKeymap[i].toggled = FALSE;
        m_pKeymap[i].enabled = TRUE;
    }
}

void touchModeFrameSpec::showEvent( QShowEvent *e )
{
    if ( m_curIM && m_curIM->widget )
        m_curIM->widget->show();
    QWidget::showEvent( e );
}

// Hides the whole mode bar.
void touchModeFrameSpec::hideEvent( QHideEvent * )
{
    if ( m_bSkipHide ) {
        m_bSkipHide = FALSE;
        return;
    }
    if ( parentWidget() )
        parentWidget()->hide();
}

void touchModeFrameSpec::drawKeyPixmap( QPainter *, T_NMSoftKeymap *k )
{
    if ( !k || !k->key || !m_pKeymap->pm[0] )
        return;
    QPainter p( this );
    if ( k->enabled ) {
        QPixmap *pm;
        if ( k->toggled || k->pressed )
            pm = k->pm[0];
        else
            pm = k->pm[1];
        p.drawPixmap( k->rect.x(), k->rect.y(), *pm,
                      k->rect.x(), k->rect.y(), k->rect.width(), k->rect.height() );
    } else {
        p.drawPixmap( k->rect.x(), k->rect.y(), *k->pm[2],
                      k->rect.x(), k->rect.y(), k->rect.width(), k->rect.height() );
    }
}

// Residue: compare operand order in the key search (2 lines).
void touchModeFrameSpec::grayKey( ushort key, bool gray )
{
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
        if ( m_pKeymap[i].key == key ) {
            m_pKeymap[i].enabled = !gray;
            drawKeyPixmap( &m_painter, &m_pKeymap[i] );
            break;
        }
    }
}

// Grays the tabs of the input methods the focus widget does not accept.
void touchModeFrameSpec::setMenuEnable( bool )
{
    for ( int i = 1; i < 4; i++ ) {
        if ( s_wAvailableId & imid2index3[i] )
            grayKey( i, FALSE );
        else
            grayKey( i, TRUE );
    }
}

// Residue: compare operand order in the key search (2 lines).
void touchModeFrameSpec::toggleKey( ushort key, bool on )
{
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
        if ( m_pKeymap[i].key == key ) {
            m_pKeymap[i].pressed = FALSE;
            if ( m_pKeymap[i].toggled != on ) {
                m_pKeymap[i].toggled = on;
                drawKeyPixmap( &m_painter, &m_pKeymap[i] );
            }
            break;
        }
    }
}

// The next enabled tab. FALSE when it is time for the main column to go on: after the last
// tab, or when there is no other.
// Residue: two pairs of registers swapped and the order of the stores at the end (22
// lines).
bool touchModeFrameSpec::switchIME()
{
    if ( m_lastIndex == 0 && m_index == 2 && ( s_wAvailableId & 0x391d ) ) {
        toggleKey( m_curKey, FALSE );
        return FALSE;
    }
    int oldIndex = m_index;
    ushort oldKey = m_curKey;
    int i = 0;
    do {
        i++;
        m_index = ( m_index + 1 ) % 3;
        m_curKey = switch_order_in_turns3[m_index];
        if ( m_pKeymap[m_curKey].enabled ) {
            if ( m_index != m_lastIndex || !( s_wAvailableId & 0x391f ) ) {
                toggleKey( oldKey, FALSE );
                m_pressedKey = 0;
                toggleKey( m_curKey, TRUE );
                emit signalMenuClick( m_curKey );
                return TRUE;
            }
            break;
        }
    } while ( i < 3 );
    m_index = oldIndex;
    m_curKey = oldKey;
    return FALSE;
}

void touchModeFrameSpec::DrawKeyboard( QPainter &painter )
{
    QPainter p( this );
    p.fillRect( 0, 0, width(), height(), QBrush( white ) );
    p.drawPixmap( 0, 0, *m_pKeymap->pm[1] );
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ )
        drawKeyPixmap( &painter, &m_pKeymap[i] );
    toggleKey( m_curKey, TRUE );
    setMenuEnable( TRUE );
}

void touchModeFrameSpec::DrawFunction()
{
    DrawKeyboard( m_keyPainter );
    bitBlt( this, 0, 0, &m_pixmap );
}

void touchModeFrameSpec::paintEvent( QPaintEvent * )
{
    DrawFunction();
}

// Selects the tab of input method `id`, if it is accepted.
void touchModeFrameSpec::loadInputMethod( ushort id )
{
    for ( int i = 0; i < 4; i++ ) {
        if ( ( id & imid2index3[i] ) && ( id & s_wAvailableId ) ) {
            toggleKey( m_curKey, FALSE );
            m_curKey = i;
            m_index = i - 1;
            toggleKey( m_curKey, TRUE );
            emit signalMenuClick( m_curKey );
            break;
        }
    }
}

// Draws the pressed tab down.
// Residue: compare operand order in the key search (2 lines).
void touchModeFrameSpec::InvertSelectArea()
{
    if ( m_pressedKey == 0 ) {
        printf( "+++++++++++  %s: Line %d \n", __FUNCTION__, 401 );      // the vendor's __LINE__
        return;
    }
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
        if ( m_pKeymap[i].key == m_pressedKey ) {
            m_pKeymap[i].pressed = TRUE;
            drawKeyPixmap( &m_painter, &m_pKeymap[i] );
            break;
        }
    }
}

// Residue: compare operand order in the key search (2 lines).
void touchModeFrameSpec::UnInvertSelectArea()
{
    if ( m_pressedKey == 0 )
        return;
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
        if ( m_pKeymap[i].key == m_pressedKey ) {
            m_pKeymap[i].pressed = FALSE;
            drawKeyPixmap( &m_painter, &m_pKeymap[i] );
            break;
        }
    }
}

void touchModeFrameSpec::mousePressEvent( QMouseEvent *e )
{
    ushort key = CheckClickArea( e->x(), e->y() );
    m_pressedKey = key;
    if ( key != 0 && key != m_curKey ) {
        toggleKey( m_curKey, FALSE );
        InvertSelectArea();
    }
}

void touchModeFrameSpec::mouseReleaseEvent( QMouseEvent *e )
{
    ushort key = CheckClickArea( e->x(), e->y() );
    if ( m_curKey == m_pressedKey )
        return;
    if ( key != m_pressedKey ) {
        toggleKey( m_curKey, TRUE );
        UnInvertSelectArea();
        m_pressedKey = 0;
        return;
    }
    if ( key == 0 )
        return;
    switch ( key ) {
    case 1:
        m_index = 0;
        break;
    case 2:
        m_index = 1;
        break;
    case 3:
        m_index = 2;
        break;
    }
    m_curKey = key;
    m_lastIndex = m_index;
    toggleKey( key, TRUE );
    emit signalMenuClick( key );
}

void touchModeFrameSpec::initPics( bool )
{
    QString path = QPEApplication::qpeDir();
    path += QString( "pics/np1000/inputmethod/" );
    QString dir = path;
    m_pKeymap[0].pm[0] = new QPixmap( dir + s_tmspec_menu_pic[0] );
    m_pKeymap[0].pm[1] = new QPixmap( dir + s_tmspec_menu_pic[1] );
    m_pKeymap[0].pm[2] = new QPixmap( dir + s_tmspec_menu_pic[2] );
    QPixmap *down = m_pKeymap[0].pm[0];
    QPixmap *up = m_pKeymap[0].pm[1];
    QPixmap *gray = m_pKeymap[0].pm[2];
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
        m_pKeymap[i].pm[0] = down;
        m_pKeymap[i].pm[1] = up;
        m_pKeymap[i].pm[2] = gray;
    }
}

touchModeFrameSpec::touchModeFrameSpec( QWidget *parent, const char *name, WFlags f )
    : QWidget( parent, name, f ), m_curIM( 0 )
{
    m_curMenu = -1;
    m_bSkipHide = FALSE;
    setGeometry( QRect( 25, 0, 295, 110 ) );
    m_pKeymap = s_tKeymap_touchModeSpec;
    initPics( FALSE );
    connect( this, SIGNAL(signalMenuClick(int)), this, SLOT(slotMenuClick(int)) );
    setMenuEnable( FALSE );
    // The tab of the last special input method if it is accepted, else the first enabled one.
    int i;
    if ( curIME & 0xe0 ) {
        for ( i = 1; i < 4; i++ ) {
            if ( ( imid2index3[i] & curIME ) && ( s_wAvailableId & curIME ) )
                break;
        }
    } else {
        for ( i = 1; i < 4; i++ ) {
            if ( m_pKeymap[i].enabled )
                break;
        }
    }
    if ( i == 4 )
        i = 1;
    m_curKey = i;
    m_index = m_curKey - 1;
    toggleKey( m_curKey, TRUE );
    emit signalMenuClick( m_curKey );
    m_lastIndex = m_index;
}

// Vendor quirk kept: the records stay in the list until clear().
touchModeFrameSpec::~touchModeFrameSpec()
{
    for ( int i = 0; i < m_imList.count(); i++ ) {
        m_imList[i].releaseInterface();
    }
    if ( m_curIM ) {
        m_curIM->widget = 0;
        m_curIM = 0;
    }
    m_imList.clear();
    releasePics( TRUE );
}

// Loads the plugin file `lib` and unloads the one before.
void touchModeFrameSpec::loadInputMethod( QString lib )
{
    if ( !lib )
        return;
    InputMethodInterface *iface = 0;
    QLibrary *library = new QLibrary( lib );
    if ( library->queryInterface( IID_InputMethod, (QUnknownInterface **)&iface ) == QS_OK ) {
        InputMethod input;
        input.newIM = FALSE;
        input.library = library;
        input.libName = lib;
        input.interface = iface;
        input.widget = iface->inputMethod( this, WStyle_Customize | WStyle_StaysOnTop
                                                 | WGroupLeader | WStyle_Tool );
        m_imList.prepend( input );
        m_curIM = &m_imList.first();
        if ( m_curIM->widget )
            m_curIM->widget->show();
    } else {
        delete library;
        return;
    }
    if ( m_imList.count() > 1 ) {
        m_imList[1].releaseInterface();
        m_imList.remove( m_imList.at( 1 ) );
    }
}

// Tab `menu` selected: loads its input method and tells the edit widgets.
void touchModeFrameSpec::slotMenuClick( int menu )
{
    if ( m_curMenu == menu )
        return;
    m_curMenu = menu;
    ushort id = 0;
    QString path = QPEApplication::qpeDir() + "plugins/nminputmethod/";
    QString lib = "";
    switch ( menu ) {
    case 1:
        lib = "libtouch-japan.so";
        id = 0x20;
        break;
    case 2:
        lib = "libtouch-korea.so";
        id = 0x40;
        break;
    case 3:
        lib = "libtouch-russia.so";
        id = 0x80;
        break;
    }
    {
        QByteArray data;
        QDataStream s( data, IO_WriteOnly );
        s << id;
        QCopChannel::send( "QPE/QLineEdit", "setCurInputMethod(unsigned short)", data );
    }
    {
        QByteArray data;
        QDataStream s( data, IO_WriteOnly );
        s << id;
        QCopChannel::send( "QPE/QMultiLineEdit", "setCurInputMethod(unsigned short)", data );
    }
    curIME = id;
    s_wCurInputId = id;
    path += lib;
    loadInputMethod( path );
}

// ---- touchModeFrameChn ----

void touchModeFrameChn::showInputMethod()
{
}

void touchModeFrameChn::showInputMethod( ushort )
{
}

void touchModeFrameChn::hideInputMethod()
{
}

void touchModeFrameChn::hideInputMethod( ushort )
{
}

void touchModeFrameChn::preLoadInputMethod()
{
}

void touchModeFrameChn::FrameSize()
{
}

void touchModeFrameChn::loadInputMethod()
{
}

void touchModeFrameChn::unloadInputMethod()
{
}

// The tab under (x, y), enabled ones only; 0 if none.
// Residue: a constant hoisted differently and an `andi` on the return value (8 lines;
// the same as in the other plugins).
ushort touchModeFrameChn::CheckClickArea( int x, int y )
{
    for ( T_NMSoftKeymap *k = m_pKeymap + 1; k->key != 0xffff; k++ ) {
        if ( k->enabled && x >= k->rect.left() && x <= k->rect.right()
             && y >= k->rect.top() && y <= k->rect.bottom() )
            return k->key;
    }
    return 0;
}

// Deletes the pictures (shared by consecutive entries).
void touchModeFrameChn::releasePics( bool )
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
        m_pKeymap[i].pressed = FALSE;
        m_pKeymap[i].toggled = FALSE;
        m_pKeymap[i].enabled = TRUE;
    }
}

// Loads the input method selected meanwhile, if the loaded one is another.
void touchModeFrameChn::showEvent( QShowEvent *e )
{
    if ( m_curIM ) {
        if ( m_curIM->id() == curIME )
            m_curIM->widget->show();
        else
            loadInputMethod( curIME );
    }
    QWidget::showEvent( e );
}

// Hides the whole mode bar.
void touchModeFrameChn::hideEvent( QHideEvent * )
{
    if ( m_bSkipHide ) {
        m_bSkipHide = FALSE;
        return;
    }
    if ( parentWidget() )
        parentWidget()->hide();
}

void touchModeFrameChn::drawKeyPixmap( QPainter *, T_NMSoftKeymap *k )
{
    if ( !k || !k->key || !m_pKeymap->pm[0] )
        return;
    QPainter p( this );
    if ( k->enabled ) {
        QPixmap *pm;
        if ( k->toggled || k->pressed )
            pm = k->pm[0];
        else
            pm = k->pm[1];
        p.drawPixmap( k->rect.x(), k->rect.y(), *pm,
                      k->rect.x(), k->rect.y(), k->rect.width(), k->rect.height() );
    } else {
        p.drawPixmap( k->rect.x(), k->rect.y(), *k->pm[2],
                      k->rect.x(), k->rect.y(), k->rect.width(), k->rect.height() );
    }
}

// Residue: compare operand order in the key search (2 lines).
void touchModeFrameChn::grayKey( ushort key, bool gray )
{
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
        if ( m_pKeymap[i].key == key ) {
            m_pKeymap[i].enabled = !gray;
            drawKeyPixmap( &m_painter, &m_pKeymap[i] );
            break;
        }
    }
}

// Grays the tabs of the input methods the focus widget does not accept.
void touchModeFrameChn::setMenuEnable( bool )
{
    for ( int i = 1; i < 5; i++ ) {
        if ( s_wAvailableId & imid2index2[i] )
            grayKey( i, FALSE );
        else
            grayKey( i, TRUE );
    }
}

// Residue: compare operand order in the key search (2 lines).
void touchModeFrameChn::toggleKey( ushort key, bool on )
{
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
        if ( m_pKeymap[i].key == key ) {
            m_pKeymap[i].pressed = FALSE;
            if ( m_pKeymap[i].toggled != on ) {
                m_pKeymap[i].toggled = on;
                drawKeyPixmap( &m_painter, &m_pKeymap[i] );
            }
            break;
        }
    }
}

// The next enabled tab. FALSE when it is time for the main column to go on: after the last
// tab, or when there is no other.
// Residue: the place of a `move` and one compare operand order (4 lines).
bool touchModeFrameChn::switchIME()
{
    if ( m_lastIndex == 0 && m_index == 3 && ( s_wAvailableId & 0xf5 ) ) {
        toggleKey( m_curKey, FALSE );
        return FALSE;
    }
    int oldIndex = m_index;
    ushort oldKey = m_curKey;
    int i = 0;
    do {
        i++;
        m_index = ( m_index + 1 ) % 4;
        m_curKey = switch_order_in_turns2[m_index];
        if ( m_pKeymap[m_curKey].enabled ) {
            if ( m_index != m_lastIndex ) {
                toggleKey( oldKey, FALSE );
                m_pressedKey = 0;
                toggleKey( m_curKey, TRUE );
                emit signalMenuClick( m_curKey );
                return TRUE;
            }
            break;
        }
    } while ( i < 4 );
    m_curKey = oldKey;
    m_index = oldIndex;
    return FALSE;
}

void touchModeFrameChn::DrawKeyboard( QPainter &painter )
{
    QPainter p( this );
    p.fillRect( 0, 0, width(), height(), QBrush( white ) );
    p.drawPixmap( 0, 0, *m_pKeymap->pm[1] );
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ )
        drawKeyPixmap( &painter, &m_pKeymap[i] );
    toggleKey( m_curKey, TRUE );
    setMenuEnable( TRUE );
}

void touchModeFrameChn::DrawFunction()
{
    DrawKeyboard( m_keyPainter );
    bitBlt( this, 0, 0, &m_pixmap );
}

void touchModeFrameChn::paintEvent( QPaintEvent * )
{
    DrawFunction();
}

// Selects the tab of input method `id`, if it is accepted.
void touchModeFrameChn::loadInputMethod( ushort id )
{
    for ( int i = 0; i < 5; i++ ) {
        if ( ( id & imid2index2[i] ) && ( id & s_wAvailableId ) ) {
            toggleKey( m_curKey, FALSE );
            m_curKey = i;
            m_index = i - 1;
            toggleKey( m_curKey, TRUE );
            emit signalMenuClick( m_curKey );
            break;
        }
    }
}

// Draws the pressed tab down.
// Residue: compare operand order in the key search (2 lines).
void touchModeFrameChn::InvertSelectArea()
{
    if ( m_pressedKey == 0 ) {
        printf( "+++++++++++  %s: Line %d \n", __FUNCTION__, 925 );      // the vendor's __LINE__
        return;
    }
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
        if ( m_pKeymap[i].key == m_pressedKey ) {
            m_pKeymap[i].pressed = TRUE;
            drawKeyPixmap( &m_painter, &m_pKeymap[i] );
            break;
        }
    }
}

// Residue: compare operand order in the key search (2 lines).
void touchModeFrameChn::UnInvertSelectArea()
{
    if ( m_pressedKey == 0 )
        return;
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
        if ( m_pKeymap[i].key == m_pressedKey ) {
            m_pKeymap[i].pressed = FALSE;
            drawKeyPixmap( &m_painter, &m_pKeymap[i] );
            break;
        }
    }
}

void touchModeFrameChn::mousePressEvent( QMouseEvent *e )
{
    ushort key = CheckClickArea( e->x(), e->y() );
    m_pressedKey = key;
    if ( key != 0 && key != m_curKey ) {
        toggleKey( m_curKey, FALSE );
        InvertSelectArea();
    }
}

void touchModeFrameChn::mouseReleaseEvent( QMouseEvent *e )
{
    ushort key = CheckClickArea( e->x(), e->y() );
    if ( m_curKey == m_pressedKey )
        return;
    if ( key != m_pressedKey ) {
        toggleKey( m_curKey, TRUE );
        UnInvertSelectArea();
        m_pressedKey = 0;
        return;
    }
    if ( key == 0 )
        return;
    switch ( key ) {
    case 1:
        m_index = 0;
        break;
    case 2:
        m_index = 1;
        break;
    case 3:
        m_index = 2;
        break;
    case 4:
        m_index = 3;
        break;
    }
    m_curKey = key;
    m_lastIndex = m_index;
    toggleKey( key, TRUE );
    emit signalMenuClick( key );
}

void touchModeFrameChn::initPics( bool )
{
    QString path = QPEApplication::qpeDir();
    path += QString( "pics/np1000/inputmethod/" );
    QString dir = path;
    m_pKeymap[0].pm[0] = new QPixmap( dir + s_tmchn_menu_pic[0] );
    m_pKeymap[0].pm[1] = new QPixmap( dir + s_tmchn_menu_pic[1] );
    m_pKeymap[0].pm[2] = new QPixmap( dir + s_tmchn_menu_pic[2] );
    QPixmap *down = m_pKeymap[0].pm[0];
    QPixmap *up = m_pKeymap[0].pm[1];
    QPixmap *gray = m_pKeymap[0].pm[2];
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
        m_pKeymap[i].pm[0] = down;
        m_pKeymap[i].pm[1] = up;
        m_pKeymap[i].pm[2] = gray;
    }
}

touchModeFrameChn::touchModeFrameChn( QWidget *parent, const char *name, WFlags f )
    : QWidget( parent, name, f ), m_curIM( 0 )
{
    m_curMenu = -1;
    m_bSkipHide = FALSE;
    setGeometry( QRect( 25, 0, 295, 110 ) );
    m_pKeymap = s_tKeymap_touchModeChn;
    initPics( FALSE );
    connect( this, SIGNAL(signalMenuClick(int)), this, SLOT(slotMenuClick(int)) );
    int key = 0;
    for ( int i = 1; i < 5; i++ ) {
        if ( imid2index2[i] & curIME ) {
            key = i;
            break;
        }
    }
    if ( key == 0 ) {
        key = 1;
        curIME = 0x8;
    }
    m_curKey = key;
    m_index = m_curKey - 1;
    toggleKey( m_curKey, TRUE );
    emit signalMenuClick( m_curKey );
    m_lastIndex = m_index;
}

// Vendor quirk kept: the records stay in the list until clear().
touchModeFrameChn::~touchModeFrameChn()
{
    for ( int i = 0; i < m_imList.count(); i++ ) {
        m_imList[i].releaseInterface();
    }
    if ( m_curIM ) {
        m_curIM->widget = 0;
        m_curIM = 0;
    }
    m_imList.clear();
    releasePics( TRUE );
}

// Loads the plugin file `lib` and unloads the one before.
void touchModeFrameChn::loadInputMethod( QString lib )
{
    if ( !lib )
        return;
    InputMethodInterface *iface = 0;
    QLibrary *library = new QLibrary( lib );
    if ( library->queryInterface( IID_InputMethod, (QUnknownInterface **)&iface ) == QS_OK ) {
        InputMethod input;
        input.newIM = FALSE;
        input.library = library;
        input.libName = lib;
        input.interface = iface;
        input.widget = iface->inputMethod( this, WStyle_Customize | WStyle_StaysOnTop
                                                 | WGroupLeader | WStyle_Tool );
        m_imList.prepend( input );
        m_curIM = &m_imList.first();
        if ( m_curIM->widget && isVisible() )
            m_curIM->widget->show();
    } else {
        delete library;
        return;
    }
    if ( m_imList.count() > 1 ) {
        m_imList[1].releaseInterface();
        m_imList.remove( m_imList.at( 1 ) );
    }
}

// Tab `menu` selected: loads its input method and tells the edit widgets. (The pinyin tab
// stands for two input methods.)
void touchModeFrameChn::slotMenuClick( int menu )
{
    if ( m_curMenu == menu && curIME != 0x8 && curIME != 0x100 )
        return;
    m_curMenu = menu;
    ushort id = 0;
    QString path = QPEApplication::qpeDir() + "plugins/nminputmethod/";
    QString lib = "";
    switch ( menu ) {
    case 1:
        if ( s_wAvailableId & 0x8 ) {
            lib = "libtouch-pinyin.so";
            id = 0x8;
        } else {
            lib = "libtouch-gupinyin.so";
            id = 0x100;
        }
        break;
    case 2:
        lib = "libtouch-bushou.so";
        id = 0x2000;
        break;
    case 3:
        lib = "libtouch-wubi.so";
        id = 0x800;
        break;
    case 4:
        lib = "libtouch-bihua.so";
        id = 0x1000;
        break;
    }
    {
        QByteArray data;
        QDataStream s( data, IO_WriteOnly );
        s << id;
        QCopChannel::send( "QPE/QLineEdit", "setCurInputMethod(unsigned short)", data );
    }
    {
        QByteArray data;
        QDataStream s( data, IO_WriteOnly );
        s << id;
        QCopChannel::send( "QPE/QMultiLineEdit", "setCurInputMethod(unsigned short)", data );
    }
    curIME = id;
    s_wCurInputId = id;
    path += lib;
    loadInputMethod( path );
}

// ---- touchModeFrame ----

void touchModeFrame::FrameSize()
{
}

void touchModeFrame::preLoadInputMethod()
{
}

void touchModeFrame::loadInputMethod()
{
}

void touchModeFrame::unloadInputMethod()
{
}

void touchModeFrame::moveEvent( QMoveEvent * )
{
}

void touchModeFrame::UnInvertSelectArea()
{
}

// Deletes the pictures (shared by consecutive entries).
void touchModeFrame::releasePics( bool )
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
}

void touchModeFrame::hideInputMethod( ushort )
{
}

// The lowest input-method id the focus widget accepts, after the default rules: pinyin
// excludes ancient pinyin, and either brings the other Chinese input methods along.
// Residue: only the address of s_wAvailableId (2 lines; .data starts 16 bytes lower).
ushort touchModeFrame::getIdByDefRule()
{
    if ( s_wAvailableId == 0 )
        s_wAvailableId = 0x39ff;
    if ( s_wAvailableId & 0x8 )
        s_wAvailableId &= ~0x100;
    if ( s_wAvailableId & 0x108 )
        s_wAvailableId |= 0x3800;
    for ( int i = 0; i < 16; i++ ) {
        ushort id = s_wAvailableId & ( 1 << i );
        if ( id )
            return id;
    }
    return 0;
}

// Moves the bar out of the way of the cursor: to the top of the screen when it is below
// y 130, else to the bottom. TRUE if moved.
bool touchModeFrame::adjustPostion( int y, int height )
{
    static const int im_top[2] = { 0, 130 };
    int position;
    if ( height < 110 )
        position = 1;
    else if ( y > 130 )
        position = 0;
    else if ( y == 130 )
        position = 1;
    else
        return FALSE;
    if ( position == m_position )
        return FALSE;
    m_position = position;
    qApp->processEvents();
    QWSServer::processEventQueue();
    move( 0, 65 );
    qApp->processEvents();
    QWSServer::processEventQueue();
    move( 0, im_top[m_position] );
    qApp->processEvents();
    QWSServer::processEventQueue();
    return TRUE;
}

// A click on a random tab every 200 ms (whatever the argument).
void touchModeFrame::randomSwitchTest( bool )
{
    m_timer.start( 200 );
}

void touchModeFrame::hideEvent( QHideEvent *e )
{
    if ( m_bSkipHide ) {
        m_bSkipHide = FALSE;
        return;
    }
    QWidget::hideEvent( e );
}

void touchModeFrame::showEvent( QShowEvent *e )
{
    if ( m_pressedKey == 3 && m_chn )
        m_chn->show();
    else if ( m_pressedKey == 5 && m_spec )
        m_spec->show();
    else if ( m_curIM && m_curIM->widget )
        m_curIM->widget->show();
    QWidget::showEvent( e );
}

// Draws the column: the picture of a tab shows the whole column with the tab down. A
// disabled tab is drawn over it from the gray picture of the pressed one.
// Residue: block layout and register choice in the disabled branch (50 lines).
void touchModeFrame::drawKeyPixmap( QPainter *, T_NMSoftKeymap *k )
{
    if ( !k ) {
        printf( "----Line %d \n", 1550 );        // the vendor's __LINE__
        return;
    }
    QPainter p( this );
    if ( !k->enabled ) {
        QRect r = k->rect;
        r.setTop( r.top() - ( k->key < m_pressedKey && k->key != 1 ? 5 : 0 ) );
        p.drawPixmap( r.x(), r.y(), *s_tKeymap_touchMode[m_pressedKey + 1].pm[2],
                      r.x(), r.y(), r.width(), r.height() );
    } else {
        p.drawPixmap( 0, 0, k->toggled || k->pressed ? *k->pm[0] : *k->pm[1], 0, 0, 25, 110 );
    }
}

// Residue: compare operand order in the key search (2 lines).
void touchModeFrame::grayKey( ushort key, bool gray )
{
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
        if ( m_pKeymap[i].key == key ) {
            m_pKeymap[i].enabled = !gray;
            if ( gray )
                drawKeyPixmap( &m_painter, &m_pKeymap[i] );
            break;
        }
    }
}

// Grays the tabs of the input methods the focus widget does not accept.
void touchModeFrame::setMenuEnable( bool )
{
    for ( int i = 1; i < 6; i++ ) {
        if ( s_wAvailableId & imid2index1[i] )
            grayKey( i, FALSE );
        else
            grayKey( i, TRUE );
    }
}

// The input methods the focus widget accepts (0: all).
// Residue: only the address of s_wAvailableId (2 lines; .data starts 16 bytes lower).
void touchModeFrame::setInputMethods( ushort ids )
{
    ids &= 0x39ff;
    if ( ids & 0x8 )
        ids &= 0xfeff;
    if ( s_wAvailableId == ids )
        return;
    if ( ids == 0 )
        s_wAvailableId = 0x39ff;
    else
        s_wAvailableId = ids;
    if ( ids & 0x100 )
        touchModeFrameChn::curIME = 0x100;
    else
        touchModeFrameChn::curIME = 0x8;
    if ( s_wAvailableId & 0x108 )
        s_wAvailableId |= 0x3800;
    setMenuEnable( TRUE );
}

void touchModeFrame::DrawKeyboard( QPainter &p )
{
    drawKeyPixmap( &p, &m_pKeymap[m_pressedKey + 1] );
    bitBlt( this, 0, 0, &m_pixmap );
    setMenuEnable( TRUE );
}

void touchModeFrame::DrawFunction()
{
    DrawKeyboard( m_keyPainter );
}

void touchModeFrame::paintEvent( QPaintEvent * )
{
    DrawFunction();
}

// Residue: compare operand order in the key search (2 lines).
void touchModeFrame::toggleKey( ushort key, bool on )
{
    for ( int i = 1; m_pKeymap[i].key != 0xffff; i++ ) {
        if ( m_pKeymap[i].key == key ) {
            m_pKeymap[i].pressed = FALSE;
            if ( m_pKeymap[i].toggled != on ) {
                m_pKeymap[i].toggled = on;
                drawKeyPixmap( &m_painter, &m_pKeymap[i] );
            }
            break;
        }
    }
}

// Draws the pressed tab down.
// Residue: compare operand order in the key search (2 lines).
void touchModeFrame::InvertSelectArea()
{
    if ( m_pressedKey == 0 )
        return;
    for ( int i = 2; m_pKeymap[i].key != 0xffff; i++ ) {
        if ( m_pKeymap[i].key == m_pressedKey ) {
            m_pKeymap[i].pressed = TRUE;
            drawKeyPixmap( &m_painter, &m_pKeymap[i] );
            break;
        }
    }
    setMenuEnable( TRUE );
}

// Selects the tab of input method `id`, if it is accepted.
void touchModeFrame::loadInputMethod( ushort id )
{
    for ( int i = 0; i < 6; i++ ) {
        if ( ( id & imid2index1[i] ) && ( id & s_wAvailableId ) ) {
            m_index = i - 1;
            m_pressedKey = i;
            m_curKey = i;
            InvertSelectArea();
            emit signalMenuClick( m_pressedKey );
            break;
        }
    }
}

// 6 s after the start: loads the handwriting plugin.
void touchModeFrame::slotLoadDefaultIME()
{
    s_wAvailableId = 0x39ff;
    loadInputMethod( 0x10 );
}

// F2: the next input method, first within the second column.
// Residue: the vendor stores m_pressedKey once more next to m_curKey (1 line).
void touchModeFrame::switchIME()
{
    if ( m_pressedKey == 3 && m_chn->isVisible() ) {
        if ( m_chn->switchIME() )
            return;
    } else if ( m_pressedKey == 5 && m_spec->isVisible() ) {
        if ( m_spec->switchIME() )
            return;
    }
    int oldIndex = m_index;
    ushort oldKey = m_pressedKey;
    int i = 0;
    do {
        i++;
        m_index = ( m_index + 1 ) % 5;
        m_pressedKey = switch_order_in_turns1[m_index];
        if ( m_pKeymap[m_pressedKey + 1].enabled ) {
            /* Residual: the vendor stores the same value in m_pressedKey once more here. */
            m_curKey = m_pressedKey;
            InvertSelectArea();
            emit signalMenuClick( m_pressedKey );
            if ( !isVisible() )
                show();
            return;
        }
    } while ( i < 5 );
    m_pressedKey = oldKey;
    m_index = oldIndex;
}

void touchModeFrame::slotTimeOut()
{
    srand( time( 0 ) );
    int x = rand() % 25;
    int y = rand() % 110 + 130;
    QWSServer::sendMouseEvent( QPoint( x, y ), 1 );
    QWSServer::sendMouseEvent( QPoint( x, y ), 0 );
}

// The tab under (x, y), enabled ones only; 0 if none.
// Residue: a constant hoisted differently and an `andi` on the return value (8 lines;
// the same as in the other plugins).
ushort touchModeFrame::CheckClickArea( int x, int y )
{
    for ( T_NMSoftKeymap *k = m_pKeymap + 2; k->key != 0xffff; k++ ) {
        if ( k->enabled && x >= k->rect.left() && x <= k->rect.right()
             && y >= k->rect.top() && y <= k->rect.bottom() )
            return k->key;
    }
    return 0;
}

void touchModeFrame::mouseReleaseEvent( QMouseEvent *e )
{
    ushort key = CheckClickArea( e->x(), e->y() );
    if ( m_curKey == m_pressedKey )
        return;
    if ( key != m_pressedKey ) {
        m_pressedKey = m_curKey;
        InvertSelectArea();
        return;
    }
    if ( key == 0 ) {
        m_pressedKey = m_curKey;
        return;
    }
    switch ( key ) {
    case 1:
        m_index = 0;
        break;
    case 2:
        m_index = 1;
        break;
    case 3:
        m_index = 2;
        break;
    case 4:
        m_index = 3;
        break;
    case 5:
        m_index = 4;
        break;
    }
    m_curKey = key;
    emit signalMenuClick( key );
}

void touchModeFrame::mousePressEvent( QMouseEvent *e )
{
    ushort key = CheckClickArea( e->x(), e->y() );
    m_pressedKey = key;
    if ( key == 0 || m_curKey == key )
        return;
    InvertSelectArea();
}

void touchModeFrame::initPics( bool )
{
    QString path = QPEApplication::qpeDir();
    path += QString( "pics/np1000/inputmethod/" );
    QString dir = path;
    for ( int i = 1; i < 7; i++ ) {
        QString pic = dir + s_tm_menu_pic[i][0];
        m_pKeymap[i].pm[0] = new QPixmap( pic );
        m_pKeymap[i].pm[1] = m_pKeymap[i].pm[0];
        pic = dir + s_tm_menu_pic[i][1];
        m_pKeymap[i].pm[2] = new QPixmap( pic );
    }
}

// Vendor quirk kept: `i` goes on while the list shrinks, so every other record is skipped
// (there is one at most), and the interface is not released.
touchModeFrame::~touchModeFrame()
{
    for ( int i = 0; i < m_imList.count(); i++ ) {
        InputMethod &im = m_imList[i];
        im.library->unload();
        if ( im.library ) {
            delete im.library;
            im.library = 0;
        }
        m_imList.remove( m_imList.at( i ) );
    }
    releasePics( FALSE );
}

void touchModeFrame::hideInputMethod()
{
    hide();
    QCopChannel::send( "QPE/IMEStatus", "imeHide()" );
    QCopChannel::send( "QPE/handwrite", "hideFullScreenWidget()" );
    QCopChannel::send( "QPE/KeyInput", "hideKeyInput()" );
}

// Shows the bar with input method `id`, or a default one if that is not accepted. Not over
// an active window of the server's own.
void touchModeFrame::showInputMethod( ushort id )
{
    if ( qApp->activeWindow() )
        return;
    if ( id & s_wAvailableId )
        id &= s_wAvailableId;
    else
        id = getIdByDefRule();
    if ( s_wCurInputId != id ) {
        m_curId = id;
        loadInputMethod( id );
    }
    qApp->processEvents();
    show();
    qApp->processEvents();
    {
        QByteArray data;
        QDataStream s( data, IO_WriteOnly );
        s << height();
        QCopChannel::send( "QPE/IMEStatus", "imeShow(int)", data );
    }
}

void touchModeFrame::showInputMethod()
{
    if ( qApp->activeWindow() )
        return;
    if ( !m_curIM || !( m_curId & s_wAvailableId ) ) {
        m_curId = getIdByDefRule();
        loadInputMethod( m_curId );
    }
    {
        QByteArray data;
        QDataStream s( data, IO_WriteOnly );
        s << height();
        QCopChannel::send( "QPE/IMEStatus", "imeShow(int)", data );
    }
    qApp->processEvents();
    show();
    qApp->processEvents();
}

// QPE/IME and QPE/TaskBar.
void touchModeFrame::slotReceiveMsg( const QCString &msg, const QByteArray &data )
{
    if ( "" == msg )
        return;
    if ( "imeEnableShow()" == msg )
        m_bEnableShow = TRUE;
    else if ( "imeUnableShow()" == msg )
        m_bEnableShow = FALSE;
    if ( !m_bEnableShow )
        return;
    ushort id = 0;
    if ( "hideInputMethod(unsigned short)" == msg ) {
        QDataStream s( data, IO_ReadOnly );
        s >> id;
        hideInputMethod();
    } else if ( "hideInputMethod()" == msg ) {
        hideInputMethod();
    } else if ( "hideInputMethodFocusOut()" == msg ) {
    } else if ( "showInputMethodAlwaysOn()" == msg ) {
        s_alwayOn_delay = TRUE;
    } else if ( "showInputMethod()" == msg ) {
        if ( s_wCurInputId == 0 )
            showInputMethod();
        else
            showInputMethod( s_wCurInputId );
    } else if ( "setInputMethods(unsigned short)" == msg ) {
        QDataStream s( data, IO_ReadOnly );
        s >> id;
        setInputMethods( id );
    } else if ( "showInputMethodFocusIn(unsigned short)" == msg ) {
        if ( s_alwayOn_delay ) {
            QDataStream s( data, IO_ReadOnly );
            s >> id;
            s_alwayOn_delay = FALSE;
            showInputMethod( id );
        }
    } else if ( "showInputMethod(unsigned short)" == msg ) {
        QDataStream s( data, IO_ReadOnly );
        s >> id;
        showInputMethod( id );
    } else if ( "cursorPosChanged(int,int)" == msg ) {
        int x = 0;
        int y = 0;
        QDataStream s( data, IO_ReadOnly );
        s >> x;
        s >> y;
        adjustPostion( y, x );
    } else if ( "swicthIME()" == msg ) {
        switchIME();
    } else if ( "switchTest()" == msg ) {
        m_timer.start( 200 );
    }
}

touchModeFrame::touchModeFrame( QWidget *parent, const char *name, WFlags f )
    : QWidget( parent, name, f ), m_curIM( 0 ), m_chn( 0 ), m_spec( 0 ), m_bSkipHide( FALSE ),
      m_position( 1 )
{
    setGeometry( QRect( 0, 130, 320, 110 ) );
    m_pKeymap = s_tKeymap_touchMode;
    m_bEnableShow = TRUE;
    m_pressedKey = 0;
    m_curKey = 0;
    initPics( FALSE );
    QWidget::hide();
    QCopChannel *channel = new QCopChannel( "QPE/IME", this );
    connect( channel, SIGNAL(received(const QCString&,const QByteArray&)),
             this, SLOT(slotReceiveMsg(const QCString&,const QByteArray&)) );
    channel = new QCopChannel( "QPE/TaskBar", this );
    connect( channel, SIGNAL(received(const QCString&,const QByteArray&)),
             this, SLOT(slotReceiveMsg(const QCString&,const QByteArray&)) );
    connect( this, SIGNAL(signalMenuClick(int)), this, SLOT(slotMenuClick(int)) );
    m_bFirst = TRUE;
    QTimer::singleShot( 6000, this, SLOT(slotLoadDefaultIME()) );
    connect( &m_timer, SIGNAL(timeout()), this, SLOT(slotTimeOut()) );
}

// Loads the plugin file `lib` and unloads the one before.
void touchModeFrame::loadInputMethod( QString lib )
{
    if ( !lib )
        return;
    InputMethodInterface *iface = 0;
    QLibrary *library = new QLibrary( lib );
    if ( library->queryInterface( IID_InputMethod, (QUnknownInterface **)&iface ) == QS_OK ) {
        InputMethod input;
        input.newIM = FALSE;
        input.library = library;
        input.libName = lib;
        input.interface = iface;
        input.widget = iface->inputMethod( this, WStyle_Customize | WStyle_StaysOnTop
                                                 | WGroupLeader | WStyle_Tool );
        m_imList.prepend( input );
        m_curIM = &m_imList.first();
        if ( isVisible() && !m_bFirst )
            m_curIM->widget->show();
        m_bFirst = FALSE;
    } else {
        delete library;
        printf( "+++++++++++  %s: Line %d \n", __FUNCTION__, 1368 );     // the vendor's __LINE__
        return;
    }
    if ( m_imList.count() > 1 ) {
        m_imList[1].releaseInterface();
        m_imList.remove( m_imList.at( 1 ) );
    }
}

// Tab `menu` selected: loads its input method, or opens its second column, and tells the
// edit widgets. Vendor quirk kept: m_curIM is cleared through the pointer into the list
// after its record has been removed.
void touchModeFrame::slotMenuClick( int menu )
{
    m_bSkipHide = TRUE;
    ushort id = 0;
    QString lib = "";
    QString path = QPEApplication::qpeDir() + "plugins/nminputmethod/";
    switch ( menu ) {
    case 1:
        lib = "libtouch-handpanal.so";
        id = 0x10;
        break;
    case 2:
        lib = "libengnum.so";
        id = 0x1;
        break;
    case 3:
        if ( !m_chn ) {
            touchModeFrameChn::curIME = m_curId;
            m_chn = new touchModeFrameChn( this, "touchframeChn", WStyle_Customize | WStyle_StaysOnTop
                                       | WGroupLeader | WStyle_Tool );
        } else if ( s_wCurInputId != m_curId ) {
            m_chn->loadInputMethod( m_curId );
        }
        if ( isVisible() && m_chn )
            m_chn->show();
        for ( int i = m_imList.count(); i-- > 0; ) {
            m_imList[i].releaseInterface();
            m_imList.remove( m_imList.at( i ) );
        }
        if ( m_curIM ) {
            m_curIM->widget = 0;
            m_curIM = 0;
        }
        if ( m_spec ) {
            delete m_spec;
            m_spec = 0;
        }
        return;
    case 4:
        lib = "libtouch-symbol.so";
        id = 0x4;
        break;
    case 5:
        if ( !m_spec ) {
            touchModeFrameSpec::curIME = m_curId;
            m_spec = new touchModeFrameSpec( this, "specFrame", WStyle_Customize | WStyle_StaysOnTop
                                       | WGroupLeader | WStyle_Tool );
        } else if ( s_wCurInputId != m_curId ) {
            m_spec->loadInputMethod( m_curId );
        }
        if ( isVisible() && m_spec )
            m_spec->show();
        for ( int i = m_imList.count(); i-- > 0; ) {
            m_imList[i].releaseInterface();
            m_imList.remove( m_imList.at( i ) );
        }
        if ( m_curIM ) {
            m_curIM->widget = 0;
            m_curIM = 0;
        }
        if ( m_chn ) {
            delete m_chn;
            m_chn = 0;
        }
        return;
    }
    if ( m_spec ) {
        delete m_spec;
        m_spec = 0;
    }
    if ( m_chn ) {
        delete m_chn;
        m_chn = 0;
    }
    {
        QByteArray data;
        QDataStream s( data, IO_WriteOnly );
        s << id;
        QCopChannel::send( "QPE/QLineEdit", "setCurInputMethod(unsigned short)", data );
    }
    {
        QByteArray data;
        QDataStream s( data, IO_WriteOnly );
        s << id;
        QCopChannel::send( "QPE/QMultiLineEdit", "setCurInputMethod(unsigned short)", data );
    }
    s_wCurInputId = id;
    path += lib;
    loadInputMethod( path );
}
