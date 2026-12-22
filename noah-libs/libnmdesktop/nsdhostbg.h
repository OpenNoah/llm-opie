/* nsdhostbg.h - host-native builds (noah-qws, NOAH_HOST_RESIZE): the desktop
 * picture as the background of a window enlarged past the device's screen,
 * stretched to it (setBackgroundPixmap would tile it). */
#ifndef NSDHOSTBG_H
#define NSDHOSTBG_H

#ifdef NOAH_HOST_RESIZE
#include <qimage.h>
#include <qpixmap.h>

inline QPixmap nsdHostBg( const QPixmap &pix, const QSize &size )
{
    if ( pix.isNull() || ( size.width() <= pix.width() && size.height() <= pix.height() ) )
        return pix;
    const QSize s = size.expandedTo( pix.size() );
    QPixmap p;
    p.convertFromImage( pix.convertToImage().smoothScale( s.width(), s.height() ) );
    return p;
}
#endif

#endif
