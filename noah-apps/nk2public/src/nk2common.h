#ifndef NK2COMMON_H
#define NK2COMMON_H

// Shared NK2 framework definitions. The vendor's header name is not known: these
// show up in each NK2 object that includes it (nk2messagebox, nk2searchfiledialog,
// nk2spinbox, nk2waitdialog, nk2playwnd).

#include <qstring.h>
#include <qpixmap.h>
#include <stdlib.h>

// The NK2 pictures directory; a file static in every object that includes this.
static QString NK2_PICS_PATH = QString( getenv( "OPIEDIR" ) ) + "/pics/np1000/nk2pub/";

// An NK2 picture by name (".png" added when missing).
inline QPixmap nk2Pixmap( const QString &name )
{
    QString file = name;
    QString suffix = file.right( 4 );
    if ( suffix != ".png" )
	file += QString( ".png" );
    return QPixmap( NK2_PICS_PATH + file );
}

#endif // NK2COMMON_H
