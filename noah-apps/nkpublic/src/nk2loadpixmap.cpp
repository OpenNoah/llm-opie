// The NK2 framework's picture loaders (see nk2loadpixmap.h).

#include "nk2loadpixmap.h"
#include "nk2common.h"

QPixmap nk2LoadPixmap( const QString &name )
{
    QString file = name;
    QPixmap pm( file );
    if ( pm.isNull() ) {
	file = NK2_PICS_PATH + name + ".png";
	pm.load( file );
    }
    if ( pm.isNull() ) {
	file = NK2_PICS_PATH + name + ".bmp";
	pm.load( file );
    }
    return pm;
}

QIconSet nk2LoadIconSet( const QString &name )
{
    QIconSet icons;
    icons.setPixmap( nk2LoadPixmap( name ), QIconSet::Automatic, QIconSet::Normal );
    icons.setPixmap( nk2LoadPixmap( name + "_clk" ), QIconSet::Automatic, QIconSet::Active );
    icons.setPixmap( nk2LoadPixmap( name + "_gry" ), QIconSet::Automatic, QIconSet::Disabled );
    return icons;
}
