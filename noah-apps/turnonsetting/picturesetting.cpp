#include <qmap.h>                  // RE: first, for the registers in the constructor
#include <qapplication.h>
#include <qimage.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qpe/config.h>
#include <qpe/qpeapplication.h>
#include <stdlib.h>
#include "bottomzone.h"
#include "picturesetting.h"
#include "nmtapbutton.h"
#include "rightlist.h"
#include "rightzone.h"

PictureZone::PictureZone( QWidget *parent, const char *name, WFlags f )
    : QWidget( parent, name, f )
{
    setBackgroundPixmap( QPixmap( QPEApplication::qpeDir() + "pics/np1000/systemsettings/settings_bg.png" ) );
    setBackgroundOrigin( ParentOrigin );
    m_inlineTap = new NMTapButton( this, 0, 0 );
    m_inlineTap->setFocusPolicy( NoFocus );
    m_inlineTap->setText( toUnicode( "内置图片" ) );
    m_inlineTap->setBackgroundPixmap( *backgroundPixmap() );
    m_inlineTap->setBackgroundOrigin( ParentOrigin );
    m_inlineTap->setGeometry( 0, 18, 92, 39 );
    connect( m_inlineTap, SIGNAL(clicked()), this, SLOT(slotProcTapInlineClicked()) );
    m_albumTap = new NMTapButton( this, 0, 0 );
    m_albumTap->setFocusPolicy( NoFocus );
    m_albumTap->setText( toUnicode( "我的相册" ) );
    m_albumTap->setBackgroundPixmap( *backgroundPixmap() );
    m_albumTap->setBackgroundOrigin( ParentOrigin );
    m_albumTap->setGeometry( 0, 56, 92, 39 );
    connect( m_albumTap, SIGNAL(clicked()), this, SLOT(slotProcTapAlbumClicked()) );
    m_right = new RightZone( SettingPicture, this );
    m_list = new RightList( SettingPicture, this );
    slotProcTapInlineClicked();
}

static inline QString toUnicode( const char *text )
{
    QString s = text;
    s = QTextCodec::codecForName( "GBK" )->toUnicode( text );
    return s;
}

void PictureZone::slotProcTapInlineClicked()
{
    m_inlineTap->setSelected( TRUE );
    m_albumTap->setSelected( FALSE );
    m_list->hide();
    m_right->show();
    m_right->setFocus();
}

void PictureZone::slotProcTapAlbumClicked()
{
    m_inlineTap->setSelected( FALSE );
    m_albumTap->setSelected( TRUE );
    m_list->show();
    m_right->hide();
}

PictureZone::~PictureZone()
{
}

// RE: never called
void PictureZone::selectNone()
{
    m_right->selectNone();
    m_list->listBox()->selectNone();
}

void PictureSetting::buttonClicked( int button )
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

void PictureSetting::saveConfig()
{
    QString path = m_zone->currentPath();
    Config cfg( "TurnonSetting" );
    cfg.setGroup( "Setting" );
    if ( path.right( 4 ).lower() == ".gif" || path.startsWith( QPEApplication::qpeDir() + "data/system/turnon/picture/picture" ) ) {
        cfg.writeEntry( "PICTURE", QTextCodec::codecForName( "gbk" )->toUnicode( path.local8Bit().data() ) );
    } else {
        QImage img( path );
        if ( !img.isNull() && ( img.height() > 240 || img.width() > 320 ) ) {
            img.smoothScale( 320, 240 ).save( "/Settings/turnon_image.bmp", "BMP" );
            cfg.writeEntry( "PICTURE", QString( "/Settings/turnon_image.bmp" ) );
        } else {
            cfg.writeEntry( "PICTURE", QTextCodec::codecForName( "gbk" )->toUnicode( path.local8Bit().data() ) );
        }
    }
    cfg.write();
    system( "/bin/sync" );
}

bool PictureSetting::eventFilter( QObject *, QEvent *e )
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

PictureSetting::PictureSetting( QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar )
    : NMQDialog( parent, name, modal, f, hasTaskBar )
{
    setWFlags( WStyle_ContextHelp );
    setCaption( toUnicode( "开机图片" ) );
    setBackgroundPixmap( QPixmap( QPEApplication::qpeDir() + "pics/np1000/systemsettings/settings_bg.png" ) );
    m_page = new QWidget( this );
    m_page->setFixedSize( 320, 214 );
    m_page->setBackgroundPixmap( *backgroundPixmap() );
    m_page->setBackgroundOrigin( ParentOrigin );
    m_layout = new QVBoxLayout( m_page );
    m_zone = new PictureZone( m_page );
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

QString PictureZone::currentPath()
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

PictureSetting::~PictureSetting()
{
}
