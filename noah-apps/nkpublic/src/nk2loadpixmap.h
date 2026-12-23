#ifndef NK2LOADPIXMAP_H
#define NK2LOADPIXMAP_H

#include <qiconset.h>
#include <qpixmap.h>
#include <qstring.h>

// The picture file name itself, else name.png, else name.bmp in the NK2 pictures directory.
QPixmap nk2LoadPixmap( const QString &name );
// name (normal), name_clk (active) and name_gry (disabled).
QIconSet nk2LoadIconSet( const QString &name );

#endif // NK2LOADPIXMAP_H
