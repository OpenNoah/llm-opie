// dialogwidget.cpp: 情景会话, dialogues of foreign languages
#include <qmap.h>
#include "dialogwidget.h"
#include "acwidget.h"
#include "button3state.h"
#include "vntplay.h"
#include <qapplication.h>
#include <qdatetime.h>
#include <qtimer.h>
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
int BnDDefState[6][8] = {
    { 1, 1, 1, 1, 1, 0, 1, 1 }, { 1, 0, 0, 1, 0, 0, 1, 0 }, { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 }, { 1, 1, 0, 0, 0, 0, 0, 0 }, { 1, 1, 0, 0, 0, 0, 1, 1 }
};
int BnDCurState[6][8] = {
    { 1, 1, 1, 1, 1, 0, 1, 1 }, { 1, 0, 0, 1, 0, 0, 1, 0 }, { 1, 1, 0, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 0, 0, 0, 0, 0 }, { 1, 1, 0, 0, 0, 0, 0, 0 }, { 1, 1, 0, 0, 0, 0, 1, 1 }
};
const char *DiaimgArray[1] = { "volume.png" };
const char *DiaimgArrayDown[1] = { "volume_clk.png" };

char acText[128];

void DialogWidget::ButtonClicked( WindowDecorationInterface::Button button )
{
#ifndef __mips__
    if ( button != 4 )
        return;                         // Vendor bug: not checked
#endif
    ( this->*m_titleButton[button - 4] )();
}

void DialogWidget::setBnNOActer()
{
    for ( int i = 0; i < 6; i++ )
        BnDCurState[i][3] = 0;
}

void DialogWidget::nextPage()
{
    if ( iCurSelBn != AC_READ )
        ac_scroll = 1;
}

void DialogWidget::prevPage()
{
    if ( iCurSelBn != AC_READ )
        ac_scroll = 2;
}

QImage DialogWidget::GetButtonImage( WindowDecorationInterface::Button button, int state ) const
{
    return QImage( PICTURES + GetButtonImageSrc( button, state ).ascii() );
}

DialogWidget::DialogWidget( QWidget *parent )
#ifdef NOAH_HOST_RESIZE
    : NMQWidget( parent ), m_stretch( this, QSize( 320, 214 ) )
#else
    : NMQWidget( parent )
#endif
{
    clearWFlags( WStyle_Minimize );
    QPixmap back( 320, 214 );
    back.convertFromImage( QImage( PICTURES + acPictures.back ) );
    setCaption( QObject::tr( "moreconv" ) );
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
    m_lang->setPixmap( AC_PICTURES( chi_for ) );
    m_lang->setGeometry( 241, 192, 36, 21 );
    connect( m_lang, SIGNAL( released() ), this, SLOT( proLang() ) );
    m_buttons->insert( 6, m_lang );

    m_order = new button3State( this );
    m_order->setPixmap( AC_PICTURES( inorder ) );
    m_order->setGeometry( 281, 192, 36, 21 );
    connect( m_order, SIGNAL( released() ), this, SLOT( proOrder() ) );
    m_buttons->insert( 7, m_order );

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
    setName( "DialogWidget" );
    m_first = TRUE;
    m_paused = TRUE;
    ac_scroll = 0;
    iCurSelBn = AC_PLAY;
    SetCustomButtons( 1 );
    m_titleButton[0] = &DialogWidget::ChangeVolume;
#ifdef NOAH_HOST_RESIZE
    acLayout( m_stretch, this, m_scroll );
#endif
    QWidget::showMaximized();
}

#ifdef NOAH_HOST_RESIZE
void DialogWidget::resizeEvent( QResizeEvent *e )
{
    NMQWidget::resizeEvent( e );
    m_stretch.apply();
    acResize();
    update();
}
#endif

DialogWidget::~DialogWidget()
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

QString DialogWidget::GetButtonTip( WindowDecorationInterface::Button button )
{
    QString tip( "" );
    if ( (int)button == 4 )
        tip = tr( "change volume" );
    return tip;
}

QString DialogWidget::GetButtonImageSrc( WindowDecorationInterface::Button button, int state ) const
{
    QString src;
    src += ( state & 1 ) && ( state & 2 ) ? DiaimgArrayDown[button - 4] : DiaimgArray[button - 4];
    return src;
}

void DialogWidget::ChangeVolume()
{
    Global::execute( QString( "VolumeControl" ) );
}

void DialogWidget::run()
{
    mainProc();
}

// Runs in the thread of its own until another button is down or the text is over.
void DialogWidget::mainProc()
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
            NM_PlaySound( &m_tVntPlay );
            AC_POST( AC_DRAW );
            AC_POST( AC_SCROLL );
            usleep( 400000 );
            ret = playNwsDelay( &m_tVntPlay );
            if ( ret ) {
                if ( ret == 1 )
                    NM_NextPageVntPlay( &m_tVntPlay );
                else if ( ret == 2 )
                    NM_LastPageVntPlay( &m_tVntPlay );
                else if ( ret == VP_LEAVE )
                    return;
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
        VP_GBK_TEXT( acText, "Listening primary voice..." );
        NM_DrawVntPlay( &m_tVntPlay, acText );
        memset( acText, 0, 128 );
        NM_PlaySound( &m_tVntPlay );
        ret = playNwsDelay( &m_tVntPlay );
        NM_StopSound( &m_tVntPlay );
        if ( ret == VP_LEAVE )
            return;
        VP_GBK_TEXT( acText, "Recording ..." );
        NM_DrawHintStr( &m_tVntPlay, acText );
        memset( acText, 0, 128 );
        NM_RecordFLVoice( &m_tVntPlay );
        ret = recordProcess( &m_tVntPlay, m_tVntPlay.time + 5000 );
        NM_StopRecord( &m_tVntPlay );
        if ( ret == VP_LEAVE )
            return;
        usleep( 400000 );
compare:
        VP_GBK_TEXT( acText, "Listening primary voice..." );
        NM_DrawHintStr( &m_tVntPlay, acText );
        memset( acText, 0, 128 );
        NM_PlaySound( &m_tVntPlay );
        ret = playNwsDelay( &m_tVntPlay );
        NM_StopSound( &m_tVntPlay );
        if ( ret == VP_LEAVE )
            return;
        NM_PlayFLRecord( &m_tVntPlay );
        VP_GBK_TEXT( acText, "Listening record..." );
        NM_DrawHintStr( &m_tVntPlay, acText );
        memset( acText, 0, 128 );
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
            if ( iCurSelBn == AC_ACT )
                AC_POST( AC_SCROLL );
            if ( IsRolePlay() ) {
                setEnabled( m_original, TRUE );
                NM_StopSound( &m_tVntPlay );
                VP_GBK_TEXT( acText, "ActRecording ..." );
                AC_POST( AC_DRAW );
                usleep( 400000 );
                NM_RecordVoice( &m_tVntPlay );
                ret = recordProcess( &m_tVntPlay, m_tVntPlay.time + 5000 );
                NM_StopRecord( &m_tVntPlay );
                if ( ret == 6 ) {               // "original": hear the sentence
                    VP_GBK_TEXT( acText, "Listening primary voice..." );
                    AC_POST( AC_DRAW );
                    usleep( 400000 );
                    NM_PlaySound( &m_tVntPlay );
                    ret = playNwsDelay( &m_tVntPlay );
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
            } else {
                setEnabled( m_original, FALSE );
                VP_GBK_TEXT( acText, "Listening primary voice..." );
                NM_PlaySound( &m_tVntPlay );
                AC_POST( AC_DRAW );
                ret = playNwsDelay( &m_tVntPlay );
                if ( ret ) {
                    if ( ret == 1 ) {
                        if ( iCurSelBn == AC_ACT && NM_NextPageVntPlay( &m_tVntPlay ) == 1 )
                            goto listen;
                    } else if ( ret == 2 )
                        NM_LastPageVntPlay( &m_tVntPlay );
                    else if ( ret == VP_LEAVE )
                        return;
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
                VP_GBK_TEXT( acText, "Listening record..." );
                AC_POST( AC_DRAW );
                usleep( 400000 );
                NM_PlayRecord( &m_tVntPlay );
                ret = playRecord( &m_tVntPlay, m_tVntPlay.time + 5000 );
                NM_StopPlayRecord( &m_tVntPlay );
                if ( ret == VP_LEAVE )
                    return;
                if ( iCurSelBn == AC_ACT && NM_NextPageVntPlay( &m_tVntPlay ) == 1 )
                    goto ask;
            } else {
                setEnabled( m_original, FALSE );
                VP_GBK_TEXT( acText, "Listening primary voice..." );
                NM_PlaySound( &m_tVntPlay );
                AC_POST( AC_DRAW );
                ret = playNwsDelay( &m_tVntPlay );
                if ( ret ) {
                    if ( ret == 1 )
                        NM_NextPageVntPlay( &m_tVntPlay );
                    else if ( ret == 2 )
                        NM_LastPageVntPlay( &m_tVntPlay );
                    else if ( ret == VP_LEAVE )
                        return;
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
            m_tVntPlay.state = VP_PLAYING;
            m_tVntPlay.recordNo = 0;
            goto act;
        case 1:
            setEnabled( m_play, TRUE );
            setEnabled( m_stop, TRUE );
            AC_POST( AC_DRAW );
            goto listen;
        default:
            proStop();
        }
        break;
    case AC_REREAD:
        m_scroll->setEnabled( FALSE );
        ret = playNwsDelay( &m_tVntPlay );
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

void DialogWidget::setCurFilePath( QString path )
{
    m_path = path;
    memcpy( BnDCurState, BnDDefState, sizeof( BnDDefState ) );
    procPlayOrPause();
}

void DialogWidget::procPlayOrPause()
{
    if ( m_paused )
        procPlay();
    else
        proPause();
}

void DialogWidget::procPlay()
{
    m_paused = FALSE;
    m_tVntPlay.state = VP_PLAYING;
    m_play->setPixmap( AC_PICTURES( pause ) );
    m_play->update();
    usleep( 200000 );
    m_scroll->setEnabled( TRUE );
    if ( m_first ) {
        iCurSelBn = AC_PLAY;
        setBnState( AC_PLAY );
        parseData();
#ifndef __mips__                // Vendor bug: as in the other two windows
        if ( !m_tVntPlay.data || !VP_DIALOGUE( &m_tVntPlay )->cur ) {
            m_tVntPlay.ready = 0;
            QMessageBox::information( this, QObject::tr( "waring" ), QObject::tr( "lrc file error" ), tr( "OK" ) );
            quit();
            return;
        }
#endif
        if ( !( (T_VntHead *)m_tVntPlay.data )->roles )
            setBnNOActer();
        setHeadNode( &m_tVntPlay );
        m_tVntPlay.state = VP_PLAYING;
        m_tVntPlay.textColor = colorGroup().foreground().rgb();
        start();
    } else if ( iCurSelBn == AC_STOP ) {
        iCurSelBn = AC_PLAY;
        setBnState( AC_PLAY );
        setHeadNode( &m_tVntPlay );
        start();
    }
}

void DialogWidget::proPause()
{
    m_play->setPixmap( AC_PICTURES( play ) );
    m_play->update();
    if ( iCurSelBn == AC_PLAY )
        setBnState( AC_PLAY );
    m_tVntPlay.state = VP_PAUSED;
    m_paused = TRUE;
    usleep( 200000 );
}

void DialogWidget::proStop()
{
    m_order->setPixmap( AC_PICTURES( inorder ) );
    m_order->update();
    m_play->setPixmap( AC_PICTURES( play ) );
    m_play->update();
    iCurSelBn = AC_STOP;
    setBnState( iCurSelBn );
    m_tVntPlay.state = VP_STOPPED;
    usleep( 300000 );
    m_tVntPlay.order = 0;
    NM_StopSound( &m_tVntPlay );
    m_scroll->setEnabled( FALSE );
    m_paused = TRUE;
    setHeadNode( &m_tVntPlay );
    m_scroll->setValue( 0 );
    NM_TypeSetVntPlay( &m_tVntPlay );
    NM_DrawVntPlay( &m_tVntPlay, 0 );
    NM_ClearHint( &m_tVntPlay );
}

void DialogWidget::proRead()
{
    iCurSelBn = AC_READ;
    setBnState( iCurSelBn );
    m_play->setPixmap( AC_PICTURES( pause ) );
    m_play->update();
    m_tVntPlay.state = VP_STOPPED;
    usleep( 400000 );
    NM_StopSound( &m_tVntPlay );
    m_tVntPlay.state = VP_PLAYING;
    m_paused = FALSE;
    start();
}

void DialogWidget::proAct()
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
    case VP_NWC:
        m_tVntPlay.state = VP_STOPPED;
        usleep( 250000 );
        NM_StopSound( &m_tVntPlay );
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
void DialogWidget::proReRead()
{
    iCurSelBn = AC_REREAD;
    NM_DrawHintStr( &m_tVntPlay, "" );
    setBnState( iCurSelBn );
    m_play->setPixmap( AC_PICTURES( pause ) );
    m_play->update();
    m_tVntPlay.state = VP_STOPPED;
    usleep( 400000 );
    m_paused = FALSE;
    NM_PlaySound( &m_tVntPlay );
    m_tVntPlay.state = VP_PLAYING;
    start();
}

// the order of the sentences: once, three times each, backwards, at random
void DialogWidget::proOrder()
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
        start();
        break;
    }
}

void DialogWidget::paintEvent( QPaintEvent * )
{
#ifndef __mips__
    if ( !m_tVntPlay.ready || !m_tVntPlay.data || !VP_DIALOGUE( &m_tVntPlay )->cur )
        return;
#endif
    setBnState( iCurSelBn );
    NM_PlayCurPageVntPlay( &m_tVntPlay, 0 );
    if ( m_tVntPlay.state == VP_FL_PROMPT )
        AC_DrawFLPromtOnScreen( &m_tVntPlay );
    else if ( m_tVntPlay.state == VP_ACT_SELECT )
        AC_DrawActSelectOnScreen( &m_tVntPlay );
    else if ( m_tVntPlay.state == VP_ACT_PROMPT )
        AC_DrawACPromtOnScreen( &m_tVntPlay );
}

void DialogWidget::keyPressEvent( QKeyEvent *e )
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
            iCurSelBn = AC_ACT;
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

void DialogWidget::mouseReleaseEvent( QMouseEvent *e )
{
#ifdef NOAH_HOST_PORT
    int x = e->x() - 4;                 // Vendor bug: the text begins at 4, 4
    int y = e->y() - 4;
#else
    int x = e->x();
    int y = e->y();
#endif
    if ( !AC_LBUTTONUPOnFLReadPrompt( &m_tVntPlay, x, y ) )
        return;
    if ( !AC_LBUTTONUPOnActorSelect( &m_tVntPlay, x, y ) ) {
        setEnabled( m_play, TRUE );
        setEnabled( m_stop, TRUE );
        m_scroll->setEnabled( TRUE );
        m_scroll->setValue( 0 );
        setHeadNode( &m_tVntPlay );
        iCurSelBn = AC_ACT;
        m_tVntPlay.state = VP_PLAYING;
        m_tVntPlay.recordNo = 0;
        start();
    } else if ( AC_LBUTTONUPOnActorSelect( &m_tVntPlay, x, y ) == 10 ) {
        // RE: vendor bug: a second time, see crazywidget.cpp
        iCurSelBn = AC_PLAY;
        setBnState( AC_PLAY );
        m_scroll->setEnabled( TRUE );
        m_tVntPlay.state = VP_PLAYING;
        start();
        return;
    }
    AC_LBUTTONUPOnACReadPrompt( &m_tVntPlay, x, y );
}

void DialogWidget::setBnState( int state )
{
    // RE: -1 to 7 are let through, the table has 0 to 5
    if ( state < -1 || state > 7 )
        return;
#ifndef __mips__
    if ( state < 0 || state > 5 )
        return;
#endif
    for ( int i = 0; i < 8; i++ ) {
        if ( !BnDCurState[state][i] )
            setEnabled( m_buttons->find( i ).data(), FALSE );
        else
            setEnabled( m_buttons->find( i ).data(), TRUE );
    }
}

void DialogWidget::customEvent( QCustomEvent *e )
{
    if ( e->type() == AC_DRAW ) {
        NM_PlayCurPageVntPlay( &m_tVntPlay, acText );
        memset( acText, 0, 128 );
    } else if ( e->type() == AC_SCROLL ) {
        if ( m_scroll && !m_scroll->draggingSlider() )
            m_scroll->setValue( NM_GetCurPageValue( &m_tVntPlay ) );
    }
}

void DialogWidget::SuspendThread()
{
    CSysThread::SuspendThread();
}

void DialogWidget::ResumeThread()
{
    CSysThread::ResumeThread();
}

void DialogWidget::wait( unsigned long ms )
{
    CSysThread::wait( ms );
}

void DialogWidget::start()
{
#ifdef NOAH_HOST_PORT
    acStart( this );
#else
    CSysThread::start();
#endif
}

void DialogWidget::stop()
{
    CSysThread::stop();
}

void DialogWidget::proPriVolume()
{
    if ( m_tVntPlay.state == VP_PAUSED ) {
        m_play->setPixmap( AC_PICTURES( pause ) );
        m_play->update();
    }
    setEnabled( m_original, FALSE );
    m_tVntPlay.state = 1;
}

void DialogWidget::setEnabled( button3State *button, bool on )
{
    button->setEnable( on );
}

void DialogWidget::proLang()
{
    if ( m_tVntPlay.show == VP_SHOW_TEXT ) {
        m_tVntPlay.show = VP_SHOW_CHINESE;
        m_lang->setPixmap( AC_PICTURES( chi ) );
        m_lang->update();
    } else if ( m_tVntPlay.show == VP_SHOW_CHINESE ) {
        m_tVntPlay.show = VP_SHOW_BOTH;
        m_lang->setPixmap( AC_PICTURES( chi_for ) );
        m_lang->update();
    } else if ( m_tVntPlay.show == VP_SHOW_BOTH ) {
        m_tVntPlay.show = VP_SHOW_TEXT;
        m_lang->setPixmap( AC_PICTURES( foreign ) );
        m_lang->update();
    }
    NM_TypeSetVntPlay( &m_tVntPlay );
    NM_DrawVntPlay( &m_tVntPlay, 0 );
}

void DialogWidget::SetPage()
{
    if ( iCurSelBn != AC_READ ) {
        ac_scroll = 3;
        if ( m_scroll )
            NM_SetPageVntPlay( &m_tVntPlay, m_scroll->value() );
    }
}

void DialogWidget::parseData()
{
    m_first = FALSE;
#ifndef __mips__
    if ( InitVntData( &m_tVntPlay, this, m_path ) )
        return;
#else
    InitVntData( &m_tVntPlay, this, m_path );
#endif
    int n = NM_CountPagesNum( &m_tVntPlay, 0, 0 );
    NM_Random( &m_tVntPlay );
    m_scroll->setMinValue( 0 );
    m_scroll->setMaxValue( n );
}

void DialogWidget::closeEvent( QCloseEvent * )
{
    quit();
}

void DialogWidget::quit()
{
    printf( "--------------quit---------\n" );
    iCurSelBn = -1;
    m_tVntPlay.state = VP_STOPPED;
    usleep( 300000 );
    stop();
    ac_scroll = 0;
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
