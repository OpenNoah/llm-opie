#include <stdlib.h>
#include <qfile.h>
#include <qlayout.h>
#include <qtimer.h>
#include "../../noah-libs/libnm/nmmessagedialog.h"
#include "NSSAnswerDom.h"
#include "NSSListeningWidget.h"
#include "NSSLoadMadExport.h"
#include "NSSPublic.h"
#include "NSSPushButton.h"
#include "NSSThemeHandle.h"
#include "NSSYuanwenDlg.h"

NSSPLayMp3 *NSSListeningWidget::m_mp3player = 0;

NSSListeningWidget::NSSListeningWidget( QWidget *parent )
    : NSSExerciseBase( parent ), m_number( 0 )
{
    m_questions.setAutoDelete( true );
    m_playState = NSSPLayMp3::STOPPED;
    m_bStarting = false;
    if ( !m_mp3player )
        m_mp3player = new NSSPLayMp3();
    m_mp3player->addRef();
    connect( m_mp3player, SIGNAL( mp3playover() ), this, SLOT( playfinished() ) );
    connect( m_mp3player, SIGNAL( otherplay() ), this, SLOT( otherplaying() ) );
    initUI();
    m_type = TEST_LISTENING;
}

NSSListeningWidget::~NSSListeningWidget()
{
    m_questions.clear();
    if ( m_mp3player ) {
        m_mp3player->removeRef();
        if ( m_mp3player->getRefCount() == 0 ) {
            if ( m_mp3player )
                delete m_mp3player;
            m_mp3player = 0;
        }
    }
}

void NSSListeningWidget::initUI()
{
    setShowCollectButton( false );
    m_pPlay = new NSSPushButton( QPixmap( NSS_PIC( "playmp3.png" ) ), QPixmap( NSS_PIC( "playmp3_hit.png" ) ), m_pContent );
    m_pPlay->setGrayPixmap( QPixmap( NSS_PIC( "playmp3_gry.png" ) ) );
    connect( m_pPlay, SIGNAL( clicked() ), this, SLOT( playmp3() ) );
    m_pShowText = new NSSPushButton( QPixmap( NSS_PIC( "yuanw.png" ) ), QPixmap( NSS_PIC( "yuanw_hit.png" ) ), m_pContent );
    m_pShowText->setGrayPixmap( QPixmap( NSS_PIC( "yuanw_gry.png" ) ) );
    connect( m_pShowText, SIGNAL( clicked() ), this, SLOT( showYuanwen() ) );
    m_pShowText->hide();
    m_pLayout = new QVBoxLayout( m_pContent );
    QHBoxLayout *row = new QHBoxLayout( m_pLayout );
    row->addWidget( m_pPlay );
    row->addSpacing( 6 );
    row->addWidget( m_pShowText );
    row->addStretch();
    m_pTimer = new QTimer( this );
    connect( m_pTimer, SIGNAL( timeout() ), this, SLOT( testplaymp3() ) );
}

void NSSListeningWidget::setContent( void *data )
{
    STListening *test = (STListening *)data;
    m_questions.clear();
    m_mp3File = test->file;
    m_number = test->number;
    m_text = test->text;
    if ( m_text.length() == 0 )
        m_pShowText->hide();
    for ( uint i = 0; i < test->questions.count(); i++ ) {
        NSSExerciseBase *widget = NSSPublic::CreateExerciseByID( test->questions.at( i )->type, m_pContent, test->english );
        if ( widget ) {
            widget->setContent( test->questions.at( i )->data );
            widget->setSaveError( false );
            widget->show();
            m_questions.append( widget );
            m_pLayout->addWidget( widget );
        }
    }
    m_pLayout->addStretch();
}

void NSSListeningWidget::setExamWidth( int width )
{
    m_pContent->setFixedWidth( width );
    for ( NSSExerciseBase *widget = m_questions.first(); widget; widget = m_questions.next() )
        widget->setExamWidth( width );
}

void NSSListeningWidget::setExamEnabled( bool on )
{
    if ( !on ) {
        if ( m_mp3player->getState() != NSSPLayMp3::STOPPED )
            m_mp3player->stopmp3();
    }
}

// The text of the recording can be seen after the answer.
void NSSListeningWidget::setStat( int state )
{
    m_state = (State)state;
    if ( state >= NOTDONE && state <= FINISHED ) {
        if ( state == TIPS || state == FINISHED ) {
            if ( m_mp3player->getState() != NSSPLayMp3::STOPPED )
                m_mp3player->stopmp3();
            if ( m_text.simplifyWhiteSpace().length() != 0 )
                m_pShowText->show();
        }
        else
            m_pShowText->hide();
    }
    changePlayBt();
}

void NSSListeningWidget::playmp3()
{
    if ( !QFile::exists( tr( m_mp3File.latin1() ) ) ) {
        NSSLOG( 155, ( "do not find mp3 file :%s", m_mp3File.latin1() ) )
        return;
    }
    if ( m_number > 0 || m_state == FINISHED || m_state == TIPS ) {
        if ( m_playState == NSSPLayMp3::STOPPED ) {
            if ( m_mp3player->getState() != NSSPLayMp3::STOPPED ) {
                if ( NMMessageDialog::information( this, tr( "播放器正在播放别的题目,你需要停止播放别的且播放此题语音吗?" ), tr( "是的" ),
                                                   tr( "取消" ), QString::null ) != 1 )
                    return;
            }
            m_bStarting = true;
            m_mp3player->playmp3( m_mp3File, 1 );
            m_playState = NSSPLayMp3::PLAYING;
            m_bStarting = false;
            changePlayBt();
        }
        else if ( m_playState == NSSPLayMp3::PAUSED ) {
            m_mp3player->continuemp3();
            m_playState = NSSPLayMp3::PLAYING;
            changePlayBt();
        }
        else {
            m_mp3player->pausemp3();
            m_playState = NSSPLayMp3::PAUSED;
            changePlayBt();
        }
    }
}

void NSSListeningWidget::changePlayBt()
{
    switch ( m_playState ) {
    case NSSPLayMp3::STOPPED:
    case NSSPLayMp3::PAUSED:
        m_pPlay->setNormalPixmap( QPixmap( NSS_PIC( "playmp3.png" ) ) );
        m_pPlay->setHitPixmap( QPixmap( NSS_PIC( "playmp3_hit.png" ) ) );
        m_pPlay->setGrayPixmap( QPixmap( NSS_PIC( "playmp3_gry.png" ) ) );
        break;
    case NSSPLayMp3::PLAYING:
        m_pPlay->setNormalPixmap( QPixmap( NSS_PIC( "pausepm3.png" ) ) );
        m_pPlay->setHitPixmap( QPixmap( NSS_PIC( "pausepm3_hit.png" ) ) );
        m_pPlay->setGrayPixmap( QPixmap( NSS_PIC( "pausepm3_gry.png" ) ) );
        break;
    }
    if ( m_number == 0 && m_playState == NSSPLayMp3::STOPPED && m_state == NOTDONE )
        m_pPlay->setEnabled( false );
    else
        m_pPlay->setEnabled( true );
}

void NSSListeningWidget::testplaymp3()
{
    if ( m_mp3player->isOnIdle() ) {
        m_playState = NSSPLayMp3::STOPPED;
        changePlayBt();
    }
}

void NSSListeningWidget::playfinished()
{
    if ( m_playState == NSSPLayMp3::PAUSED || m_playState == NSSPLayMp3::PLAYING ) {
        m_number--;
        m_playState = NSSPLayMp3::STOPPED;
        NSSAnswerDom dom( m_fileName );
        printf( "-------------NSSListeningWidget::playfinished %s --------------\n", m_path.latin1() );
        if ( !dom.addReadNumber( m_path, m_catalog, m_number ) )
            NSSLOG( 317, ( "save listening exercise count failed!" ) )
        changePlayBt();
    }
}

void NSSListeningWidget::otherplaying()
{
    if ( ( m_playState == NSSPLayMp3::PAUSED || m_playState == NSSPLayMp3::PLAYING ) && !m_bStarting ) {
        m_playState = NSSPLayMp3::STOPPED;
        m_number--;
        changePlayBt();
    }
}

// RE: not called.
void NSSListeningWidget::setPlayNumber( int number )
{
    if ( number >= 0 ) {
        m_number = number;
        changePlayBt();
    }
}

void NSSListeningWidget::showYuanwen()
{
    NSSYuanwenDlg *dlg = new NSSYuanwenDlg( m_text, m_mp3File, m_mp3player, this, 0, true );
    dlg->setState( m_playState );
    connect( dlg, SIGNAL( playStateChanged(int) ), this, SLOT( playstattChanged(int) ) );
    dlg->exec();
    delete dlg;
}

void NSSListeningWidget::playstattChanged( int state )
{
    m_playState = state;
    changePlayBt();
}
