/* ebback.h: the background with the stripes and a line for text (search.png, rename.png) for a
 * window of another size.  Host builds only. */
#ifndef EBBACK_H
#define EBBACK_H

#include <qimage.h>

inline QImage ebBack( const QString &file, int w, int h )
{
    const QImage from = QImage( file ).convertDepth( 32 );
    if ( from.isNull() || ( w <= from.width() && h <= from.height() ) )
	return from;
    QImage to( w, h, 32 );
    for ( int y = 0; y < h; y++ ) {
	const int fy = QMIN( y, from.height() - 1 );
	const QRgb *f = (const QRgb *)from.scanLine( fy );
	const QRgb *s = (const QRgb *)from.scanLine( fy >= 38 && fy <= 72 ? 37 : fy );
	QRgb *t = (QRgb *)to.scanLine( y );
	for ( int x = 0; x < w; x++ )		/* the stripes repeat after 101 pixels */
	    t[x] = x < from.width() ? f[x] : s[219 + ( x - 219 ) % 101];
    }
    return to;
}

#endif
