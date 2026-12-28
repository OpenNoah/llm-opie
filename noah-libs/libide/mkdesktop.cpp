#include <qapplication.h>
#include <qdatetime.h>
#include <qfileinfo.h>
#include <qimage.h>
#include <qmessagebox.h>
#include "ideglobal.h"
#include "mkdesktop.h"
#include "nmdialogs.h"
#include "vconfig.h"

MkDesktop::MkDesktop( IdeProj proj )
{
    m_proj = proj;
    createIcon();
    QString file = proj.getPath() + "/" + proj.getName() + ".desktop";
    VConfig *conf = new VConfig( file, VConfig::File );
    conf->setGroup( "Desktop Entry" );
    conf->writeEntry( "Exec", "embeddedkonsole /opt/QtPalmtop/bin/" + proj.getName() );
    if ( m_icon != "" )
        conf->writeEntry( "Icon", "static/desktop/" + m_icon );
    else
        conf->writeEntry( "Icon", "static/desktop/extended_1" );
    conf->writeEntry( "ForcusIcon", "static/desktop/f_extended_1" );
    conf->writeEntry( "Type", "Application" );
    conf->writeEntry( "Name", proj.getName() );
    conf->writeEntry( "Comment", proj.getVersion() );
    conf->writeEntry( "Name[zh_CN]", proj.getName() );
    conf->writeEntry( "Comment[zh_CN]", proj.getVersion() );
    conf->writeEntry( "WifiCheck", 0 );
    conf->write();
    delete conf;
    m_file = file;
}

void MkDesktop::createIcon()
{
    switch ( QMessageBox::information( qApp->activeWindow(), tr( "Noah-IDE" ), tr( "Use default desktop icon?" ),
                                       tr( "Yes" ), tr( "No" ), 0, 1 ) ) {
    case 0:
        m_icon = "";
        break;
    case 1: {
        NMFileBrowser browser( qApp->activeWindow(), 0, true );
        browser.setMultiSelection( false );
        browser.changeCaption( tr( "Select Icon" ) );
        browser.setDir( GBK->toUnicode( "/mnt/UsrDisk/娱乐/我的相册/" ) );
        browser.setNameFilter( "*.png;*.bmp;*.gif;*.jpg" );
        if ( browser.exec( true ) == QDialog::Accepted ) {
            m_icon = ( (NMFileItem *)browser.selectedItem() )->getFilePath();
            QImage image( m_icon );
            QFileInfo info( m_icon );
            m_icon = m_icon.sprintf( "%04d%02d%02d%02d%02d%02d%03d%d", info.lastModified().date().year(),
                                     info.lastModified().date().month(), info.lastModified().date().day(),
                                     info.lastModified().time().hour(), info.lastModified().time().minute(),
                                     info.lastModified().time().second(), info.lastModified().time().msec(),
                                     info.size() );
            image.smoothScale( 60, 66 ).save( m_proj.getPath() + "/" + m_icon + ".png", "PNG" );
        }
        break;
    }
    default:
        m_icon = "";
        break;
    }
}

QString MkDesktop::getDeskTopFile()
{
    return m_file;
}

QString MkDesktop::iconFile()
{
    return m_icon;
}
