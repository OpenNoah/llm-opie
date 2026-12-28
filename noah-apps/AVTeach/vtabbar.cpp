/****************************************************************************
** $Id: qt/src/widgets/qtabbar.cpp   2.3.10   edited 2005-01-24 $
**
** Implementation of VTab and VTabBar classes
** RE: the vendor's copy of QTab and QTabBar with the tabs one below the other
**
** Copyright (C) 1992-2000 Trolltech AS.  All rights reserved.
**
** This file is part of the widgets module of the Qt GUI Toolkit.
**
** This file may be distributed under the terms of the Q Public License
** as defined by Trolltech AS of Norway and appearing in the file
** LICENSE.QPL included in the packaging of this file.
**
** This file may be distributed and/or modified under the terms of the
** GNU General Public License version 2 as published by the Free Software
** Foundation and appearing in the file LICENSE.GPL included in the
** packaging of this file.
**
** Licensees holding valid Qt Enterprise Edition or Qt Professional Edition
** licenses may use this file in accordance with the Qt Commercial License
** Agreement provided with the Software.
**
** This file is provided AS IS with NO WARRANTY OF ANY KIND, INCLUDING THE
** WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
**
** See http://www.trolltech.com/pricing.html or email sales@trolltech.com for
**   information about Qt Commercial License Agreements.
** See http://www.trolltech.com/qpl/ for QPL licensing information.
** See http://www.trolltech.com/gpl/ for GPL licensing information.
**
** Contact info@trolltech.com if any conditions of this licensing are
** not clear to you.
**
**********************************************************************/

#include "vtabbar.h"
#ifndef QT_NO_TABBAR
#include "qaccel.h"
#include "qbitmap.h"
#include "qtoolbutton.h"
#include "qapplication.h"

#include <ctype.h>
#include <fcntl.h>                // not needed


// NOT REVISED
VTab::~VTab()
{
    delete iconset;
}


struct VTabPrivate {
    int id;
    int focus;
#ifndef QT_NO_ACCEL
    QAccel * a;
#endif
    VTabBar::Shape s;
#ifndef QT_NO_TOOLBUTTON
    QToolButton* rightB;
    QToolButton* leftB;
#endif
    bool  scrolls;
};


VTabBar::VTabBar( QWidget * parent, const char *name )
    : QWidget( parent, name, WRepaintNoErase | WResizeNoErase  )
{
    d = new VTabPrivate;
    d->id = 0;
    d->focus = 0;
#ifndef QT_NO_ACCEL
    d->a = new QAccel( this, "tab accelerators" );
#endif
    d->s = RoundedAbove;
    d->scrolls = FALSE;
#ifndef QT_NO_TOOLBUTTON
    d->leftB = new QToolButton( UpArrow, this );
    connect( d->leftB, SIGNAL( clicked() ), this, SLOT( scrollTabs() ) );
    d->leftB->hide();
    d->rightB = new QToolButton( DownArrow, this );
    connect( d->rightB, SIGNAL( clicked() ), this, SLOT( scrollTabs() ) );
    d->rightB->hide();
#endif
    l = new QList<VTab>;
    lstatic = new QList<VTab>;
    lstatic->setAutoDelete( TRUE );
    setFocusPolicy( TabFocus );
    setSizePolicy( QSizePolicy( QSizePolicy::Preferred, QSizePolicy::Fixed ) );

#ifndef QT_NO_ACCEL
    connect( d->a, SIGNAL(activated(int)), this, SLOT(setCurrentTab(int)) );
#endif
    rowHeight = 30;
}


VTabBar::~VTabBar()
{
    delete d;
    d = 0;
    delete l;
    l = 0;
    delete lstatic;
    lstatic = 0;
}


int VTabBar::addTab( VTab * newTab )
{
    return insertTab( newTab );
}


int VTabBar::insertTab( VTab * newTab, int index )
{
    newTab->id = d->id++;
    l->insert( 0, newTab );
    if ( index < 0 || index > int(lstatic->count()) )
	lstatic->append( newTab );
    else
	lstatic->insert( index, newTab );

    layoutTabs();
    updateArrowButtons();
    makeVisible( tab( currentTab() ) );

#ifndef QT_NO_ACCEL
    int p = QAccel::shortcutKey( newTab->label );
    if ( p )
	d->a->insertItem( p, newTab->id );
#endif

    return newTab->id;
}


void VTabBar::removeTab( VTab * t )
{
    //#### accelerator labels??
    l->remove( t );
    lstatic->remove( t );
    layoutTabs();
    updateArrowButtons();
    makeVisible( tab( currentTab() ) );
    update();
}


void VTabBar::setTabEnabled( int id, bool enabled )
{
    VTab * t;
    for( t = l->first(); t; t = l->next() ) {
	if ( t && t->id == id ) {
	    if ( t->enabled != enabled ) {
		t->enabled = enabled;
#ifndef QT_NO_ACCEL
		d->a->setItemEnabled( t->id, enabled );
#endif
		QRect r( t->r );
		if ( !enabled && id == currentTab() ) {
		    QPoint p1( t->r.center() ), p2;
		    int m = 2147483647;
		    int distance;
		    // look for the closest enabled tab - measure the
		    // distance between the centers of the two tabs
		    for( VTab * n = l->first(); n; n = l->next() ) {
			if ( n->enabled ) {
			    p2 = n->r.center();
			    distance = (p2.x() - p1.x())*(p2.x() - p1.x()) +
				       (p2.y() - p1.y())*(p2.y() - p1.y());
			    if ( distance < m ) {
				t = n;
				m = distance;
			    }
			}
		    }
		    if ( t->enabled ) {
			r = r.unite( t->r );
			l->append( l->take( l->findRef( t ) ) );
			emit selected( t->id );
		    }
		}
		updateMask();
		repaint( r );
	    }
	    return;
	}
    }
}


bool VTabBar::isTabEnabled( int id ) const
{
    VTab * t;
    for( t = l->first(); t; t = l->next() ) {
	if ( t && t->id == id )
	    return t->enabled;
    }
    return FALSE;
}



QSize VTabBar::sizeHint() const
{
    VTab * t = l->first();
    if ( t ) {
	QRect r( t->r );
	while ( (t = l->next()) != 0 )
	    r = r.unite( t->r );
	return r.size().expandedTo( QApplication::globalStrut() );
    } else {
	return QSize( 0, 0 ).expandedTo( QApplication::globalStrut() );
    }
}

QSize VTabBar::minimumSizeHint() const
{
    return QSize(
#ifndef QT_NO_TOOLBUTTON
	d->rightB->sizeHint().width() * 2 +
#endif
	75, sizeHint().height() );
}

QSizePolicy VTabBar::sizePolicy() const
{
    //### removeme 3.0
    return QWidget::sizePolicy();
}


void VTabBar::paint( QPainter * p, VTab * t, bool selected )
{
    drawTab( p, this, t, selected );

    QRect r( t->r );
    p->setFont( font() );

    int iw = 0;
    int ih = 0;
    if ( t->iconset != 0 ) {
	iw = t->iconset->pixmap( QIconSet::Small, QIconSet::Normal ).width();
	ih = t->iconset->pixmap( QIconSet::Small, QIconSet::Normal ).height();
	if (!t->label.isEmpty())
	   iw +=2; 
    }
    int w = iw + p->fontMetrics().width( t->label ) + 4 + style().pixelMetric(QStyle::TabHMargin);
    int h = QMAX(p->fontMetrics().height() + 4, ih );
    paintLabel( p, QRect( r.left() + (r.width()-w)/2,
			  r.top() + (r.height()-h)/2,
			  w, h ), t, t->id == keyboardFocusTab() );
}

void VTabBar::paintLabel( QPainter* p, const QRect& br,
			  VTab* t, bool has_focus ) const
{

    QRect r = br;
    if ( t->iconset) {
	// the tab has an iconset, draw it in the right mode
	QIconSet::Mode mode = (t->enabled && isEnabled())
	    ? QIconSet::Normal : QIconSet::Disabled;
	if ( mode == QIconSet::Normal && has_focus )
	    mode = QIconSet::Active;
	QPixmap pixmap = t->iconset->pixmap( QIconSet::Small, mode );
	int pixw = pixmap.width();
	int pixh = pixmap.height();
	r.setLeft( r.left() + pixw + 2 );
	p->drawPixmap( br.left()+2, br.center().y()-pixh/2, pixmap );
    }

    QRect tr = r;
    if ( t->id == currentTab() )
 	tr.setBottom( tr.bottom() - style().defaultFrameWidth() );
    
    if ( t->enabled && isEnabled()  ) {
#if defined(_WS_WIN32_)
	if ( colorGroup().brush( QColorGroup::Button ) == colorGroup().brush( QColorGroup::Background ) )
	    p->setPen( colorGroup().buttonText() );
	else
	    p->setPen( colorGroup().foreground() );
#else
	p->setPen( colorGroup().foreground() );
#endif
	p->drawText( tr, AlignCenter | ShowPrefix, t->label );
    } else if ( style() == MotifStyle ) {
	p->setPen( palette().disabled().foreground() );
	p->drawText( tr, AlignCenter | ShowPrefix, t->label );
    } else { // Windows style, disabled
	p->setPen( colorGroup().light() );
	QRect wr = tr;
	wr.moveBy( 1, 1 );
	p->drawText( wr, AlignCenter | ShowPrefix, t->label );
	p->setPen( palette().disabled().foreground() );
	p->drawText( tr, AlignCenter | ShowPrefix, t->label );
    }

    if ( !has_focus )
	return;

    if ( style() == WindowsStyle )
	p->drawWinFocusRect( br, backgroundColor() );
    else // shouldn't this be black, irrespective of everything?
	p->drawRect( br );
}


void  VTabBar::updateMask()
{
    if ( !autoMask() )
	return;
    QBitmap bm( size() );
    bm.fill( color0 );

    QPainter p;
    p.begin( &bm, this );
    p.setBrush(color1);
    p.setPen(color1);

    VTab * t;
    t = l->first();
    do {
	VTab * n = l->next();
	if ( t )
	    drawTabMask( &p, this, t, n == 0 );
	t = n;
    } while ( t != 0 );


    p.end();
    setMask( bm );
}

void VTabBar::paintEvent( QPaintEvent * e )
{
    QPainter p( this );

    if ( backgroundMode() == X11ParentRelative ) {
	erase();
    } else {
	if ( !testWState(WState_GlobalBrushOrigin) ) 
	    p.setBrushOrigin( rect().bottomLeft() );
	p.fillRect( 0, 0, width(), height(),
		    QBrush( colorGroup().brush( QColorGroup::Background ) ));
    }

    VTab * t;
    t = l->first();
    do {
	VTab * n = l->next();
	if ( t && t->r.intersects( e->rect() ) )
	    paint( &p, t, n == 0 );
	t = n;
    } while ( t != 0 );

    if ( d->scrolls && lstatic->first()->r.left() < 0 ) {
	QPointArray a;
	int h = height();
	if ( d->s == RoundedAbove ) {
	    p.fillRect( 0, 3, 4, h-5,
			QBrush( colorGroup().brush( QColorGroup::Background ) ));
	    a.setPoints( 5,  0,2,  3,h/4, 0,h/2, 3,3*h/4, 0,h );
	} else if ( d->s == RoundedBelow ) {
	    p.fillRect( 0, 2, 4, h-5,
			QBrush( colorGroup().brush( QColorGroup::Background ) ));
	    a.setPoints( 5,  0,0,  3,h/4, 0,h/2, 3,3*h/4, 0,h-3 );
	}

	if ( !a.isEmpty() ) {
	    p.setPen( colorGroup().light() );
	    p.drawPolyline( a );
	    a.translate( 1, 0 );
	    p.setPen( colorGroup().midlight() );
	    p.drawPolyline( a );
	}
    }
}


VTab * VTabBar::selectTab( const QPoint & p ) const
{
    VTab * selected = 0;
    bool moreThanOne = FALSE;

    QListIterator<VTab> i( *l );
    while( i.current() ) {
	VTab * t = i.current();
	++i;

	if ( t && t->r.contains( p ) ) {
	    if ( selected )
		moreThanOne = TRUE;
	    else
		selected = t;
	}
    }

    return moreThanOne ? 0 : selected;
}


void VTabBar::mousePressEvent( QMouseEvent * e )
{
    if ( e->button() != LeftButton )
	return;
    VTab * t = selectTab( e->pos() );
    if ( t != 0 && t == selectTab( e->pos() ) && t->enabled ) {
	setCurrentTab( t );
    }
}


void VTabBar::mouseReleaseEvent( QMouseEvent * )
{
}


void VTabBar::show()
{
    //  ensures that one tab is selected.
    VTab * t = l->last();
    QWidget::show();

    if ( t )
	emit selected( t->id );
}

int VTabBar::currentTab() const
{
    const VTab * t = l->getLast();

    return t ? t->id : -1;
}


void VTabBar::setCurrentTab( int id )
{
    setCurrentTab( tab( id ) );
}


void VTabBar::setCurrentTab( VTab * tab )
{
    if ( tab && l ) {
	if ( l->last() == tab )
	    return;

	QRect r = l->last()->r;
	if ( l->findRef( tab ) >= 0 )
	    l->append( l->take() );

	d->focus = tab->id;
	updateMask();
	if ( tab->r.intersects( r ) ) {
	    repaint( r.unite( tab->r ) );
	} else {
	    repaint( r );
	    repaint( tab->r );
	}
	makeVisible( tab );
	emit selected( tab->id );
    }
}

int VTabBar::keyboardFocusTab() const
{
    return hasFocus() ? d->focus : -1;
}


void VTabBar::keyPressEvent( QKeyEvent * e )
{
    //   The right and left arrow keys move a selector, the spacebar
    //   makes the tab with the selector active.  All other keys are
    //   ignored.

    int old = d->focus;

    if ( e->key() == Key_Left ) {
	// left - skip past any disabled ones
	VTab *t = 0;
	if ( d->focus > 0 ) {
	    t = lstatic->last();
	    while ( t && t->id != d->focus )
		t = lstatic->prev();
	    do {
		t = lstatic->prev();
	    } while ( t && !t->enabled);
	    if (t)
		d->focus = t->id;
	}
	if ( d->focus < 0 )
	    d->focus = old;
    } else if ( e->key() == Key_Right 
	      ) {
	VTab * t = lstatic->first();
	while ( t && t->id != d->focus )
	    t = lstatic->next();
	do {
	    t = lstatic->next();
	} while ( t && !t->enabled);
	if (t)
	    d->focus = t->id;
	if ( d->focus >= d->id )
	    d->focus = old;
    } else {
	// other keys - ignore
	e->ignore();
	return;
    }

    // if the focus moved, repaint and signal
    if ( old != d->focus ) {
	setCurrentTab( d->focus );
    }
}


VTab * VTabBar::tab( int id )
{
    VTab * t;
    for( t = l->first(); t; t = l->next() )
	if ( t && t->id == id )
	    return t;
    return 0;
}


int VTabBar::count() const
{
    return l->count();
}


QList<VTab> * VTabBar::tabList()
{
    return l;
}


VTabBar::Shape VTabBar::shape() const
{
    return d ? d->s : RoundedAbove;
}


void VTabBar::setShape( Shape s )
{
    if ( !d || d->s == s )
	return;
    //######### must recalculate heights
    d->s = s;
    updateMask();
    update();
}



void VTabBar::layoutTabs()
{
    if ( lstatic->isEmpty() )
	return;
    int y = lstatic->count() * rowHeight > height() ? 16 : 0;
    for ( VTab *t = lstatic->first(); t; t = lstatic->next() ) {
	t->r.setRect( 0, y, width(), rowHeight );
	y += rowHeight;
    }
}

/* In place of the style's */
void VTabBar::drawTab( QPainter *p, const VTabBar *tabBar, VTab *t, bool selected )
{
    if ( selected )
	p->setBrush( tabBar->colorGroup().base() );
    else
	p->setBrush( tabBar->colorGroup().background() );
    p->setPen( tabBar->colorGroup().foreground() );
    p->drawRect( t->rect() );
    p->setBrush( NoBrush );
}

void VTabBar::drawTabMask( QPainter *p, const VTabBar *, VTab *t, bool )
{
    p->drawRect( t->r );
}

void VTabBar::styleChange( QStyle& old )
{
	layoutTabs();
	QWidget::styleChange( old );
}

void VTabBar::focusInEvent( QFocusEvent * )
{
    VTab *t = l->first();
    for ( ; t; t = l->next() ) {
	if ( t->id == d->focus ) {
	    QPainter p;
	    p.begin( this );
	    QRect r = t->r;
	    p.setFont( font() );

	    int iw = 0;
	    int ih = 0;
	    if ( t->iconset != 0 ) {
		iw = t->iconset->pixmap( QIconSet::Small, QIconSet::Normal ).width();
		ih = t->iconset->pixmap( QIconSet::Small, QIconSet::Normal ).height();
		if (!t->label.isEmpty())
		    iw +=2; 
	    }
	    int w = iw + p.fontMetrics().width( t->label ) + 4 + style().pixelMetric(QStyle::TabHMargin);
	    int h = QMAX(p.fontMetrics().height() + 4, ih );
	    paintLabel( &p, QRect( r.left() + ( r.width() -w ) /2,
				   r.top() + ( r.height()-h ) / 2,
				   w, h ), t, TRUE );
	    p.end();
	}
    }
}

void VTabBar::focusOutEvent( QFocusEvent * )
{
    VTab *t = l->first();
    for ( ; t; t = l->next() ) {
	if ( t->id == d->focus ) {
	    QPainter p;
	    p.begin( this );
	    p.setBrushOrigin( rect().bottomLeft() );
	    QRect r = t->r;
	    p.setFont( font() );

	    int iw = 0;
	    int ih = 0;
	    if ( t->iconset != 0 ) {
		iw = t->iconset->pixmap( QIconSet::Small, QIconSet::Normal ).width();
		ih = t->iconset->pixmap( QIconSet::Small, QIconSet::Normal ).height();
		if (!t->label.isEmpty())
		    iw +=2; 
	    }
	    int w = iw + p.fontMetrics().width( t->label ) + 4 + style().pixelMetric(QStyle::TabHMargin);
	    int h = QMAX(p.fontMetrics().height() + 4, ih );
	    p.fillRect( QRect( r.left() + ( r.width() -w ) / 2 - 1,
				   r.top() + ( r.height()-h ) / 2 - 1,
			       w + 2, h + 2 ), colorGroup().brush(QColorGroup::Background ) );
	    drawTab( &p, this, t, TRUE );
	    paintLabel( &p, QRect( r.left() + ( r.width() -w ) /2,
				   r.top() + ( r.height()-h ) / 2,
				   w, h ), t, FALSE );
	    p.end();
	}
    }
}

void VTabBar::resizeEvent( QResizeEvent * )
{
#ifndef QT_NO_TOOLBUTTON
    const int arrowHeight = 16;
    d->rightB->setGeometry( 0, height() - arrowHeight, width(), arrowHeight );
    d->leftB->setGeometry( 0, 0, width(), arrowHeight );
#endif
    layoutTabs();
    updateArrowButtons();
    makeVisible( tab( currentTab() ));
}

void VTabBar::scrollTabs()
{
#ifndef QT_NO_TOOLBUTTON
    int rows = height();
    if ( d->scrolls )
	rows = height() - 32;
    rows /= rowHeight;
    int id = currentTab();
    if ( sender() == d->leftB )
	id -= rows;
    else if ( sender() == d->rightB )
	id += rows;
    if ( id < 0 )
	id = 0;
    if ( id >= lstatic->count() )
	id = lstatic->count() - 1;
    setCurrentTab( id );
#endif
}

void VTabBar::makeVisible( VTab* tab  )
{
#ifndef QT_NO_TOOLBUTTON
    if ( !tab )
	return;
    int top = 0;
    int bottom = height();
    if ( d->scrolls ) {
	top = 16;
	bottom = height() - 16;
    }
    int offset = 0;
    if ( tab->r.top() < top )
	offset = top - tab->r.top();
    else if ( tab->r.top() > bottom - rowHeight || tab->r.bottom() > bottom )
	offset = bottom - rowHeight - tab->r.top();
    for ( VTab* t = lstatic->first(); t; t = lstatic->next() )
	t->r.moveBy( 0, offset );
    d->leftB->setEnabled( offset != 0 );
    d->rightB->setEnabled( lstatic->last()->r.bottom() >= d->leftB->y() );
    update();
#endif
}

void VTabBar::updateArrowButtons()
{
#ifndef QT_NO_TOOLBUTTON
    bool b = lstatic->last() && ( lstatic->last()->r.bottom() > height() );
    d->scrolls = b;
    if ( d->scrolls ) {
	d->leftB->setEnabled( FALSE );
	d->rightB->setEnabled( TRUE );
	d->leftB->show();
	d->rightB->show();
    } else {
	d->leftB->hide();
	d->rightB->hide();
    }
#endif
}
#endif
