#include <qmap.h>                  // RE: first, for the registers in the constructor
#include <qimage.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlcdnumber.h>
#include <qpalette.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpe/global.h>
#include <stdio.h>
#include "madplayer.h"
#include "madplayerinit.h"
#include "respondalarmdlg.h"

extern "C" {
int playmp3( const char *name );
int InitPlayWAV( void );
int DestroyPlayWAV( void );
int PlayWAVFile( const char *name );
int StopPlayWAV( void );
int IsPlayWAVOnIdle( void );
}

extern QString g_Path;
QString PICPATH = "/pics/np1000/alarmsetting/";
const char *picName[] = { "alarm_alarm1.png", "alarm_alarm2.png", "alarm_alarm3.png" };
int g_colorFlg = 0;

RespondAlarmDlg::RespondAlarmDlg( QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar )
    : NMQDialog( parent, name, modal, f, hasTaskBar )
{
    setCaption( tr( "闹铃提醒" ) );
    clearWFlags( WStyle_ContextHelp | WStyle_Minimize );
    setFixedSize( 160, 80 );
    m_running = TRUE;
    m_type = MusicNone;
    m_index = 0;
    m_alone = FALSE;
    m_ready = FALSE;
    m_drawTimer = new QTimer( this );
    m_drawTimer->start( 500 );
    m_closeTimer = new QTimer( this );
    m_pic = new QLabel( "", this, "", WRepaintNoErase );
    m_pic->setScaledContents( TRUE );
    m_pic->setFixedSize( 60, 50 );
    loadPix();
    m_pic->setPixmap( m_pics[m_index] );
    m_lcd = new QLCDNumber( this );
    m_lcd->setNumDigits( 8 );
    m_lcd->setFrameStyle( 0 );
    QPalette pal = m_lcd->palette();
    pal.setColor( QColorGroup::Light, foregroundColor() );
    pal.setColor( QColorGroup::Midlight, foregroundColor() );
    pal.setColor( QColorGroup::Dark, foregroundColor() );
    pal.setColor( QColorGroup::Shadow, foregroundColor() );
    m_lcd->setPalette( pal );
    m_text = new QLabel( tr( "闹铃时间到:" ), this );
    m_text->setBackgroundMode( PaletteBase );
    m_text->setAlignment( AlignCenter );
    m_text->hide();
    m_vbox = new QVBoxLayout( 2 );
    m_vbox->addWidget( m_text );
    m_vbox->addWidget( m_lcd );
    m_hbox = new QHBoxLayout( this, 5, 10 );
    m_hbox->addWidget( m_pic );
    m_hbox->addLayout( m_vbox );
    m_hbox->setResizeMode( QLayout::FreeResize );
    m_hbox->setAlignment( AlignCenter );
    connect( m_drawTimer, SIGNAL(timeout()), this, SLOT(drawPic()) );
    connect( m_closeTimer, SIGNAL(timeout()), this, SLOT(closeMusic()) );
}

void RespondAlarmDlg::loadPix()
{
    QString path = g_Path + PICPATH;
    QImage img;
    for ( int i = 0; i < 3; i++ ) {
        img = QImage( path + picName[i] );
        if ( img.depth() == 32 ) {
            // Mix it with the background, there is no alpha here
            const QColor &c = m_pic->backgroundColor();
            int r = c.red();
            int b = c.blue();
            int g = c.green();
            int w = img.width();
            int h = img.height();
            uchar *p = img.bits();
            for ( int k = 0; k < h * w * 4; k += 4 ) {
                int sr = p[k + 2];
                int sg = p[k + 1];
                int sb = p[k];
                int a = p[k + 3];
                p[k] = ( sb * a + b * ( 255 - a ) ) / 255;
                p[k + 1] = ( sg * a + g * ( 255 - a ) ) / 255;
                p[k + 2] = ( sr * a + r * ( 255 - a ) ) / 255;
            }
            img.setAlphaBuffer( FALSE );
        }
        m_pics[i].convertFromImage( img );
    }
}

void RespondAlarmDlg::setMusic( QString path, MusicType type )
{
    if ( type == MusicDefault )
        type = MusicMp3;
    m_path = qstrdup( QTextCodec::codecForName( "gb2312" )->fromUnicode( path ) );
    printf( "music path char * is %s\n", m_path );
    m_closeTimer->start( 52000 );
    if ( !m_ready ) {
        m_type = type;
        if ( m_type == MusicMp3 ) {
            if ( InitMp3() )
                m_ready = TRUE;
            else
                m_ready = FALSE;
        }
        if ( m_type == MusicWav ) {
            if ( InitPlayWAV() >= 0 )
                m_ready = TRUE;
            else
                m_ready = FALSE;
        }
    } else if ( type != m_type ) {
        if ( m_type == MusicMp3 ) {
            StopMp3();
            DestroyMp3();
            if ( InitPlayWAV() >= 0 )
                m_ready = TRUE;
            else
                m_ready = FALSE;
        }
        if ( m_type == MusicWav ) {
            StopPlayWAV();
            DestroyPlayWAV();
            if ( InitMp3() )
                m_ready = TRUE;
            else
                m_ready = FALSE;
        }
        m_type = type;
    }
    playMusic();
}

void RespondAlarmDlg::closeMusic()
{
    m_alone = TRUE;
    close();
}

void RespondAlarmDlg::keyPressEvent( QKeyEvent *e )
{
    if ( e )
        close();
}

RespondAlarmDlg::~RespondAlarmDlg()
{
    delete m_pic;
    m_pic = 0;
    delete m_vbox;
    m_vbox = 0;
    delete m_hbox;
    m_hbox = 0;
    delete m_lcd;
    m_lcd = 0;
    delete m_text;
    m_text = 0;
    delete m_drawTimer;
    m_drawTimer = 0;
    delete m_closeTimer;
    m_closeTimer = 0;
}

bool RespondAlarmDlg::event( QEvent *e )
{
    if ( e->type() == QEvent::WindowDeactivate )
        close();
    return NMQDialog::event( e );
}

void RespondAlarmDlg::setText( QString text )
{
    m_lcd->display( text );
}

void RespondAlarmDlg::drawPic()
{
    m_index++;
    if ( m_index == 3 )
        m_index = 0;
    m_pic->setPixmap( m_pics[m_index] );
    if ( m_running && m_ready && m_type == MusicMp3 && IsMp3OnIdle() == 1 )
        playMusic();
    if ( m_running && m_ready && m_type == MusicWav && IsPlayWAVOnIdle() == 1 )
        playMusic();
    if ( m_index == 0 ) {
        g_colorFlg++;
        if ( g_colorFlg == 8 )
            g_colorFlg = 1;
        Global::OpenLEDLight_One( g_colorFlg );
    }
}

void RespondAlarmDlg::playMusic()
{
    if ( m_type == MusicMp3 && m_ready ) {
        if ( IsMp3OnIdle() != 1 )
            StopMp3();
        playmp3( m_path );
        if ( IsMp3OnIdle() == 1 )
            m_ready = FALSE;
    }
    if ( m_type == MusicWav && m_ready ) {
        if ( IsPlayWAVOnIdle() != 1 )
            StopPlayWAV();
        PlayWAVFile( m_path );
        if ( IsPlayWAVOnIdle() == 1 )
            m_ready = FALSE;
    }
}

void RespondAlarmDlg::closeEvent( QCloseEvent *e )
{
    m_running = FALSE;
    if ( m_type == MusicMp3 && m_ready ) {
        StopMp3();
        DestroyMp3();
    }
    if ( m_type == MusicWav && m_ready ) {
        StopPlayWAV();
        DestroyPlayWAV();
    }
    m_drawTimer->stop();
    m_closeTimer->stop();
    Global::CloseLEDLight();
    e->accept();
}
