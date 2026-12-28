// crazywidget.cpp: 会话疯狂说, read after a text or act its roles
#include <qmap.h>
#include "crazywidget.h"
#include "acwidget.h"
#include "button3state.h"
#include "vntplay.h"
#include <captureword.h>
#include <nmfilebrowser.h>
#include <speakword.h>
#include <qapplication.h>
#include <qdatetime.h>
#include <qtimer.h>
#include <qfile.h>
#include <qmessagebox.h>
#include <qpixmap.h>
#include <qscrollbar.h>
#include <qtextcodec.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <qwindowsystem_qws.h>
#include <qlistbox.h>
#include <qlabel.h>

#define PICTURES QString( QPEApplication::qpeDir() += QString( "pics/np1000/Acsync/" ) )
#define LOG(line) AC_LOG( "src/CrazyWidget.cpp", "procPlay", line )

// which of the eight buttons are enabled while button "row" is down; the working copy
// loses proAct's button if the text has no roles
int BnDefState[6][8] = {
    { 1, 1, 1, 1, 1, 0, 1, 1 }, { 1, 0, 0, 1, 0, 0, 1, 1 }, { 1, 1, 0, 0, 0, 0, 1, 1 },
    { 1, 1, 0, 0, 0, 0, 1, 1 }, { 1, 1, 0, 0, 0, 0, 1, 1 }, { 1, 0, 0, 1, 0, 0, 1, 1 }
};
int BnCurState[6][8] = {
    { 1, 1, 1, 1, 1, 0, 1, 1 }, { 1, 0, 0, 1, 0, 0, 1, 1 }, { 1, 1, 0, 0, 0, 0, 1, 1 },
    { 1, 1, 0, 0, 0, 0, 1, 1 }, { 1, 1, 0, 0, 0, 0, 1, 1 }, { 1, 0, 0, 1, 0, 0, 1, 1 }
};
const char *CrzimgArray[1] = { "volume.png" };
const char *CrzimgArrayDown[1] = { "volume_clk.png" };

QImage CrazyWidget::GetButtonImage( WindowDecorationInterface::Button button, int state ) const
{
    return QImage( PICTURES + GetButtonImageSrc( button, state ).ascii() );
}

CrazyWidget::~CrazyWidget()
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

QString CrazyWidget::GetButtonTip( WindowDecorationInterface::Button button )
{
    QString tip( "" );
    if ( (int)button == 4 )
        tip = tr( "change volume" );
    return tip;
}

void CrazyWidget::ButtonClicked( WindowDecorationInterface::Button button )
{
#ifndef __mips__
    if ( button != 4 )
        return;                         // Vendor bug: not checked
#endif
    ( this->*m_titleButton[button - 4] )();
}

QString CrazyWidget::GetButtonImageSrc( WindowDecorationInterface::Button button, int state ) const
{
    QString src;
    src += ( state & 1 ) && ( state & 2 ) ? CrzimgArrayDown[button - 4] : CrzimgArray[button - 4];
    return src;
}

void CrazyWidget::setBnNOActer()
{
    for ( int i = 0; i < 6; i++ )
        BnCurState[i][3] = 0;
}

void CrazyWidget::nextPage()
{
    if ( iCurSelBn != AC_READ )
        ac_scroll = 1;
}

void CrazyWidget::prevPage()
{
    if ( iCurSelBn != AC_READ )
        ac_scroll = 2;
}

CrazyWidget::CrazyWidget( QWidget *parent )
#ifdef NOAH_HOST_RESIZE
    : NMQWidget( parent ), m_stretch( this, QSize( 320, 214 ) )
#else
    : NMQWidget( parent )
#endif
{
    clearWFlags( WStyle_Minimize );
    QPixmap back( 320, 214 );
    back.convertFromImage( QImage( PICTURES + acPictures.back ) );
    setCaption( QObject::tr( "crazy show" ) );
    SetCustomButtons( 2 );
    setBackgroundColor( white );
    setBackgroundPixmap( back );
    setBackgroundOrigin( WidgetOrigin );
    setName( "CrazyWidget" );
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

    m_act = new button3State( this );
    m_act->setPixmap( AC_PICTURES( act ) );
    m_act->setGeometry( 121, 192, 36, 21 );
    m_buttons->insert( 3, m_act );
    connect( m_act, SIGNAL( released() ), this, SLOT( proAct() ) );

    m_reread = new button3State( this );
    m_reread->setPixmap( AC_PICTURES( readagain ) );
    m_reread->setGeometry( 161, 192, 36, 21 );
    m_buttons->insert( 4, m_reread );
    connect( m_reread, SIGNAL( released() ), this, SLOT( proReRead() ) );

    m_original = new button3State( this );
    m_original->setPixmap( AC_PICTURES( original ) );
    m_original->setGeometry( 201, 192, 36, 21 );
    m_buttons->insert( 5, m_original );
    connect( m_original, SIGNAL( released() ), this, SLOT( proPriVolume() ) );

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
    m_first = TRUE;
    m_paused = TRUE;
    ac_scroll = 0;
    iCurSelBn = AC_PLAY;
    SetCustomButtons( 1 );
    m_titleButton[0] = &CrazyWidget::ChangeVolume;
#ifdef NOAH_HOST_RESIZE
    acLayout( m_stretch, this, m_scroll );
#endif
    QWidget::showMaximized();
}

#ifdef NOAH_HOST_RESIZE
void CrazyWidget::resizeEvent( QResizeEvent *e )
{
    NMQWidget::resizeEvent( e );
    m_stretch.apply();
    acResize();
    update();
}
#endif

void CrazyWidget::ChangeVolume()
{
    Global::execute( QString( "VolumeControl" ) );
}

void CrazyWidget::setCurFilePath( QString path )
{
    m_path = path;
    memcpy( BnCurState, BnDefState, sizeof( BnDefState ) );
    procPlayOrPause();
}

void CrazyWidget::procPlayOrPause()
{
    if ( m_paused )
        procPlay();
    else
        proPause();
}

bool CrazyWidget::event( QEvent *e )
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

void CrazyWidget::proPause()
{
    m_paused = TRUE;
    m_tVntPlay.state = VP_PAUSED;
    usleep( 20000 );
    m_play->setPixmap( AC_PICTURES( play ) );
    m_play->update();
    if ( iCurSelBn == AC_PLAY )
        setBnState( AC_PLAY );
}

void CrazyWidget::proStop()
{
    iCurSelBn = AC_STOP;
    setBnState( iCurSelBn );
    m_play->setPixmap( AC_PICTURES( play ) );
    m_play->update();
    m_tVntPlay.state = VP_STOPPED;
    usleep( 300000 );
    NM_StopSound( &m_tVntPlay );
    m_paused = TRUE;
    setHeadNode( &m_tVntPlay );
    m_scroll->setValue( 0 );
    m_scroll->setEnabled( FALSE );
    NM_TypeSetVntPlay( &m_tVntPlay );
    NM_DrawVntPlay( &m_tVntPlay, 0 );
    AC_NOHINT;
    NM_ClearHint( &m_tVntPlay );
}

void CrazyWidget::run()
{
    mainProc();
}

void CrazyWidget::proRead()
{
    iCurSelBn = AC_READ;
    setBnState( iCurSelBn );
    m_play->setPixmap( AC_PICTURES( pause ) );
    m_play->update();
    m_paused = FALSE;
    m_tVntPlay.state = VP_STOPPED;
    usleep( 40000 );
    NM_StopSound( &m_tVntPlay );
    m_tVntPlay.state = VP_PLAYING;
    start();
}

// Runs in the thread of its own until another button is down or the text is over.
void CrazyWidget::mainProc()
{
    QTime time;
    int ret;
    switch ( iCurSelBn ) {
    case AC_PLAY:
        time.start();
        while ( iCurSelBn == AC_PLAY ) {
            if ( time.elapsed() > 10 )
                usleep( 500 );
            if ( m_scroll && m_scroll->draggingSlider() )
                continue;
            AC_NOHINT;
            AC_POST( AC_DRAW );
            usleep( 400000 );
            AC_POST( AC_SCROLL );
            ret = playProcess( &m_tVntPlay, m_tVntPlay.time );
            if ( ret ) {
                if ( ret == 1 ) {
                    if ( iCurSelBn == AC_PLAY && NM_NextPageVntPlay( &m_tVntPlay ) == 1 ) {
                        proStop();
                        return;
                    }
                } else if ( ret == 2 )
                    NM_LastPageVntPlay( &m_tVntPlay );
                else if ( ret == VP_LEAVE )
                    return;
                NM_PlayASound( &m_tVntPlay );
                ac_scroll = 0;
            } else if ( iCurSelBn == AC_PLAY && NM_NextPageVntPlay( &m_tVntPlay ) == 1 ) {
                proStop();
                return;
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
    case AC_ACT:
        time.start();
        while ( iCurSelBn == AC_ACT ) {
act:
            if ( time.elapsed() > 10 )
                usleep( 500 );
            if ( m_scroll && m_scroll->draggingSlider() )
                continue;
            AC_POST( AC_SCROLL );
            if ( IsRolePlay() ) {
                setEnabled( m_original, TRUE );
                NM_StopSound( &m_tVntPlay );
                AC_NOHINT;
                VP_GBK_TEXT( m_tVntPlay.hint, "ActRecording ..." );
                AC_POST( AC_DRAW );
                usleep( 400000 );
                NM_RecordVoice( &m_tVntPlay );
                ret = recordProcess( &m_tVntPlay, m_tVntPlay.time + 5000 );
                NM_StopRecord( &m_tVntPlay );
                ac_scroll = 0;
                if ( ret == 6 ) {               // "original": hear the sentence
                    AC_NOHINT;
                    VP_GBK_TEXT( m_tVntPlay.hint, "Listening primary voice..." );
                    AC_POST( AC_DRAW );
                    usleep( 400000 );
                    NM_PlayASound( &m_tVntPlay );
                    ret = playProcess( &m_tVntPlay, m_tVntPlay.time );
                    if ( ret ) {
                        if ( ret == 1 ) {
                            if ( iCurSelBn == AC_ACT && NM_NextPageVntPlay( &m_tVntPlay ) == 1 )
                                goto listen;
                        } else if ( ret == 2 )
                            NM_LastPageVntPlay( &m_tVntPlay );
                        else if ( ret == VP_LEAVE )
                            return;
                        ac_scroll = 0;
                        continue;
                    }
                } else if ( ret == VP_LEAVE )
                    return;
                if ( iCurSelBn == AC_ACT && NM_NextPageVntPlay( &m_tVntPlay ) == 1 ) {
                    usleep( 400000 );
                    goto listen;
                }
                usleep( 400000 );
                if ( !IsRolePlay() )
                    NM_PlayASound( &m_tVntPlay );
            } else {
                setEnabled( m_original, FALSE );
                AC_NOHINT;
                VP_GBK_TEXT( m_tVntPlay.hint, "Listening primary voice..." );
                AC_POST( AC_DRAW );
                usleep( 400000 );
                ret = playProcess( &m_tVntPlay, m_tVntPlay.time );
                if ( ret ) {
                    if ( ret == 1 ) {
                        if ( iCurSelBn == AC_ACT && NM_NextPageVntPlay( &m_tVntPlay ) == 1 )
                            goto listen;
                    } else if ( ret == 2 )
                        NM_LastPageVntPlay( &m_tVntPlay );
                    else if ( ret == VP_LEAVE )
                        return;
                    if ( !IsRolePlay() )
                        NM_PlayASound( &m_tVntPlay );
                    ac_scroll = 0;
                } else if ( iCurSelBn == AC_ACT && NM_NextPageVntPlay( &m_tVntPlay ) == 1 )
                    goto listen;
            }
        }
        break;
listen:                                         // all is acted: play it with the user's voice
        m_tVntPlay.recordNo = 0;
        m_play->setPixmap( AC_PICTURES( pause ) );
        m_play->update();
        time.start();
        setHeadNode( &m_tVntPlay );
        NM_PlaySound( &m_tVntPlay );
        while ( iCurSelBn == AC_ACT ) {
            if ( time.elapsed() > 10 )
                usleep( 500 );
            if ( m_scroll && m_scroll->draggingSlider() )
                continue;
            AC_POST( AC_SCROLL );
            if ( IsRolePlay() ) {
                NM_StopSound( &m_tVntPlay );
                AC_NOHINT;
                VP_GBK_TEXT( m_tVntPlay.hint, "Listening record..." );
                AC_POST( AC_DRAW );
                usleep( 400000 );
                NM_PlayRecord( &m_tVntPlay );
                ret = playRecord( &m_tVntPlay, m_tVntPlay.time + 5000 );
                NM_StopPlayRecord( &m_tVntPlay );
                ac_scroll = 0;
                if ( ret == VP_LEAVE )
                    return;
                if ( iCurSelBn == AC_ACT && NM_NextPageVntPlay( &m_tVntPlay ) == 1 )
                    goto ask;
                if ( !IsRolePlay() )
                    NM_PlayASound( &m_tVntPlay );
            } else {
                setEnabled( m_original, FALSE );
                AC_NOHINT;
                VP_GBK_TEXT( m_tVntPlay.hint, "Listening primary voice..." );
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
                    if ( !IsRolePlay() )
                        NM_PlayASound( &m_tVntPlay );
                    ac_scroll = 0;
                } else if ( iCurSelBn == AC_ACT && NM_NextPageVntPlay( &m_tVntPlay ) == 1 )
                    goto ask;
            }
        }
        break;
ask:
        setEnabled( m_play, FALSE );
        setEnabled( m_stop, FALSE );
        m_tVntPlay.state = VP_ACT_PROMPT;
        AC_DrawACPromtOnScreen( &m_tVntPlay );
        AC_FLPromtProess( &m_tVntPlay );
#ifndef __mips__
        if ( acStopped() )             // stop, or the window is closed
            return;
#endif
        switch ( m_tVntPlay.answer ) {
        case 0:
            setEnabled( m_play, TRUE );
            setEnabled( m_stop, TRUE );
            m_scroll->setValue( 0 );
            setHeadNode( &m_tVntPlay );
            NM_PlayASound( &m_tVntPlay );
            m_tVntPlay.state = VP_PLAYING;
            m_tVntPlay.recordNo = 0;
            goto act;
        case 1:
            setEnabled( m_play, TRUE );
            setEnabled( m_stop, TRUE );
            NM_PlayCurPageVntPlay( &m_tVntPlay, "" );
            goto listen;
        default:
            proStop();
        }
        break;
    case AC_REREAD:
        m_scroll->setEnabled( FALSE );
        ret = rereadProcess( &m_tVntPlay, m_tVntPlay.time );
        if ( ret == VP_LEAVE ) {
            proStop();
            return;
        }
        m_scroll->setEnabled( TRUE );
        if ( NM_NextPageVntPlay( &m_tVntPlay ) == 1 ) {
            proStop();
            return;
        }
        AC_POST( AC_SCROLL );
        iCurSelBn = AC_PLAY;
        setBnState( AC_PLAY );
        start();
        break;
    }
}

void CrazyWidget::procPlay()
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
        if ( !( (T_VntHead *)m_tVntPlay.data )->roles )
            setBnNOActer();
        if ( setHeadNode( &m_tVntPlay ) ) {
            LOG( 308 );
            return;
        }
        if ( NM_PlaySound( &m_tVntPlay ) ) {
            LOG( 313 );
            return;
        }
        m_tVntPlay.textColor = colorGroup().foreground().rgb();
        start();
    } else if ( iCurSelBn == AC_ACT ) {
        m_play->setPixmap( AC_PICTURES( pause ) );
        m_play->update();
    } else if ( iCurSelBn == AC_STOP ) {
        iCurSelBn = AC_PLAY;
        setBnState( AC_PLAY );
        if ( setHeadNode( &m_tVntPlay ) ) {
            LOG( 333 );
            return;
        }
        if ( NM_PlaySound( &m_tVntPlay ) ) {
            LOG( 338 );
            return;
        }
        start();
    }
}

// A tap: answers a question on the screen, else the word below it is looked up.
void CrazyWidget::mouseReleaseEvent( QMouseEvent *e )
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
        if ( !AC_LBUTTONUPOnActorSelect( &m_tVntPlay, x, y ) ) {
            setEnabled( m_play, TRUE );
            setEnabled( m_stop, TRUE );
            m_scroll->setValue( 0 );
            m_scroll->setEnabled( TRUE );
            setHeadNode( &m_tVntPlay );
            NM_PlayASound( &m_tVntPlay );
            m_tVntPlay.state = VP_PLAYING;
            m_tVntPlay.recordNo = 0;
            start();
            return;
        }
        // RE: vendor bug: a second time; 10 (cancel) would also have come from the first call
        if ( AC_LBUTTONUPOnActorSelect( &m_tVntPlay, x, y ) == 10 ) {
            iCurSelBn = AC_PLAY;
            setBnState( AC_PLAY );
            NM_PlayASound( &m_tVntPlay );
            m_tVntPlay.state = VP_PLAYING;
            m_scroll->setEnabled( TRUE );
            start();
            return;
        }
        if ( !AC_LBUTTONUPOnACReadPrompt( &m_tVntPlay, x, y ) )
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

void CrazyWidget::proAct()
{
    T_Role *role = ( (T_VntHead *)m_tVntPlay.data )->roles;
    if ( !role )
        return;
    iCurSelBn = AC_ACT;
    setBnState( iCurSelBn );
    m_paused = FALSE;
    m_play->setPixmap( AC_PICTURES( pause ) );
    m_play->update();
    switch ( m_tVntPlay.kind ) {
    case VP_LYRIC:
    case VP_TNT:
        NM_StopSound( &m_tVntPlay );
        m_tVntPlay.state = VP_STOPPED;
        usleep( 40000 );
        int n = 0;
        for ( ; n < 4; n++ ) {
            role = role->next;
            if ( !role ) {
                n++;
                break;
            }
        }
        m_tVntPlay.roleCount = n;
        setEnabled( m_play, FALSE );
        setEnabled( m_stop, FALSE );
        m_tVntPlay.state = VP_ACT_SELECT;
        AC_DrawActSelectOnScreen( &m_tVntPlay );
        break;
    }
}

// the sentence again and again
void CrazyWidget::proReRead()
{
    NM_DrawHintStr( &m_tVntPlay, "" );
    iCurSelBn = AC_REREAD;
    setBnState( iCurSelBn );
    m_play->setPixmap( AC_PICTURES( pause ) );
    m_play->update();
    m_tVntPlay.state = VP_STOPPED;
    usleep( 40000 );
    m_paused = FALSE;
    NM_PlayASound( &m_tVntPlay );
    m_tVntPlay.state = VP_PLAYING;
    start();
}

void CrazyWidget::paintEvent( QPaintEvent * )
{
    if ( !m_tVntPlay.ready )
        return;
    if ( !m_tVntPlay.stopped )
        setBnState( iCurSelBn );
    NM_PlayCurPageVntPlay( &m_tVntPlay, m_tVntPlay.hint );
    if ( m_tVntPlay.state == VP_FL_PROMPT )
        AC_DrawFLPromtOnScreen( &m_tVntPlay );
    else if ( m_tVntPlay.state == VP_ACT_SELECT )
        AC_DrawActSelectOnScreen( &m_tVntPlay );
    else if ( m_tVntPlay.state == VP_ACT_PROMPT )
        AC_DrawACPromtOnScreen( &m_tVntPlay );
}

void CrazyWidget::keyPressEvent( QKeyEvent *e )
{
    switch ( e->key() ) {
    case Key_Up:
        if ( m_tVntPlay.state == VP_FL_PROMPT || m_tVntPlay.state == VP_ACT_SELECT || m_tVntPlay.state == VP_ACT_PROMPT )
            AC_OnKeyUpPrompt( &m_tVntPlay );
        else
            prevPage();
        break;
    case Key_Down:
        if ( m_tVntPlay.state == VP_FL_PROMPT || m_tVntPlay.state == VP_ACT_SELECT || m_tVntPlay.state == VP_ACT_PROMPT )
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
        if ( m_tVntPlay.state == VP_FL_PROMPT || m_tVntPlay.state == VP_ACT_PROMPT )
            AC_OnKeyOk( &m_tVntPlay );
        else if ( m_tVntPlay.state == VP_ACT_SELECT ) {
            AC_OnKeyOk( &m_tVntPlay );
            setEnabled( m_play, TRUE );
            setEnabled( m_stop, TRUE );
            m_scroll->setValue( 0 );
            setHeadNode( &m_tVntPlay );
            NM_PlayASound( &m_tVntPlay );
            m_tVntPlay.state = VP_PLAYING;
            m_tVntPlay.recordNo = 0;
            start();
        } else
            proLang();
        break;
    case Key_Escape:
        if ( m_tVntPlay.state == VP_FL_PROMPT ) {
            m_tVntPlay.answer = 4;
            m_tVntPlay.state = VP_PLAYING;
        } else if ( m_tVntPlay.state == VP_ACT_SELECT ) {
            iCurSelBn = AC_PLAY;
            setBnState( AC_PLAY );
            NM_PlayASound( &m_tVntPlay );
            m_tVntPlay.state = VP_PLAYING;
            start();
        } else if ( m_tVntPlay.state == VP_ACT_PROMPT ) {
            m_tVntPlay.answer = 2;
            m_tVntPlay.state = VP_PLAYING;
        } else
            quit();
        break;
    case Key_Menu:
        e->accept();
        break;
    }
}

void CrazyWidget::setBnState( int state )
{
    // RE: -1 to 7 are let through, the table has 0 to 5
    if ( state < -1 || state > 7 )
        return;
#ifndef __mips__
    if ( state < 0 || state > 5 )
        return;
#endif
    for ( int i = 0; i < 8; i++ ) {
        if ( !BnCurState[state][i] )
            setEnabled( m_buttons->find( i ).data(), FALSE );
        else
            setEnabled( m_buttons->find( i ).data(), TRUE );
    }
}

void CrazyWidget::customEvent( QCustomEvent *e )
{
    if ( e->type() == AC_DRAW )
        NM_PlayCurPageVntPlay( &m_tVntPlay, m_tVntPlay.hint );
    else if ( e->type() == AC_SCROLL ) {
        if ( m_scroll && !m_scroll->draggingSlider() )
            m_scroll->setValue( NM_GetCurPageValue( &m_tVntPlay ) );
    }
}

void CrazyWidget::SuspendThread()
{
    CSysThread::SuspendThread();
}

void CrazyWidget::ResumeThread()
{
    CSysThread::ResumeThread();
}

void CrazyWidget::wait( unsigned long ms )
{
    CSysThread::wait( ms );
}

void CrazyWidget::start()
{
#ifdef NOAH_HOST_PORT
    acStart( this );
#else
    CSysThread::start();
#endif
}

void CrazyWidget::stop()
{
    CSysThread::stop();
}

// "original" in the role play: hear the sentence instead of reading it
void CrazyWidget::proPriVolume()
{
    if ( m_tVntPlay.state == VP_PAUSED ) {
        m_play->setPixmap( AC_PICTURES( pause ) );
        m_play->update();
        m_paused = FALSE;
    }
    setEnabled( m_original, FALSE );
    m_tVntPlay.state = 1;
}

void CrazyWidget::setEnabled( button3State *button, bool on )
{
    button->setEnable( on );
}

void CrazyWidget::proFont()
{
    if ( m_tVntPlay.fontSize == 12 )
        m_tVntPlay.fontSize = 16;
    else if ( m_tVntPlay.fontSize == 16 )
        m_tVntPlay.fontSize = 24;
    else if ( m_tVntPlay.fontSize == 24 )
        m_tVntPlay.fontSize = 12;
    else
        m_tVntPlay.fontSize = 16;
    QFont font;
    m_font->update();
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
    } else if ( m_tVntPlay.state == VP_ACT_SELECT ) {
        m_tVntPlay.promptShown = 1;
        NM_DrawVntPlay( &m_tVntPlay, m_tVntPlay.hint );
        AC_DrawActSelectOnScreen( &m_tVntPlay );
    } else if ( m_tVntPlay.state == VP_ACT_PROMPT ) {
        m_tVntPlay.promptShown = 1;
        NM_DrawVntPlay( &m_tVntPlay, m_tVntPlay.hint );
        AC_DrawACPromtOnScreen( &m_tVntPlay );
    } else
        NM_DrawVntPlay( &m_tVntPlay, m_tVntPlay.hint );
    m_tVntPlay.promptShown = 0;
}

void CrazyWidget::proLang()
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
    } else if ( m_tVntPlay.state == VP_ACT_SELECT ) {
        m_tVntPlay.promptShown = 1;
        NM_DrawVntPlay( &m_tVntPlay, m_tVntPlay.hint );
        AC_DrawActSelectOnScreen( &m_tVntPlay );
    } else if ( m_tVntPlay.state == VP_ACT_PROMPT ) {
        m_tVntPlay.promptShown = 1;
        NM_DrawVntPlay( &m_tVntPlay, m_tVntPlay.hint );
        AC_DrawACPromtOnScreen( &m_tVntPlay );
    } else
        NM_DrawVntPlay( &m_tVntPlay, m_tVntPlay.hint );
    m_tVntPlay.promptShown = 0;
}

void CrazyWidget::SetPage()
{
    if ( iCurSelBn != AC_READ ) {
        ac_scroll = 3;
        if ( m_scroll )
            NM_SetPageVntPlay( &m_tVntPlay, m_scroll->value() );
    }
}

int CrazyWidget::parseData()
{
    m_first = FALSE;
    if ( InitVntData( &m_tVntPlay, this, m_path ) )
        return 1;
    int n = NM_CountPagesNum( &m_tVntPlay, 0, 0 );
    m_scroll->setMinValue( 0 );
    m_scroll->setMaxValue( n );
    return 0;
}

void CrazyWidget::closeEvent( QCloseEvent * )
{
    quit();
}

void CrazyWidget::quit()
{
    iCurSelBn = -1;
    ac_scroll = 0;
    m_tVntPlay.state = VP_STOPPED;
    usleep( 300000 );
    stop();
    NM_StopSound( &m_tVntPlay );
    NM_StopRecord( &m_tVntPlay );
    NM_StopPlayRecord( &m_tVntPlay );
#ifdef NOAH_HOST_PORT
    hide();
    QTimer::singleShot( 0, this, SIGNAL( lostFoucs() ) );        // it deletes this window
#else
    emit lostFoucs();
#endif
}
