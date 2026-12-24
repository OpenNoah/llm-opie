#include <qmap.h>                  // RE: first, for the registers in the constructor
#include <qapplication.h>
#include <qbuttongroup.h>
#include <qpalette.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qpe/config.h>
#include <qpe/qpeapplication.h>
#include <stdlib.h>
#include "greetingsetting.h"
#include "mainentry.h"
#include "musicsetting.h"
#include "nmcheckbox.h"
#include "nmpushbutton.h"
#include "nmradiobutton.h"
#include "picturesetting.h"

static inline QString toUnicode( const char *text )
{
    QString s = text;
    s = QTextCodec::codecForName( "GBK" )->toUnicode( text );
    return s;
}

SettingType MainEntry::getCurrentSetting()
{
    Config cfg( "TurnonSetting" );
    cfg.setGroup( "Setting" );
    return (SettingType)cfg.readNumEntry( "TYPE", SettingNone );
}

MainEntry::MainEntry( QWidget *parent, const char *name, WFlags f )
    : NMQWidget( parent, name, f )
{
    setCaption( toUnicode( "开机设置" ) );
    setWFlags( WStyle_ContextHelp );
    QString path = QPEApplication::qpeDir() + QString( "pics/np1000/turnonsetting/" );
    QPixmap bg;
    bg.load( path + QString( "bg.png" ) );
    setBackgroundPixmap( bg );
    m_music = new NMRadioButton( toUnicode( "开机音乐" ), this, 0 );
    m_music->setFocusPolicy( NoFocus );
    m_music->setGeometry( 32, 22, 180, 20 );
    m_music->setBackgroundPixmap( bg );
    m_music->setBackgroundOrigin( ParentOrigin );
    m_music->setAlignment( AlignLeft | AlignTop );
    QPalette pal( m_music->palette() );
    pal.setColor( QColorGroup::Foreground, black );
    m_music->setPalette( pal );
    m_picture = new NMRadioButton( toUnicode( "开机图片" ), this, 0 );
    m_picture->setFocusPolicy( NoFocus );
    m_picture->setGeometry( 32, 65, 180, 20 );
    m_picture->setBackgroundPixmap( bg );
    m_picture->setBackgroundOrigin( ParentOrigin );
    m_picture->setAlignment( AlignLeft | AlignTop );
    m_picture->setPalette( pal );
    m_greeting = new NMRadioButton( toUnicode( "开机题词" ), this, 0 );
    m_greeting->setFocusPolicy( NoFocus );
    m_greeting->setGeometry( 32, 108, 180, 20 );
    m_greeting->setBackgroundPixmap( bg );
    m_greeting->setBackgroundOrigin( ParentOrigin );
    m_greeting->setAlignment( AlignLeft | AlignTop );
    m_greeting->setPalette( pal );
    m_demo = new NMRadioButton( toUnicode( "功能演示" ), this, 0 );
    m_demo->setFocusPolicy( NoFocus );
    m_demo->setGeometry( 32, 153, 180, 20 );
    m_demo->setBackgroundPixmap( bg );
    m_demo->setBackgroundOrigin( ParentOrigin );
    m_demo->setAlignment( AlignLeft | AlignTop );
    m_demo->setPalette( pal );
    m_none = new NMCheckBox( toUnicode( "开机无效果" ), this, 0 );
    m_none->setFocusPolicy( NoFocus );
    m_none->setGeometry( 12, 193, 150, 20 );
    m_none->setBackgroundPixmap( bg );
    m_none->setBackgroundOrigin( ParentOrigin );
    m_none->setAlignment( AlignLeft | AlignTop );
    m_none->setPalette( pal );
    m_group = new QButtonGroup( this );
    m_group->setFocusPolicy( NoFocus );
    m_group->hide();
    m_group->insert( m_none, 0 );
    m_group->insert( m_music, 1 );
    m_group->insert( m_picture, 2 );
    m_group->insert( m_greeting, 3 );
    m_group->insert( m_demo, 4 );
    connect( m_group, SIGNAL(clicked(int)), this, SLOT(SlotProcButtonGroup(int)) );
    m_setMusic = new NMPushButton( toUnicode( "设置" ), this, 0, 1 );
    m_setMusic->setFocusPolicy( NoFocus );
    m_setMusic->setGeometry( 243, 16, 51, 28 );
    connect( m_setMusic, SIGNAL(clicked()), this, SLOT(slotProcMusicClicked()) );
    m_setPicture = new NMPushButton( toUnicode( "设置" ), this, 0, 1 );
    m_setPicture->setFocusPolicy( NoFocus );
    m_setPicture->setGeometry( 243, 60, 51, 28 );
    connect( m_setPicture, SIGNAL(clicked()), this, SLOT(slotProcPictureClicked()) );
    m_setGreeting = new NMPushButton( toUnicode( "设置" ), this, 0, 1 );
    m_setGreeting->setFocusPolicy( NoFocus );
    m_setGreeting->setGeometry( 243, 103, 51, 28 );
    connect( m_setGreeting, SIGNAL(clicked()), this, SLOT(slotProcGreetingClicked()) );
    m_ok = new NMPushButton( toUnicode( "确定" ), this, 0, 0 );
    m_ok->setFocusPolicy( NoFocus );
    m_ok->setGeometry( 202, 190, 53, 22 );
    connect( m_ok, SIGNAL(clicked()), this, SLOT(slotProcConfirmClicked()) );
    m_cancel = new NMPushButton( toUnicode( "取消" ), this, 0, 0 );
    m_cancel->setFocusPolicy( NoFocus );
    m_cancel->setGeometry( 262, 190, 53, 22 );
    connect( m_cancel, SIGNAL(clicked()), this, SLOT(slotProcCancelClicked()) );
    setButtonGroup( getCurrentSetting() );
    qApp->installEventFilter( this );
    showMaximized();
}

bool MainEntry::eventFilter( QObject *, QEvent *e )
{
    if ( e->type() == QEvent::KeyPress ) {
        int key = ( (QKeyEvent *)e )->key();
        if ( key == Key_Escape ) {
            close();
            return TRUE;
        } else if ( key == Key_Enter ) {
            slotProcConfirmClicked();
            return TRUE;
        }
    }
    return FALSE;
}

void MainEntry::SlotProcButtonGroup( int id )
{
    if ( id == 0 ) {
        // At least one is always on
        if ( m_none->isChecked() ) {
            m_music->setChecked( FALSE );
            m_picture->setChecked( FALSE );
            m_greeting->setChecked( FALSE );
            m_demo->setChecked( FALSE );
        } else {
            m_music->setChecked( TRUE );
            m_picture->setChecked( FALSE );
            m_greeting->setChecked( FALSE );
            m_demo->setChecked( FALSE );
        }
    } else {
        m_none->setChecked( FALSE );
    }
}

void MainEntry::slotProcConfirmClicked()
{
    if ( m_group->selected() == m_music )
        setCurrentSetting( SettingMusic );
    else if ( m_group->selected() == m_picture )
        setCurrentSetting( SettingPicture );
    else if ( m_group->selected() == m_greeting )
        setCurrentSetting( SettingGreeting );
    else if ( m_group->selected() == m_demo )
        setCurrentSetting( SettingDemo );
    else if ( m_none->isChecked() )
        setCurrentSetting( SettingNone );
    close();
}

void MainEntry::setCurrentSetting( SettingType type )
{
    Config cfg( "TurnonSetting" );
    cfg.setGroup( "Setting" );
    // RE: music is not written
    if ( type != SettingMusic ) {
        cfg.writeEntry( "TYPE", type );
        cfg.write();
    }
    system( "/bin/sync" );
}

void MainEntry::slotProcCancelClicked()
{
    close();
}

void MainEntry::setButtonGroup( SettingType type )
{
    switch ( type ) {
    case SettingNone:
        m_none->setChecked( TRUE );
        m_music->setChecked( FALSE );
        m_picture->setChecked( FALSE );
        m_greeting->setChecked( FALSE );
        m_demo->setChecked( FALSE );
        break;
    case SettingPicture:
        m_none->setChecked( FALSE );
        m_music->setChecked( FALSE );
        m_picture->setChecked( TRUE );
        m_greeting->setChecked( FALSE );
        m_demo->setChecked( FALSE );
        break;
    case SettingGreeting:
        m_none->setChecked( FALSE );
        m_music->setChecked( FALSE );
        m_picture->setChecked( FALSE );
        m_greeting->setChecked( TRUE );
        m_demo->setChecked( FALSE );
        break;
    case SettingDemo:
        m_none->setChecked( FALSE );
        m_music->setChecked( FALSE );
        m_picture->setChecked( FALSE );
        m_greeting->setChecked( FALSE );
        m_demo->setChecked( TRUE );
        break;
    default:                // RE: also music
        m_none->setChecked( TRUE );
        m_music->setChecked( FALSE );
        m_picture->setChecked( FALSE );
        m_greeting->setChecked( FALSE );
        m_demo->setChecked( FALSE );
        break;
    }
}

MainEntry::~MainEntry()
{
}

void MainEntry::slotProcMusicClicked()
{
    MusicSetting dlg( this, 0, TRUE );
    dlg.exec( FALSE );
}

void MainEntry::slotProcPictureClicked()
{
    PictureSetting dlg( this, 0, TRUE );
    dlg.exec( FALSE );
}

void MainEntry::slotProcGreetingClicked()
{
    GreetingSetting dlg( this, 0, TRUE );
    dlg.exec( FALSE );
}
