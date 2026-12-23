/*
 * RCBButton -- see rcbbutton.h.
 */
#include "rcbbutton.h"

#include <qpainter.h>
#include <qpen.h>
#include <qregion.h>
#include <qcolor.h>

RCBButton::RCBButton( QWidget *parent, const char *name )
    : QPushButton( parent, name )
{
    setFocusPolicy( StrongFocus );
    setAutoDefault( FALSE );
}

void RCBButton::setGeometry( int x, int y, int w, int h )
{
    QPushButton::setGeometry( x, y, w, h );
    if ( w > 6 && h > 6 ) {
        // Cut the four corners: a rectangle minus the stair-step pixels of each corner.
        QRegion region( 0, 0, w, h );
        region -= QRegion( 0, 0, 3, 1 );
        region -= QRegion( 0, 1, 2, 1 );
        region -= QRegion( 0, 2, 1, 1 );
        int bottom = h - 1;
        int bottom2 = h - 2;
        int bottom3 = h - 3;
        region -= QRegion( 0, bottom, 3, 1 );
        region -= QRegion( 0, bottom2, 2, 1 );
        region -= QRegion( 0, bottom3, 1, 1 );
        region -= QRegion( w - 3, 0, 3, 1 );
        region -= QRegion( w - 2, 1, 2, 1 );
        region -= QRegion( w - 1, 2, 1, 1 );
        region -= QRegion( w - 3, bottom, 3, 1 );
        region -= QRegion( w - 2, bottom2, 2, 1 );
        region -= QRegion( w - 1, bottom3, 1, 1 );
        setMask( region );
    }
}

// Not identical: the vendor keeps j, a and b in registers of their own, gcc derives them here
// from i, wm and hm; same coordinates.
void RCBButton::drawButton( QPainter *p )
{
    // Audit 2026-12-15 (libnm, RCBButton lead -- now verified): the vendor's
    // first call is QPushButton::drawButton (GOT -30840 = _ZN11QPushButton10
    // drawButtonEP8QPainter, 0x2befc), not QButton::drawButton. QButton:: skips
    // QPushButton's drawButton (the bevelled/default-button rendering).
    QPushButton::drawButton( p );

    QPen old = p->pen();
    int n;
    if ( isDown() || hasFocus() || isDefault() ) {
        p->setPen( QPen( colorGroup().color( QColorGroup::Shadow ), 1, SolidLine ) );
        n = 3;
    } else {
        p->setPen( QPen( colorGroup().color( QColorGroup::Light ), 1, SolidLine ) );
        n = 1;
    }

    int i = 0;
    int j = 3;
    int wm = rect().right() - rect().left();
    int hm = rect().bottom() - rect().top();
    int a = wm - 3;
    int b = hm - 3;
    for (;;) {
        p->moveTo( j, i );
        p->lineTo( a, i );
        p->lineTo( wm, j );
        p->lineTo( wm, b );
        p->lineTo( a, hm );
        p->lineTo( j, hm );
        p->lineTo( i, b );
        p->lineTo( i, j );
        p->lineTo( j, i );
        i++;
        wm--;
        hm--;
        if ( n <= i )
            break;
        p->drawLine( i, j, j, i );
        p->drawLine( i, b, j, hm );
        p->drawLine( a, i, wm, j );
        p->drawLine( a, hm, wm, b );
        j++;
        a--;
        b--;
    }
    p->setPen( old );
}
