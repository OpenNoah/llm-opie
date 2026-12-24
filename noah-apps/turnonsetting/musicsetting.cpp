#include <qmap.h>                  // RE: first, for the registers in the constructor
#include <qapplication.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qpe/config.h>
#include <qpe/qpeapplication.h>
#include <stdlib.h>
#include "bottomzone.h"
#include "musicsetting.h"
#include "nmtapbutton.h"
#include "rightlist.h"
#include "rightzone.h"

static inline QString toUnicode( const char *text )
{
    QString s = text;
    s = QTextCodec::codecForName( "GBK" )->toUnicode( text );
    return s;
}

MusicZone::MusicZone( QWidget *parent, const char *name, WFlags f )
    : QWidget( parent, name, f )
{
    m_right = 0;
    m_list = 0;
    setBackgroundPixmap( QPixmap( QPEApplication::qpeDir() + "pics/np1000/systemsettings/settings_bg.png" ) );
    setBackgroundOrigin( ParentOrigin );
    m_inlineTap = new NMTapButton( this, 0, 0 );
    m_inlineTap->setFocusPolicy( NoFocus );
    m_inlineTap->setText( toUnicode( "内置音乐" ) );
    m_inlineTap->setBackgroundPixmap( *backgroundPixmap() );
    m_inlineTap->setBackgroundOrigin( ParentOrigin );
    m_inlineTap->setGeometry( 0, 18, 92, 39 );
    connect( m_inlineTap, SIGNAL(clicked()), this, SLOT(slotProcTapInlineClicked()) );
    m_musicTap = new NMTapButton( this, 0, 0 );
    m_musicTap->setFocusPolicy( NoFocus );
    m_musicTap->setText( toUnicode( "诺亚音乐" ) );
    m_musicTap->setBackgroundPixmap( *backgroundPixmap() );
    m_musicTap->setBackgroundOrigin( ParentOrigin );
    m_musicTap->setGeometry( 0, 56, 92, 39 );
    connect( m_musicTap, SIGNAL(clicked()), this, SLOT(slotProcTapMusicClicked()) );
    m_right = new RightZone( SettingMusic, this );
    m_list = new RightList( SettingMusic, this );
    slotProcTapInlineClicked();
}

void MusicSetting::buttonClicked( int button )
{
    switch ( button ) {
    case ButtonApply:
        saveConfig();
        break;
    case ButtonOk:
        saveConfig();
        close();
        break;
    case ButtonCancel:
        close();
        break;
    }
}

MusicZone::~MusicZone()
{
}

QString MusicZone::currentPath()
{
    QString path;
    if ( m_right->isVisible() )
        path = m_right->currentPath();
    else
        path = m_list->listBox()->currentPath();
    // Nothing chosen on the page shown: the other page's
    if ( path.isNull() || path.isEmpty() ) {
        if ( m_right->isVisible() )
            path = m_list->listBox()->currentPath();
        else
            path = m_right->currentPath();
    }
    return path;
}

void MusicZone::slotProcTapInlineClicked()
{
    m_inlineTap->setSelected( TRUE );
    m_musicTap->setSelected( FALSE );
    m_list->hide();
    m_right->show();
    m_right->setFocus();
}

bool MusicSetting::eventFilter( QObject *, QEvent *e )
{
    if ( e->type() == QEvent::KeyPress ) {
        int key = ( (QKeyEvent *)e )->key();
        if ( key == Key_Escape ) {
            close();
            return TRUE;
        } else if ( key == Key_Enter ) {
            saveConfig();
            close();
            return TRUE;
        }
    }
    return FALSE;
}

void MusicZone::slotProcTapMusicClicked()
{
    m_inlineTap->setSelected( FALSE );
    m_musicTap->setSelected( TRUE );
    m_list->show();
    m_right->hide();
}

// RE: never called
void MusicZone::selectNone()
{
    m_right->selectNone();
    m_list->listBox()->selectNone();
}

MusicSetting::~MusicSetting()
{
}

void MusicSetting::saveConfig()
{
    Config cfg( "TurnonSetting" );
    cfg.setGroup( "Setting" );
    cfg.writeEntry( "MUSIC", QTextCodec::codecForName( "gbk" )->toUnicode( m_zone->currentPath().local8Bit().data() ) );
    cfg.write();
    system( "/bin/sync" );
}

MusicSetting::MusicSetting( QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar )
    : NMQDialog( parent, name, modal, f, hasTaskBar )
{
    setWFlags( WStyle_ContextHelp );
    setCaption( toUnicode( "开机音乐" ) );
    setBackgroundPixmap( QPixmap( QPEApplication::qpeDir() + "pics/np1000/systemsettings/settings_bg.png" ) );
    m_page = new QWidget( this );
    m_page->setFixedSize( 320, 214 );
    m_page->setBackgroundPixmap( *backgroundPixmap() );
    m_page->setBackgroundOrigin( ParentOrigin );
    m_layout = new QVBoxLayout( m_page );
    m_zone = new MusicZone( m_page );
    m_bottom = new BottomZone( m_page );
    connect( m_bottom, SIGNAL(clicked(int)), this, SLOT(buttonClicked(int)) );
    m_layout->addWidget( m_zone );
    m_layout->addWidget( m_bottom );
    m_zone->installEventFilter( this );
    m_zone->rightZone()->installEventFilter( this );
    m_zone->rightList()->installEventFilter( this );
    m_zone->rightList()->listBox()->installEventFilter( this );
    m_bottom->installEventFilter( this );
    qApp->installEventFilter( this );
    showMaximized();
}
