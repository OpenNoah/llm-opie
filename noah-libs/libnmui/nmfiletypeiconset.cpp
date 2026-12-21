/*
 * NMFileTypeIconSet -- see nmfiletypeiconset.h. Copied from rmanager's reconstruction
 * (noah-apps/rmanager, notes 15): the library's six functions have the same sizes.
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
    : m_cache( 100, 17 )
{
    m_cache.setAutoDelete( TRUE );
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
    // vendor 0x43c7a4: li a2,1 -- Config::User (~/Settings/qpe.conf); ours
    // had Config::File, a cwd-relative file (fixed 2026-12-18).
    Config cfg( QString( "qpe" ), Config::User );
    cfg.setGroup( QString( "FileTypeIcon" ) );

    if ( name.isNull() || name.isEmpty() )       // RE: vendor checks QStringData fields
        name = "UNKNOWN";

    QPixmap * pm = m_cache.find( name );
    if ( pm == 0 ) {
        // Each path is one expression in the vendor (temporaries only).
        pm = new QPixmap( QPEApplication::qpeDir()
                          + cfg.readEntryDirect( name.upper(),
                                QString( "pics/np1000/filetype/%1.png" ).arg( name.lower(), 0 ) ),
                          0, QPixmap::Auto );
        if ( pm->isNull() ) {
            // RE: the vendor replaces the object here without deleting the first one.
            pm = new QPixmap( QPEApplication::qpeDir()
                              + cfg.readEntryDirect( QString( "UNKNOWN" ),
                                    QString( "pics/np1000/filetype/unknown.png" ) ),
                              0, QPixmap::Auto );
        }
        m_cache.insert( name, pm, 1, 0 );
    }
    return QPixmap( *pm );
}
