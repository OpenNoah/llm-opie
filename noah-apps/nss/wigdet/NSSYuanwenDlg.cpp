#include <stdlib.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include "NSSLoadMadExport.h"
#include "NSSPublic.h"
#include "NSSPushButton.h"
#include "NSSYuanwenDlg.h"
#include "mynmqtextview.h"

NSSYuanwenDlg::NSSYuanwenDlg( QString text, QString file, NSSPLayMp3 *player, QWidget *parent, const char *name, bool modal, uint flags )
    : NSSQDialog( parent, name, modal, flags )
{
    if ( player ) {
        m_playState = NSSPLayMp3::state;
        connect( player, SIGNAL( mp3playover() ), this, SLOT( testplay() ) );
    }
    else
        m_playState = NSSPLayMp3::STOPPED;
    m_text = text;
    m_file = file;
    m_pPlayer = player;
    initUI();
    changePlayBt();
}

NSSYuanwenDlg::~NSSYuanwenDlg()
{
}

int NSSYuanwenDlg::exec()
{
    return QDialog::exec();
}

void NSSYuanwenDlg::initUI()
{
    QPixmap back( NSS_PIC( "yuanwen_bg.bmp" ) );
    if ( !back.isNull() ) {
        setBackgroundPixmap( back );
        setFixedSize( back.size() );
    }
    NSSPushButton *close = new NSSPushButton( QPixmap( NSS_PIC( "yuanwen_close.png" ) ), QPixmap( NSS_PIC( "yuanwen_close_hit.png" ) ), this );
    connect( close, SIGNAL( clicked() ), this, SLOT( closeWin() ) );
    close->move( width() - close->width() - 9, ( 26 - QPixmap( NSS_PIC( "yuanwen_close.png" ) ).height() ) / 2 );
    m_pView = new MyNMQTextView( this );
    m_pView->setFrameStyle( QFrame::NoFrame );
    m_pView->viewport()->setBackgroundColor( white );
    m_pView->setTextFormat( RichText );
    m_pView->setGeometry( QRect( 10, 23, 480, 313 ) );
    m_pView->setText( QTextCodec::codecForName( "GBK" )->toUnicode( m_text.latin1() ) );
    m_pPlay = new NSSPushButton( QPixmap( NSS_PIC( "playmp3.png" ) ), QPixmap( NSS_PIC( "playmp3_hit.png" ) ), this );
    connect( m_pPlay, SIGNAL( clicked() ), this, SLOT( playmp3() ) );
    m_pPlay->move( ( rect().width() - m_pPlay->width() ) / 2, rect().height() - ( m_pPlay->height() + 46 ) / 2 );
    m_pTimer = new QTimer( this );
    connect( m_pTimer, SIGNAL( timeout() ), this, SLOT( testplay() ) );
}

void NSSYuanwenDlg::closeWin()
{
    close();
}

void NSSYuanwenDlg::setState( int state )
{
    m_playState = state;
    changePlayBt();
}

void NSSYuanwenDlg::playmp3()
{
    if ( m_playState == NSSPLayMp3::STOPPED ) {
        m_pPlayer->playmp3( m_file, 1 );
        m_playState = NSSPLayMp3::PLAYING;
    }
    else if ( m_playState == NSSPLayMp3::PAUSED ) {
        m_pPlayer->continuemp3();
        m_playState = NSSPLayMp3::PLAYING;
    }
    else {
        m_pPlayer->pausemp3();
        m_playState = NSSPLayMp3::PAUSED;
    }
    changePlayBt();
    emit playStateChanged( m_playState );
}

void NSSYuanwenDlg::changePlayBt()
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
}

// The recording is over.
void NSSYuanwenDlg::testplay()
{
    m_playState = NSSPLayMp3::STOPPED;
    changePlayBt();
    emit playStateChanged( m_playState );
}
