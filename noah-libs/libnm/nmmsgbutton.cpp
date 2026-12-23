/*
 * NMMsgButton -- see nmmsgbutton.h.
 */
#include "nmmsgbutton.h"

#include <qpainter.h>
#include <qimage.h>
#include <qtopia/resource.h>

NMMsgButton::NMMsgButton( QWidget *parent, const char *name )
    : QPushButton( parent, name )
{
    init();
}

void NMMsgButton::init()
{
    setBackgroundMode( PaletteBase );
}

void NMMsgButton::drawButton( QPainter *p )
{
    QImage image;
    if ( isDown() )
        image = Resource::loadImage( "public/control/msgdlg_bt0.png" );
    else
        image = Resource::loadImage( "public/control/msgdlg_bt1.png" );

    if ( image.width() != width() || image.height() != height() )
        image = image.smoothScale( width(), height() );

    p->drawImage( 0, 0, image );
    p->drawText( 0, 0, width(), height(), AlignCenter, text() );
}
