#include <qmap.h>                  // RE: first, for the registers in the constructor
#include <qdir.h>
#include <qfileinfo.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qpe/config.h>
#include <qpe/qpeapplication.h>
#include "rightzone.h"

RightZone::RightZone( SettingType type, QWidget *parent, const char *name, WFlags f )
    : QWidget( parent, name, f | WRepaintNoErase ), m_index( -1 ), m_type( type )
{
    setGeometry( 92, 0, 224, 184 );
    setFocusPolicy( StrongFocus );
    setFocus();
    loadConfig();
    loadList();
    m_checkedImage = QPixmap( QPEApplication::qpeDir() + "pics/np1000/systemsettings/checkbox_sel.png" ).convertToImage();
    m_uncheckedImage = QPixmap( QPEApplication::qpeDir() + "pics/np1000/systemsettings/checkbox_unsel.png" ).convertToImage();
}

void RightZone::setNames( const QList<QString> &names )
{
    m_names = names;
}

QString RightZone::currentPath()
{
    if ( m_index == -1 )
        return QString::null;
    return *m_paths.at( m_index );
}

void RightZone::mousePressEvent( QMouseEvent * )
{
}

void RightZone::paintEvent( QPaintEvent *e )
{
    QRect r = e->rect();
    QPixmap pix( r.size() );
    pix.fill( this, r.topLeft() );
    QPainter p( &pix );
    p.translate( -r.x(), -r.y() );
    drawBackground( p );
    p.end();
    bitBlt( this, r.x(), r.y(), &pix );
}

void RightZone::mouseReleaseEvent( QMouseEvent *e )
{
    int rows = m_names.count() / 2 + m_names.count() % 2;
    if ( rows <= 0 )
        return;
    int i = e->x() / ( width() / 2 ) + e->y() / ( height() / rows ) * 2;
    if ( i < m_names.count() ) {
        m_index = i;
        update();
        emit clicked( m_index );
    }
}

void RightZone::selectNone()
{
    m_index = -1;
    update();
}

void RightZone::keyPressEvent( QKeyEvent * )
{
}

void RightZone::keyReleaseEvent( QKeyEvent *e )
{
    int n = m_names.count();
    if ( n <= 0 )
        return;
    switch ( e->key() ) {
    case Key_Left:
        m_index--;
        if ( m_index < 0 || m_index >= n )
            m_index = n - 1;
        update();
        break;
    case Key_Up:
        m_index -= 2;
        if ( m_index == -2 ) {
            if ( n % 2 == 1 )
                m_index = n - 2;
            else
                m_index = n - 1;
        } else if ( m_index == -1 ) {
            if ( n % 2 == 0 )
                m_index = n - 2;
            else
                m_index = n - 1;
        } else if ( m_index < 0 || m_index >= n ) {
            m_index = n - 1;
        }
        update();
        break;
    case Key_Right:
        m_index++;
        if ( m_index < 0 || m_index >= n )
            m_index = 0;
        update();
        break;
    case Key_Down:
        m_index += 2;
        if ( m_index < 0 || m_index >= n ) {
            if ( m_index == n + 1 && n >= 3 && n % 2 == 1 )
                m_index = 1;
            else
                m_index = 0;
        }
        update();
        break;
    }
}

RightZone::~RightZone()
{
}

void RightZone::drawBackground( QPainter &p )
{
    p.drawPixmap( 0, 0, QPixmap( QPEApplication::qpeDir() + "pics/np1000/systemsettings/settings_bg.png" ), 92, 0, 224, 184 );
    int n = m_names.count();
    if ( n == 0 )
        return;
    int step = height() / ( n / 2 + n % 2 ) - 2;
    int w = width() / 2;
    int top = ( step - m_checkedImage.height() ) / 2 + 4;
    for ( int i = 0; i < n; i++ ) {
        int x = i % 2 * w + 20;
        int y = top + step * ( i / 2 );
        QString *name = m_names.at( i );
        if ( i == m_index )
            p.drawImage( x, y + 1, m_checkedImage );
        else
            p.drawImage( x, y + 1, m_uncheckedImage );
        // The names start with a number of two digits
        p.drawText( x + 2 + m_checkedImage.width(), y + m_checkedImage.height() - 4,
                    QTextCodec::codecForName( "gbk" )->toUnicode( name->mid( 2 ).local8Bit().data() ) );
    }
}

void RightZone::loadList()
{
    if ( m_type == SettingPicture ) {
        m_dir = QPEApplication::qpeDir() + "data/system/turnon/picture/";
        m_filter = "*.png *.jpg *.gif";
    } else {
        m_dir = QPEApplication::qpeDir() + "data/system/turnon/music/";
        m_filter = "*.mp3";
    }
    m_names.clear();
    m_paths.clear();
    QDir d( m_dir );
    if ( !d.exists() )
        return;
    if ( d.exists() && !d.isReadable() )
        return;
    d.setFilter( QDir::Dirs | QDir::Files | QDir::Drives | QDir::Hidden );
    d.setNameFilter( m_filter );
    const QFileInfoList *list = d.entryInfoList();
    QFileInfoListIterator it( *list );
    QFileInfo *fi;
    while ( ( fi = it.current() ) ) {
        m_names.append( new QString( fi->fileName().left( fi->fileName().findRev( '.' ) ) ) );
        m_paths.append( new QString( fi->filePath() ) );
        if ( m_current == QTextCodec::codecForName( "gbk" )->toUnicode( fi->filePath().local8Bit().data() ) )
            m_index = m_paths.count() - 1;
        ++it;
    }
}

void RightZone::loadConfig()
{
    Config cfg( "TurnonSetting" );
    cfg.setGroup( "Setting" );
    if ( m_type == SettingPicture )
        m_current = cfg.readEntryDirect( "PICTURE", QString::null );
    else
        m_current = cfg.readEntryDirect( "MUSIC", QString::null );
}
