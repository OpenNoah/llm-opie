/*
 * NMFileTypeIconSet -- see nmfiletypeiconset.h.
 *
 * Structure and call sequence from the vendor disassembly (icon: Config("qpe", File),
 * group FileTypeIcon, QGCache::find_string, readEntryDirect, QPixmap(path,0,0), insert).
 * RE: the empty-name test is approximated from the vendor's QStringData checks.
 */
#include "nmfiletypeiconset.h"

#include <qpe/config.h>
#include <qpe/qpeapplication.h>

NMFileTypeIconSet * NMFileTypeIconSet::iconSet = 0;

NMFileTypeIconSet::NMFileTypeIconSet()
    : QCache<QPixmap>( 100, 17 )
{
    setAutoDelete( TRUE );
}

NMFileTypeIconSet::~NMFileTypeIconSet()
{
}

NMFileTypeIconSet * NMFileTypeIconSet::Instance()
{
    if ( iconSet == 0 )
        iconSet = new NMFileTypeIconSet();
    return iconSet;
}

QPixmap NMFileTypeIconSet::icon( QString name )
{
    Config cfg( QString( "qpe" ), Config::File );
    cfg.setGroup( QString( "FileTypeIcon" ) );

    if ( name.isNull() || name.isEmpty() )       // RE: vendor checks QStringData fields
        name = "UNKNOWN";

    QPixmap * pm = (QPixmap *) find_string( name, TRUE );
    if ( pm == 0 ) {
        QString fallback = QString( "pics/np1000/filetype/%1.png" ).arg( name.lower(), 0 );
        QString rel = cfg.readEntryDirect( name.upper(), fallback );
        QString path = QPEApplication::qpeDir();
        path += rel;
        pm = new QPixmap( path, 0, QPixmap::Auto );

        if ( pm->isNull() ) {
            // RE: the vendor replaces the object here without deleting the first one.
            QString relU = cfg.readEntryDirect( QString( "UNKNOWN" ),
                                                QString( "pics/np1000/filetype/unknown.png" ) );
            QString pathU = QPEApplication::qpeDir();
            pathU += relU;
            pm = new QPixmap( pathU, 0, QPixmap::Auto );
        }
        insert_string( name, pm, 1, 0 );
    }
    return QPixmap( *pm );
}
