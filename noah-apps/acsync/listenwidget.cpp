// listenwidget.cpp: 视听新时空, listen to a text and repeat parts of it
#include <qmap.h>
#include "listenwidget.h"
#include "acwidget.h"
#include "button3state.h"
#include "vntplay.h"
#include <captureword.h>
#include <speakword.h>
#include <qapplication.h>
#include <qdatetime.h>
#include <qtimer.h>
#include <qlineedit.h>
#include <qfileinfo.h>
#include <qmessagebox.h>
#include <qpixmap.h>
#include <qscrollbar.h>
#include <qtextcodec.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define PICTURES QString( QPEApplication::qpeDir() += QString( "pics/np1000/Acsync/" ) )

// see crazywidget.cpp
int LSBnDefState[6][8] = {
    { 1, 1, 1, 1, 1, 1, 1, 1 }, { 1, 0, 0, 0, 0, 0, 1, 1 }, { 1, 1, 0, 0, 0, 0, 1, 1 },
    { 1, 1, 0, 0, 0, 0, 1, 1 }, { 1, 1, 0, 0, 1, 0, 1, 1 }, { 1, 1, 0, 0, 0, 1, 1, 1 }
};
int LSBnCurState[6][8] = {
    { 1, 1, 1, 1, 1, 1, 1, 1 }, { 1, 0, 0, 0, 0, 0, 1, 1 }, { 1, 1, 0, 0, 0, 0, 1, 1 },
    { 1, 1, 0, 0, 0, 0, 1, 1 }, { 1, 1, 0, 0, 1, 0, 1, 1 }, { 1, 1, 0, 0, 0, 1, 1, 1 }
};
const char *LisimgArray[1] = { "volume.png" };
const char *LisimgArrayDown[1] = { "volume_clk.png" };

// 0, 1: the first sentence of the part to repeat is set, 2: the last too
static int abCount;

void ListenWidget::ButtonClicked( WindowDecorationInterface::Button button )
{
#ifndef __mips__
    if ( button != 4 )
        return;                         // Vendor bug: not checked
#endif
    ( this->*m_titleButton[button - 4] )();
}

void ListenWidget::nextPage()
{
    if ( iCurSelBn != AC_READ )
        ac_scroll = 1;
}

void ListenWidget::prevPage()
{
    if ( iCurSelBn != AC_READ )
        ac_scroll = 2;
}

QImage ListenWidget::GetButtonImage( WindowDecorationInterface::Button button, int state ) const
{
    return QImage( PICTURES + GetButtonImageSrc( button, state ).ascii() );
}

void ListenWidget::setCurFilePath( QString path )
{
    m_path = path;
    memcpy( LSBnCurState, LSBnDefState, sizeof( LSBnDefState ) );
    procPlayOrPause();
}

void ListenWidget::procPlayOrPause()
{
    if ( m_paused )
        procPlay();
    else
        proPause();
}

bool ListenWidget::event( QEvent *e )
{
    if ( e->type() != QEvent::WindowActivate )
        return QWidget::event( e );
    if ( m_tVntPlay.stopped ) {
        m_tVntPlay.moved = 1;
        m_tVntPlay.stopped = 0;
        procPlay();
    }
    return QWidget::event( e );
}

void ListenWidget::procPlay()
{
    m_paused = FALSE;
    m_tVntPlay.state = VP_PLAYING;
    usleep( 20000 );
    m_play->setPixmap( AC_PICTURES( pause ) );
    m_play->update();
    m_scroll->setEnabled( TRUE );
    if ( m_first ) {
        iCurSelBn = AC_PLAY;
        setBnState( AC_PLAY );
        if ( parseData() ) {
            m_tVntPlay.ready = 0;
            QMessageBox::information( this, QObject::tr( "waring" ), QObject::tr( "lrc file error" ), tr( "OK" ) );
            quit();
            return;
        }
        setHeadNode( &m_tVntPlay );
        NM_PlaySound( &m_tVntPlay );
        m_tVntPlay.textColor = colorGroup().foreground().rgb();
        start();
    } else if ( iCurSelBn == AC_PLAY ) {
        if ( abCount != 1 )
            setBnState( AC_PLAY );
    } else if ( iCurSelBn == AC_STOP ) {
        iCurSelBn = AC_PLAY;
        setBnState( AC_PLAY );
        NM_PlaySound( &m_tVntPlay );
        setHeadNode( &m_tVntPlay );
        start();
    }
}

void ListenWidget::run()
{
    mainProc();
}

// Runs in the thread of its own until another button is down or the text is over.
void ListenWidget::mainProc()
{
    QTime time;
    int ret;
    int n;
    switch ( iCurSelBn ) {
    case AC_PLAY:
    case AC_ORDER:
        time.start();
        n = 0;
        while ( iCurSelBn == AC_PLAY || iCurSelBn == AC_ORDER ) {
            if ( time.elapsed() > 10 )
                usleep( 500 );
            if ( m_scroll && m_scroll->draggingSlider() )
                continue;
            switch ( m_tVntPlay.order ) {
            case 1:
            case 2:
            case 3:
                NM_PlayASound( &m_tVntPlay );
                break;
            }
            if ( iCurSelBn == AC_PLAY || iCurSelBn == AC_ORDER )
                AC_POST( AC_SCROLL );
            AC_NOHINT;
            AC_POST( AC_DRAW );
            usleep( 400000 );
            ret = playProcess( &m_tVntPlay, m_tVntPlay.time );
            if ( ret ) {
                if ( ret == 1 )
                    NM_NextPageVntPlay( &m_tVntPlay );
                else if ( ret == 2 )
                    NM_LastPageVntPlay( &m_tVntPlay );
                else if ( ret == VP_LEAVE )
                    return;
                NM_PlayASound( &m_tVntPlay );
                ac_scroll = 0;
            } else {
                switch ( m_tVntPlay.order ) {
                case 0:
                    if ( iCurSelBn == AC_PLAY && NM_NextPageVntPlay( &m_tVntPlay ) == 1 )
                        proStop();
                    break;
                case 1:
                    n++;
                    if ( n < 3 )
                        break;
                    n = 0;
                    if ( iCurSelBn == AC_ORDER && NM_NextPageVntPlay( &m_tVntPlay ) == 1 ) {
                        proStop();
                        return;
                    }
                    break;
                case 2:
                    if ( iCurSelBn == AC_ORDER && NM_LastPageVntPlay( &m_tVntPlay ) == 1 ) {
                        proStop();
                        return;
                    }
                    break;
                case 3:
                    if ( iCurSelBn == AC_ORDER && setRandomNode( &m_tVntPlay ) == 1 ) {
                        proStop();
                        return;
                    }
                    break;
                }
            }
        }
        break;
    case AC_READ:
again:
        m_scroll->setDisabled( TRUE );
        AC_NOHINT;
        VP_GBK_TEXT( m_tVntPlay.hint, "Listening primary voice..." );
        NM_DrawVntPlay( &m_tVntPlay, m_tVntPlay.hint );
        NM_PlayASound( &m_tVntPlay );
        ret = playProcess( &m_tVntPlay, m_tVntPlay.time );
        NM_StopSound( &m_tVntPlay );
        if ( ret == VP_LEAVE )
            return;
        AC_NOHINT;
        VP_GBK_TEXT( m_tVntPlay.hint, "Recording ..." );
        NM_DrawHintStr( &m_tVntPlay, m_tVntPlay.hint );
        NM_RecordFLVoice( &m_tVntPlay );
        ret = recordProcess( &m_tVntPlay, m_tVntPlay.time + 5000 );
        NM_StopRecord( &m_tVntPlay );
        if ( ret == VP_LEAVE )
            return;
        usleep( 400000 );
compare:
        AC_NOHINT;
        VP_GBK_TEXT( m_tVntPlay.hint, "Listening primary voice..." );
        NM_DrawHintStr( &m_tVntPlay, m_tVntPlay.hint );
        NM_PlayASound( &m_tVntPlay );
        ret = playProcess( &m_tVntPlay, m_tVntPlay.time );
        NM_StopSound( &m_tVntPlay );
        if ( ret == VP_LEAVE )
            return;
        NM_PlayFLRecord( &m_tVntPlay );
        AC_NOHINT;
        VP_GBK_TEXT( m_tVntPlay.hint, "Listening record..." );
        NM_DrawHintStr( &m_tVntPlay, m_tVntPlay.hint );
        ret = playRecord( &m_tVntPlay, m_tVntPlay.time + 5000 );
        NM_StopPlayRecord( &m_tVntPlay );
        if ( ret == VP_LEAVE )
            return;
        if ( iCurSelBn == AC_READ ) {
            setEnabled( m_play, FALSE );
            setEnabled( m_stop, FALSE );
            m_tVntPlay.state = VP_FL_PROMPT;
            AC_DrawFLPromtOnScreen( &m_tVntPlay );
            AC_FLPromtProess( &m_tVntPlay );
#ifndef __mips__
            if ( acStopped() )             // stop, or the window is closed
                return;
#endif
            switch ( m_tVntPlay.answer ) {
            case 0:
                NM_LastPageVntPlay( &m_tVntPlay );
                NM_PlayCurPageVntPlay( &m_tVntPlay, "" );
                setEnabled( m_play, TRUE );
                setEnabled( m_stop, TRUE );
                goto again;
            case 1:
                if ( NM_NextPageVntPlay( &m_tVntPlay ) == 1 ) {
                    proStop();
                    return;
                }
                NM_PlayCurPageVntPlay( &m_tVntPlay, "" );
                setEnabled( m_play, TRUE );
                setEnabled( m_stop, TRUE );
                goto again;
            case 2:
                setEnabled( m_play, TRUE );
                setEnabled( m_stop, TRUE );
                goto again;
            case 3:
                setEnabled( m_play, TRUE );
                setEnabled( m_stop, TRUE );
                NM_PlayCurPageVntPlay( &m_tVntPlay, "" );
                goto compare;
            default:
                iCurSelBn = AC_PLAY;
                setBnState( AC_PLAY );
                if ( NM_NextPageVntPlay( &m_tVntPlay ) == 1 ) {
                    proStop();
                    return;
                }
                NM_PlayASound( &m_tVntPlay );
                AC_NOHINT;
                m_tVntPlay.state = VP_PLAYING;
                start();
                break;
            }
        }
        m_scroll->setEnabled( TRUE );
        break;
    case AC_REPEAT:
        time.start();
        AC_NOHINT;
        if ( m_scroll )
            m_scroll->setDisabled( TRUE );
        VP_GBK_TEXT( m_tVntPlay.hint, "mread..." );
        NM_DrawHintStr( &m_tVntPlay, m_tVntPlay.hint );
        while ( iCurSelBn == AC_REPEAT ) {
            if ( time.elapsed() > 10 )
                usleep( 500 );
            NM_PlayCycleSound( &m_tVntPlay );
            ret = RreadplayProcess( &m_tVntPlay, m_tVntPlay.time );
            if ( ret == VP_LEAVE )
                return;
            if ( ret == 1 || ret == 2 )
                ac_scroll = 0;
        }
        NM_ClearHint( &m_tVntPlay );
        if ( m_scroll )
            m_scroll->setDisabled( FALSE );
        break;
    case AC_AB:
        AC_NOHINT;
        VP_GBK_TEXT( m_tVntPlay.hint, "a-b reread..." );
        time.start();
        while ( iCurSelBn == AC_AB ) {
            if ( time.elapsed() > 10 )
                usleep( 500 );
            if ( m_scroll && m_scroll->draggingSlider() )
                continue;
            AC_POST( AC_SCROLL );
            AC_POST( AC_DRAW );
            usleep( 400000 );
            ret = RreadplayProcess( &m_tVntPlay, m_tVntPlay.time );
            if ( ret == 0 ) {
                if ( CompareIsBnodeEnd( &m_tVntPlay ) ) {
                    NM_StopSound( &m_tVntPlay );
                    SetCurNode( &m_tVntPlay );
                    NM_PlayASound( &m_tVntPlay );
                    AC_POST( AC_SCROLL );
                } else if ( iCurSelBn == AC_AB && NM_NextPageVntPlay( &m_tVntPlay ) == 1 ) {
                    proStop();
                    return;
                }
                continue;
            } else if ( ret == 1 ) {
                if ( CompareIsBnodeEnd( &m_tVntPlay ) ) {
                    SetCurNode( &m_tVntPlay );
                    NM_PlayASound( &m_tVntPlay );
                    AC_POST( AC_SCROLL );
                    ac_scroll = 0;
                    continue;
                }
                NM_NextPageVntPlay( &m_tVntPlay );
            } else if ( ret == 2 )
                NM_LastPageVntPlay( &m_tVntPlay );
            else if ( ret == VP_LEAVE )
                return;
            NM_PlayASound( &m_tVntPlay );
            ac_scroll = 0;
        }
        break;
    }
}

ListenWidget::ListenWidget( QWidget *parent )
#ifdef NOAH_HOST_RESIZE
    : NMQWidget( parent ), m_stretch( this, QSize( 320, 214 ) )
#else
    : NMQWidget( parent )
#endif
{
    clearWFlags( WStyle_Minimize );
    QPixmap back( 320, 214 );
    back.convertFromImage( QImage( PICTURES + acPictures.back ) );
    setCaption( QObject::tr( "listen and read" ) );
    SetCustomButtons( 2 );
    setBackgroundColor( white );
    setBackgroundPixmap( back );
    setBackgroundOrigin( ParentOrigin );
    m_buttons = new QMap<int, button3State *>;

    m_play = new button3State( this );
    m_play->setPixmap( AC_PICTURES( pause ) );
    m_play->setGeometry( 2, 192, 36, 21 );
    m_buttons->insert( 0, m_play );
    connect( m_play, SIGNAL( released() ), this, SLOT( procPlayOrPause() ) );

    m_stop = new button3State( this );
    m_stop->setPixmap( AC_PICTURES( stop ) );
    m_stop->setGeometry( 41, 192, 36, 21 );
    m_buttons->insert( 1, m_stop );
    connect( m_stop, SIGNAL( released() ), this, SLOT( proStop() ) );

    m_read = new button3State( this );
    m_read->setPixmap( AC_PICTURES( follow ) );
    m_read->setGeometry( 81, 192, 36, 21 );
    m_buttons->insert( 2, m_read );
    connect( m_read, SIGNAL( released() ), this, SLOT( proRead() ) );

    m_repeat = new button3State( this );
    m_repeat->setPixmap( AC_PICTURES( repeat ) );
    m_repeat->setGeometry( 121, 192, 36, 21 );
    connect( m_repeat, SIGNAL( released() ), this, SLOT( proMRead() ) );
    m_buttons->insert( 3, m_repeat );

    m_ab = new button3State( this );
    m_ab->setPixmap( AC_PICTURES( ab ) );
    m_ab->setGeometry( 161, 192, 36, 21 );
    connect( m_ab, SIGNAL( released() ), this, SLOT( proAandB() ) );
    m_buttons->insert( 4, m_ab );

    m_order = new button3State( this );
    m_order->setPixmap( AC_PICTURES( inorder ) );
    m_order->setGeometry( 201, 192, 36, 21 );
    connect( m_order, SIGNAL( released() ), this, SLOT( proOrder() ) );
    m_buttons->insert( 5, m_order );

    m_lang = new button3State( this );
    m_lang->setPixmap( AC_PICTURES( chi_eng ) );
    m_lang->setGeometry( 241, 192, 36, 21 );
    connect( m_lang, SIGNAL( released() ), this, SLOT( proLang() ) );
    m_buttons->insert( 6, m_lang );

    m_font = new button3State( this );
    m_font->setPixmap( AC_PICTURES( font ) );
    m_font->setGeometry( 281, 192, 36, 21 );
    connect( m_font, SIGNAL( released() ), this, SLOT( proFont() ) );
    m_buttons->insert( 7, m_font );

    m_scroll = new QScrollBar( this );
    m_scroll->setLineStep( 1 );
    m_scroll->setPageStep( 1 );
    m_scroll->setTracking( FALSE );
    m_scroll->setGeometry( 300, 4, 16, 182 );
    connect( m_scroll, SIGNAL( nextPage() ), this, SLOT( nextPage() ) );
    connect( m_scroll, SIGNAL( nextLine() ), this, SLOT( nextPage() ) );
    connect( m_scroll, SIGNAL( prevPage() ), this, SLOT( prevPage() ) );
    connect( m_scroll, SIGNAL( prevLine() ), this, SLOT( prevPage() ) );
    connect( m_scroll, SIGNAL( sliderReleased() ), this, SLOT( SetPage() ) );
    setName( "ListenWidget" );
    m_first = TRUE;
    m_paused = TRUE;
    ac_scroll = 0;
    iCurSelBn = AC_PLAY;
    SetCustomButtons( 1 );
    m_titleButton[0] = &ListenWidget::ChangeVolume;
#ifdef NOAH_HOST_RESIZE
    acLayout( m_stretch, this, m_scroll );
#endif
    QWidget::showMaximized();
}

#ifdef NOAH_HOST_RESIZE
void ListenWidget::resizeEvent( QResizeEvent *e )
{
    NMQWidget::resizeEvent( e );
    m_stretch.apply();
    acResize();
    update();
}
#endif

ListenWidget::~ListenWidget()
{
    if ( m_buttons ) {
        delete m_buttons;
        m_buttons = 0;
    }
    if ( m_scroll ) {
        delete m_scroll;
        m_scroll = 0;
    }
    NM_DestroyVntPlay( &m_tVntPlay );
}

QString ListenWidget::GetButtonTip( WindowDecorationInterface::Button button )
{
    QString tip( "" );
    if ( (int)button == 4 )
        tip = tr( "change volume" );
    return tip;
}

QString ListenWidget::GetButtonImageSrc( WindowDecorationInterface::Button button, int state ) const
{
    QString src;
    src += ( state & 1 ) && ( state & 2 ) ? LisimgArrayDown[button - 4] : LisimgArray[button - 4];
    return src;
}

void ListenWidget::ChangeVolume()
{
    Global::execute( QString( "VolumeControl" ) );
}

void ListenWidget::mouseReleaseEvent( QMouseEvent *e )
{
#ifdef NOAH_HOST_PORT
    int x = e->x() - 4;                 // Vendor bug: the text begins at 4, 4
    int y = e->y() - 4;
#else
    int x = e->x();
    int y = e->y();
#endif
    char word[100];
    memset( word, 0, 100 );
    NM_RECT r = { 0, 0, AC_W - 1, AC_H };
    if ( x >= 0 && x < AC_W + 1 && y < AC_H + 1 && y >= 0 ) {
        if ( !AC_LBUTTONUPOnFLReadPrompt( &m_tVntPlay, x, y ) )
            return;
        switch ( m_tVntPlay.kind ) {
        case VP_LYRIC: {
            T_Lyric *lyric = VP_LRC( &m_tVntPlay );
            if ( !lyric->cur )
                return;
            if ( m_tVntPlay.show == VP_SHOW_TEXT ) {
                get_words_from_screen( lyric->cur->text, m_tVntPlay.memDC, &r, m_tVntPlay.rowH, x, y, word, 100 );
            } else if ( m_tVntPlay.show == VP_SHOW_CHINESE ) {
                get_words_from_screen( lyric->cur->chinese, m_tVntPlay.memDC, &r, m_tVntPlay.rowH, x, y, word, 100 );
            } else {
                // RE: vendor bug: no 0 behind the text
                char text[1000];
#ifdef __mips__
                int n = strlen( lyric->cur->text );
                memcpy( text, lyric->cur->text, n );
                memcpy( text + n, lyric->cur->chinese, strlen( lyric->cur->chinese ) );
#else
                snprintf( text, sizeof( text ), "%s%s", lyric->cur->text, lyric->cur->chinese );
#endif
                get_words_from_screen( text, m_tVntPlay.memDC, &r, m_tVntPlay.rowH, x, y, word, 100 );
            }
            break;
        }
        case VP_TNT: {
            T_TNTFile *tnt = VP_TREE( &m_tVntPlay );
            if ( !tnt->cur )
                return;
            if ( m_tVntPlay.show == VP_SHOW_TEXT ) {
                get_words_from_screen( tnt->cur->text, m_tVntPlay.memDC, &r, m_tVntPlay.rowH, x, y, word, 100 );
            } else if ( m_tVntPlay.show == VP_SHOW_CHINESE ) {
                get_words_from_screen( tnt->cur->chinese, m_tVntPlay.memDC, &r, m_tVntPlay.rowH, x, y, word, 100 );
            } else {
                char text[1000];
                int n = strlen( tnt->cur->text );
                memcpy( text, tnt->cur->text, n );
                memcpy( text + n, tnt->cur->chinese, strlen( tnt->cur->chinese ) );
#ifndef __mips__
                text[n + strlen( tnt->cur->chinese )] = 0;
#endif
                get_words_from_screen( text, m_tVntPlay.memDC, &r, m_tVntPlay.rowH, x, y, word, 100 );
            }
            break;
        }
        }
        if ( !word[0] )
            return;
        printf( "------word=%s-----------------\n", word );
        if ( r.bottom == r.top )
            return;
        if ( !m_tVntPlay.stopped )
            m_tVntPlay.stopped = 1;
        proPause();
        usleep( 300000 );
        printf( "---------usleep(300000)-----------\n" );
        int rop = NM_SetRasterOperation( m_tVntPlay.memDC, 2 );
        QRgb color = NM_SetBrushColor( m_tVntPlay.memDC, 0xffffff );
        NM_FillBox( m_tVntPlay.memDC, r.left, r.top, r.right - r.left, r.bottom - r.top );
        NM_BitBlt( m_tVntPlay.memDC, r.left, r.top, r.right - r.left, r.bottom - r.top, m_tVntPlay.dc, r.left + 5, r.top + 4, 0 );
        QString text = QTextCodec::codecForName( "gbk" )->toUnicode( word );
        QRect rect;
        rect.setLeft( r.left );
        rect.setTop( r.top );
        rect.setRight( r.right );
        rect.setBottom( r.bottom );
#ifdef NOAH_HOST_PORT
        QPoint pos( e->globalPos() );
#else
        QPoint pos( x, y + 26 );
#endif
        NM_SetBrushColor( m_tVntPlay.memDC, color );
        NM_SetRasterOperation( m_tVntPlay.memDC, rop );
        CaptureWord capture( text, rect, pos, this, "CaptureWord", TRUE );
        capture.exec( 0 );
        Speakword_Final();
    } else {
        printf( "------y=%d------------\n", y );
        printf( "------x=%d------------\n", x );
    }
}

void ListenWidget::proPause()
{
    m_paused = TRUE;
    m_tVntPlay.state = VP_PAUSED;
    usleep( 20000 );
    m_play->setPixmap( AC_PICTURES( play ) );
    m_play->update();
    if ( iCurSelBn == AC_PLAY && abCount != 1 )
        setBnState( AC_PLAY );
}

void ListenWidget::keyPressEvent( QKeyEvent *e )
{
    switch ( e->key() ) {
    case Key_Up:
        if ( m_tVntPlay.state == VP_FL_PROMPT )
            AC_OnKeyUpPrompt( &m_tVntPlay );
        else
            prevPage();
        break;
    case Key_Down:
        if ( m_tVntPlay.state == VP_FL_PROMPT )
            AC_OnKeyDownPrompt( &m_tVntPlay );
        else
            nextPage();
        break;
    case Key_Left:
        prevPage();
        break;
    case Key_Right:
        nextPage();
        break;
    case Key_Enter:
        if ( m_tVntPlay.state == VP_FL_PROMPT )
            AC_OnKeyOk( &m_tVntPlay );
        else
            proLang();
        break;
    case Key_Escape:
        if ( m_tVntPlay.state == VP_FL_PROMPT ) {
            m_tVntPlay.answer = 4;
            m_tVntPlay.state = VP_PLAYING;
        } else
            quit();
        break;
    case Key_A:
    case Key_B:
    case Key_F9:
    case Key_F10:
        if ( iCurSelBn == AC_PLAY )
            proAandB();
        break;
    case Key_Menu:
        e->accept();
        break;
    }
}

// The first time: repeat from this sentence; the second: up to this one.
void ListenWidget::proAandB()
{
    abCount++;
    if ( abCount == 1 ) {
        m_ab->setPixmap( AC_PICTURES( a ) );
        m_ab->update();
        setBnState( AC_AB );
        SetAnode( &m_tVntPlay );
    } else if ( abCount == 2 ) {
        m_tVntPlay.state = VP_STOPPED;
        iCurSelBn = AC_AB;
        usleep( 40000 );
        m_ab->setPixmap( AC_PICTURES( ab ) );
        m_ab->update();
        setEnabled( m_ab, FALSE );
        m_play->setPixmap( AC_PICTURES( pause ) );
        m_play->update();
        SetBnode( &m_tVntPlay );
        if ( SetCurNode( &m_tVntPlay ) )
            return;
        NM_PlayABSound( &m_tVntPlay );
        m_scroll->setValue( NM_GetCurPageValue( &m_tVntPlay ) );
        m_tVntPlay.state = VP_PLAYING;
        start();
    } else {
        abCount = 0;
        proStop();
    }
}

// Ends the repeating and plays on, else stops.
void ListenWidget::proStop()
{
    m_tVntPlay.state = VP_STOPPED;
    m_tVntPlay.order = 0;
    m_order->setPixmap( AC_PICTURES( inorder ) );
    m_order->update();
    m_paused = TRUE;
    AC_NOHINT;
    if ( iCurSelBn == AC_AB ) {
        iCurSelBn = AC_PLAY;
        setBnState( AC_PLAY );
        usleep( 300000 );
        SetStartBnode( &m_tVntPlay );
        m_scroll->setValue( NM_GetCurPageValue( &m_tVntPlay ) );
        m_scroll->setEnabled( TRUE );
        NM_PlayASound( &m_tVntPlay );
        m_tVntPlay.state = VP_PLAYING;
        abCount = 0;
        m_paused = FALSE;
        start();
    } else if ( iCurSelBn == AC_REPEAT ) {
        iCurSelBn = AC_PLAY;
        setBnState( AC_PLAY );
        m_play->setPixmap( AC_PICTURES( pause ) );
        m_play->update();
        usleep( 300000 );
        NM_PlayASound( &m_tVntPlay );
        m_tVntPlay.state = VP_PLAYING;
        m_scroll->setEnabled( TRUE );
        m_paused = FALSE;
        start();
    } else {
        m_play->setPixmap( AC_PICTURES( play ) );
        m_play->update();
        iCurSelBn = AC_STOP;
        if ( abCount == 1 ) {
            m_ab->setPixmap( AC_PICTURES( ab ) );
            m_ab->update();
            abCount = 0;
        }
        setBnState( iCurSelBn );
        usleep( 300000 );
        NM_StopSound( &m_tVntPlay );
        setHeadNode( &m_tVntPlay );
        m_scroll->setValue( 0 );
        m_scroll->setEnabled( FALSE );
        NM_TypeSetVntPlay( &m_tVntPlay );
        NM_DrawVntPlay( &m_tVntPlay, 0 );
        NM_ClearHint( &m_tVntPlay );
    }
}

void ListenWidget::proRead()
{
    iCurSelBn = AC_READ;
    setBnState( iCurSelBn );
    m_play->setPixmap( AC_PICTURES( pause ) );
    m_play->update();
    m_scroll->setDisabled( TRUE );
    m_tVntPlay.state = VP_STOPPED;
    usleep( 40000 );
    NM_StopSound( &m_tVntPlay );
    m_tVntPlay.state = VP_PLAYING;
    m_paused = FALSE;
    start();
}

// the sentence again and again
void ListenWidget::proMRead()
{
    iCurSelBn = AC_REPEAT;
    setBnState( iCurSelBn );
    m_play->setPixmap( AC_PICTURES( pause ) );
    m_play->update();
    NM_StopSound( &m_tVntPlay );
    m_tVntPlay.state = VP_STOPPED;
    usleep( 40000 );
    m_tVntPlay.state = VP_PLAYING;
    m_paused = FALSE;
    start();
}

// the order of the sentences: once, three times each, backwards, at random
void ListenWidget::proOrder()
{
    if ( m_tVntPlay.state == VP_PAUSED ) {
        m_play->setPixmap( AC_PICTURES( pause ) );
        m_play->update();
        m_paused = FALSE;
    }
    m_tVntPlay.state = VP_STOPPED;
    iCurSelBn = AC_STOP;
    usleep( 400000 );
    NM_StopSound( &m_tVntPlay );
    switch ( m_tVntPlay.order ) {
    case 0:
        m_tVntPlay.order = 1;
        m_order->setPixmap( AC_PICTURES( times3 ) );
        m_order->update();
        setHeadNode( &m_tVntPlay );
        m_scroll->setValue( NM_GetCurPageValue( &m_tVntPlay ) );
        iCurSelBn = AC_ORDER;
        m_tVntPlay.state = VP_PLAYING;
        setBnState( AC_ORDER );
        start();
        break;
    case 1:
        m_tVntPlay.order = 2;
        m_order->setPixmap( AC_PICTURES( converse ) );
        m_order->update();
        setEndNode( &m_tVntPlay );
        m_scroll->setValue( NM_GetCurPageValue( &m_tVntPlay ) );
        iCurSelBn = AC_ORDER;
        m_tVntPlay.state = VP_PLAYING;
        setBnState( AC_ORDER );
        start();
        break;
    case 2:
        m_tVntPlay.order = 3;
        m_order->setPixmap( AC_PICTURES( disorder ) );
        m_order->update();
        setRandomNode( &m_tVntPlay );
        m_scroll->setValue( NM_GetCurPageValue( &m_tVntPlay ) );
        iCurSelBn = AC_ORDER;
        m_tVntPlay.state = VP_PLAYING;
        setBnState( AC_ORDER );
        start();
        break;
    case 3:
        m_tVntPlay.order = 0;
        m_order->setPixmap( AC_PICTURES( inorder ) );
        m_order->update();
        setHeadNode( &m_tVntPlay );
        m_scroll->setValue( NM_GetCurPageValue( &m_tVntPlay ) );
        m_tVntPlay.state = VP_PLAYING;
        iCurSelBn = AC_PLAY;
        setBnState( AC_PLAY );
        NM_PlaySound( &m_tVntPlay );
        start();
        break;
    }
}

void ListenWidget::paintEvent( QPaintEvent * )
{
    if ( !m_tVntPlay.ready )
        return;
    if ( !m_tVntPlay.stopped ) {
        if ( abCount == 1 )
            setBnState( AC_AB );
        else if ( abCount == 2 ) {
            setBnState( iCurSelBn );
            setEnabled( m_ab, FALSE );
        } else
            setBnState( iCurSelBn );
    }
    NM_PlayCurPageVntPlay( &m_tVntPlay, m_tVntPlay.hint );
    if ( m_tVntPlay.state == VP_FL_PROMPT )
        AC_DrawFLPromtOnScreen( &m_tVntPlay );
}

void ListenWidget::setBnState( int state )
{
    // RE: -1 to 7 are let through, the table has 0 to 5
    if ( state < -1 || state > 7 )
        return;
#ifndef __mips__
    if ( state < 0 || state > 5 )
        return;
#endif
    for ( int i = 0; i < 8; i++ ) {
        if ( !LSBnCurState[state][i] )
            setEnabled( m_buttons->find( i ).data(), FALSE );
        else
            setEnabled( m_buttons->find( i ).data(), TRUE );
    }
}

void ListenWidget::customEvent( QCustomEvent *e )
{
    if ( e->type() == AC_DRAW )
        NM_PlayCurPageVntPlay( &m_tVntPlay, m_tVntPlay.hint );
    else if ( e->type() == AC_SCROLL ) {
        if ( m_scroll && !m_scroll->draggingSlider() )
            m_scroll->setValue( NM_GetCurPageValue( &m_tVntPlay ) );
    }
}

void ListenWidget::SuspendThread()
{
    CSysThread::SuspendThread();
}

void ListenWidget::ResumeThread()
{
    CSysThread::ResumeThread();
}

void ListenWidget::wait( unsigned long ms )
{
    CSysThread::wait( ms );
}

void ListenWidget::start()
{
#ifdef NOAH_HOST_PORT
    acStart( this );
#else
    CSysThread::start();
#endif
}

void ListenWidget::stop()
{
    CSysThread::stop();
    printf( "=======void ListenWidget::stop()========\n" );
}

void ListenWidget::setEnabled( button3State *button, bool on )
{
    button->setEnable( on );
}

void ListenWidget::proFont()
{
    if ( m_tVntPlay.fontSize == 12 )
        m_tVntPlay.fontSize = 16;
    else if ( m_tVntPlay.fontSize == 16 )
        m_tVntPlay.fontSize = 24;
    else if ( m_tVntPlay.fontSize == 24 )
        m_tVntPlay.fontSize = 12;
    else
        m_tVntPlay.fontSize = 16;
    m_font->update();
    QFont font;
    font = NM_GetCurFont( m_tVntPlay.memDC );
    NM_SetFontSize( &font, m_tVntPlay.fontSize );
    m_tVntPlay.font = NM_CreateLogFontIndirect( &font );
    NM_SelectFont( m_tVntPlay.memDC, m_tVntPlay.font );
    m_tVntPlay.rowH = NM_GetFontHeight( m_tVntPlay.memDC ) + 2;
    if ( !m_tVntPlay.reserved3 || !m_tVntPlay.rowH )
        m_tVntPlay.rows = 1;
    else
        m_tVntPlay.rows = m_tVntPlay.reserved3 / m_tVntPlay.rowH;
    // the rows of the current sentence are to be made again
    switch ( m_tVntPlay.kind ) {
    case VP_LYRIC:
        VP_LRC( &m_tVntPlay )->cur->typeset = 0;
        break;
    case VP_TNT:
        VP_TREE( &m_tVntPlay )->cur->typeset = 0;
        break;
    case VP_NWC:
        VP_DIALOGUE( &m_tVntPlay )->cur->typeset = 0;
        break;
    }
    NM_TypeSetVntPlay( &m_tVntPlay );
    if ( m_tVntPlay.state == VP_FL_PROMPT ) {
        m_tVntPlay.promptShown = 1;
        NM_DrawVntPlay( &m_tVntPlay, m_tVntPlay.hint );
        AC_DrawFLPromtOnScreen( &m_tVntPlay );
    } else
        NM_DrawVntPlay( &m_tVntPlay, m_tVntPlay.hint );
    m_tVntPlay.promptShown = 0;
}

void ListenWidget::proLang()
{
    if ( m_tVntPlay.show == VP_SHOW_TEXT ) {
        m_tVntPlay.show = VP_SHOW_CHINESE;
        m_lang->setPixmap( AC_PICTURES( chi ) );
        m_lang->update();
    } else if ( m_tVntPlay.show == VP_SHOW_CHINESE ) {
        m_tVntPlay.show = VP_SHOW_BOTH;
        m_lang->setPixmap( AC_PICTURES( chi_eng ) );
        m_lang->update();
    } else if ( m_tVntPlay.show == VP_SHOW_BOTH ) {
        m_tVntPlay.show = VP_SHOW_TEXT;
        m_lang->setPixmap( AC_PICTURES( eng ) );
        m_lang->update();
    }
    NM_TypeSetVntPlay( &m_tVntPlay );
    if ( m_tVntPlay.state == VP_FL_PROMPT ) {
        m_tVntPlay.promptShown = 1;
        NM_DrawVntPlay( &m_tVntPlay, m_tVntPlay.hint );
        AC_DrawFLPromtOnScreen( &m_tVntPlay );
    } else
        NM_DrawVntPlay( &m_tVntPlay, m_tVntPlay.hint );
    m_tVntPlay.promptShown = 0;
}

// RE: while a part is repeated only songs (.lrc) can be moved, and only inside the part
void ListenWidget::SetPage()
{
    if ( iCurSelBn == AC_READ )
        return;
    if ( iCurSelBn != AC_AB ) {
        ac_scroll = 3;
        if ( m_scroll )
            NM_SetPageVntPlay( &m_tVntPlay, m_scroll->value() );
    } else if ( m_tVntPlay.kind == VP_LYRIC ) {
        ac_scroll = 3;
        T_Lyric *lyric = VP_LRC( &m_tVntPlay );
        if ( lyric && m_scroll && lyric->b ) {
            if ( lyric->b->number < m_scroll->value() )
                NM_SetPageVntPlay( &m_tVntPlay, lyric->b->number );
            else if ( lyric->a->number > m_scroll->value() )
                NM_SetPageVntPlay( &m_tVntPlay, lyric->a->number );
            else
                NM_SetPageVntPlay( &m_tVntPlay, m_scroll->value() );
        }
    }
}

int ListenWidget::parseData()
{
    m_first = FALSE;
    if ( InitVntData( &m_tVntPlay, this, m_path ) )
        return 1;
    int n = NM_CountPagesNum( &m_tVntPlay, 0, 0 );
    NM_Random( &m_tVntPlay );
    m_scroll->setMinValue( 0 );
    m_scroll->setMaxValue( n );
    return 0;
}

void ListenWidget::closeEvent( QCloseEvent * )
{
    quit();
}

void ListenWidget::quit()
{
    iCurSelBn = -1;
    m_tVntPlay.state = VP_STOPPED;
    usleep( 300000 );
    stop();
    NM_StopSound( &m_tVntPlay );
    NM_StopRecord( &m_tVntPlay );
    NM_StopPlayRecord( &m_tVntPlay );
    ac_scroll = 0;
    abCount = 0;
#ifdef NOAH_HOST_PORT
    hide();
    QTimer::singleShot( 0, this, SIGNAL( lostFoucs() ) );        // it deletes this window
#else
    emit lostFoucs();
#endif
}
