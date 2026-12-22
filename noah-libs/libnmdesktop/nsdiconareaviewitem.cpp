/*
 * libnmdesktop -- NSDIconAreaViewItem, see nsdiconareaviewitem.h. Reconstructed from the
 * vendor plugin (notes 42).
 */
#include "nsdiconareaviewitem.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern bool bGDOpenApp;     // nsdanimateview.cpp

#define ICON_W 60
#define ICON_H 66


int NSDIconAreaViewItem::appType()
{
    if ( pApp->orgType().lower().compare( "subdirectory" ) == 0 )
        return 1;
    else if ( pApp->orgType().lower().compare( "extendapp" ) == 0 )
        return 2;
    else if ( pApp->orgType().lower().compare( "gameapp" ) == 0 )
        return 3;
    return 0;
}

NSDIconAreaViewItem::~NSDIconAreaViewItem()
{
}

void NSDIconAreaViewItem::execute()
{
    if ( appType() != 1 ) {
        bGDOpenApp = true;
        pApp->execute();
    }
}

QString NSDIconAreaViewItem::subDir()
{
    QString s;
    s = pApp->exec();
    return s;
}

// Copies img into bgImg at (x, y), alpha included (bgImg is a transparent page image).
void NSDIconAreaViewItem::drawImageInTransparentBg( const QImage &img, QImage &bgImg,
                                                    int x, int y )
{
    if ( img.isNull() || bgImg.isNull() ) {
        puts( "error: (img.isNull())||(BgImg.isNull())" );
        return;
    }
    int w = img.width();
    int h = img.height();
    int bh = bgImg.height();
    int bw = bgImg.width();
    if ( w <= bw && h <= bh && x <= bw - w && y <= bh - h ) {
        int bpl = bw * 4;
        uchar *dst = bgImg.bits() + ( x + bw * y ) * 4;
        uchar *src = img.bits();
        for ( int i = 0; i < h; i++ )
            memcpy( dst + bpl * i, src + w * 4 * i, w * 4 );
    }
}

NSDIconAreaViewItem::NSDIconAreaViewItem( const AppLnk *app )
    : pApp( app )
{
    if ( !pApp )
        return;
    img.create( ICON_W, ICON_H, 32, 0, QImage::IgnoreEndian );
    if ( img.load( QString( getenv( "OPIEDIR" ) ) + "/pics/" + pApp->icon() + ".png" ) ) {
        if ( img.width() != ICON_W || img.height() != ICON_H )
            img = img.smoothScale( ICON_W, ICON_H );
    } else {
        printf( "error: Not found file '%s'\n", pApp->icon().latin1() );
    }
    img.setAlphaBuffer( TRUE );
}
