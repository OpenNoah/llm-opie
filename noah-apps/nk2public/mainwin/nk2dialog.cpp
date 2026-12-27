/****************************************************************************
** $Id: qt/src/kernel/qdialog.cpp   2.3.10   edited 2005-01-24 $
**
** Implementation of NK2Dialog class
**
** The NK2 framework's copy of Qt 2.3.10's qdialog.cpp on the base of NK2Window.
** Vendor changes are marked "RE: vendor delta"; the documentation is left out.
**
** Created : 950502
**
** Copyright (C) 1992-2000 Trolltech AS.  All rights reserved.
**
** This file is part of the dialogs module of the Qt GUI Toolkit.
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

#include "nk2dialog.h"

#include "qpushbutton.h"
#include "qapplication.h"
#include "qobjectlist.h"
#include "qobjectdict.h"
#include "qwidgetlist.h"
#include "qlayout.h"
#include "qwhatsthis.h"

class NK2DialogPrivate : public Qt
{
public:

    NK2DialogPrivate()
	: mainDef(0), orientation(Horizontal),extension(0)
	{
    }

    QPushButton* mainDef;
    Orientation orientation;
    QWidget* extension;
    QSize size, min, max;
};

// RE: vendor delta: flags are NK2Window's.
NK2Dialog::NK2Dialog( QWidget *parent, const char *name, uint flags, bool modal, uint f )
    : NK2Window( parent, name, flags,
	       (modal ? (f|WType_Modal) : f) | WType_TopLevel | WStyle_Dialog )
{
    rescode = 0;
    did_move = FALSE;
    did_resize = FALSE;
    in_loop = FALSE;
    d = new NK2DialogPrivate;
}

NK2Dialog::~NK2Dialog()
{
    // Need to hide() here, as our (to-be) overridden hide()
    // will not be called in ~QWidget.
    hide();
    delete d;
}

void NK2Dialog::setDefault( QPushButton *pushButton )
{
    QObjectList *list = queryList( "QPushButton" );
#line 163 "../nk2public/src/nk2dialog.cpp"
    ASSERT(list);
    QObjectListIt it( *list );
    QPushButton *pb;
    bool hasMain = FALSE;
    while ( (pb = (QPushButton*)it.current()) ) {
	++it;
	if ( pb->topLevelWidget() != this )
	    continue;
	if ( pb == d->mainDef )
	    hasMain = TRUE;
	if ( pb != pushButton )
	    pb->setDefault( FALSE );
    }
    if (!pushButton && hasMain)
	d->mainDef->setDefault( TRUE );
    if (!hasMain)
	d->mainDef = pushButton;
    delete list;
}

void NK2Dialog::hideDefault()
{
    QObjectList *list = queryList( "QPushButton" );
    QObjectListIt it( *list );
    QPushButton *pb;
    while ( (pb = (QPushButton*)it.current()) ) {
	++it;
	pb->setDefault( FALSE );
    }
}

int NK2Dialog::exec()
{
    return exec( FALSE );
}

// RE: vendor delta: a choice of showMaximized().
int NK2Dialog::exec( bool maximized )
{
    if ( !testWFlags(WType_Modal) )
	qWarning( "NK2Dialog::exec: Calling this function for a modeless dialog "
		 "makes no sense" );
    setResult( 0 );
    if ( maximized )
	showMaximized();
    else
	show();
    if ( testWFlags(WType_Modal) && !in_loop ) {
	in_loop = TRUE;
	qApp->enter_loop();
    }
    return result();
}

void NK2Dialog::done( int r )
{
    hide();
    setResult( r );

    // We cannot use close() here, as close() calls closeEvent() calls
    // reject() calls close().  But we can at least keep the
    // mainWidget() and WDestructiveClose semantics. There should not
    // be much of a difference whether the users types Alt-F4 or
    // Escape. Without that, destructive-close dialogs were more or
    // less useless without subclassing.
    if ( qApp->mainWidget() == this )
	qApp->quit();

    if ( testWFlags(WDestructiveClose) )
	delete this;
}

void NK2Dialog::accept()
{
    done( Accepted );
}

void NK2Dialog::reject()
{
    done( Rejected );
}

/*****************************************************************************
  Event handlers
 *****************************************************************************/

void NK2Dialog::keyPressEvent( QKeyEvent *e )
{
    //   Calls reject() if Escape is pressed.  Simulates a button
    //   click for the default button if Enter is pressed.  Move focus
    //   for the arrow keys.  Ignore the rest.
    if ( e->state() == 0 || ( e->state() & Keypad && e->key() == Key_Enter ) ) {
	switch ( e->key() ) {
	case Key_Enter:
	case Key_Return: {
	    QObjectList *list = queryList( "QPushButton" );
	    QObjectListIt it( *list );
	    QPushButton *pb;
	    while ( (pb = (QPushButton*)it.current()) ) {
		if ( pb->isDefault() && pb->isVisible() ) {
		    // RE: vendor delta: does not click the button.
		    delete list;
		    return;
		}
		++it;
	    }
	    delete list;
	}
	break;
	case Key_Escape:
	    reject();
	    break;
	case Key_Up:
	case Key_Left:
	    if ( focusWidget() &&
		 ( focusWidget()->focusPolicy() == QWidget::StrongFocus ||
		   focusWidget()->focusPolicy() == QWidget::WheelFocus ) ) {
		e->ignore();
		break;
	    }
	    // call ours, since c++ blocks us from calling the one
	    // belonging to focusWidget().
	    focusNextPrevChild( FALSE );
	    break;
	case Key_Down:
	case Key_Right:
	    if ( focusWidget() &&
		 ( focusWidget()->focusPolicy() == QWidget::StrongFocus ||
		   focusWidget()->focusPolicy() == QWidget::WheelFocus ) ) {
		e->ignore();
		break;
	    }
	    focusNextPrevChild( TRUE );
	    break;
	default:
	    e->ignore();
	    return;
	}
    } else {
	e->ignore();
    }
}

void NK2Dialog::closeEvent( QCloseEvent *e )
{
    if ( isModal() && QWhatsThis::inWhatsThisMode() )
	QWhatsThis::leaveWhatsThisMode();
    e->accept();
    reject();
}

/*****************************************************************************
  Geometry management.
 *****************************************************************************/

void NK2Dialog::show()
{
    if ( testWState(WState_Visible) )
	return;
    if ( !did_resize )
	adjustSize();
    if ( !did_move ) {
	QWidget *w = parentWidget();
	QPoint p( 0, 0 );
	int extraw = 0, extrah = 0;
	QWidget * desk = QApplication::desktop();
	if ( w )
	    w = w->topLevelWidget();

	QWidgetList  *list = QApplication::topLevelWidgets();
	QWidgetListIt it( *list );
	while ( (extraw == 0 || extrah == 0) &&
		it.current() != 0 ) {
	    int w, h;
	    QWidget * current = it.current();
	    ++it;
	    w = current->geometry().x() - current->x();
	    h = current->geometry().y() - current->y();

	    extraw = QMAX( extraw, w );
	    extrah = QMAX( extrah, h );
	}
	delete list;
	
	// sanity check for decoration frames. With embedding, we
	// might get extraordinary values
	if ( extraw >= 10 || extrah >= 40 )
	    extraw = extrah = 0;
	
	if ( w ) {
	    // Use mapToGlobal rather than geometry() in case w might
	    // be embedded in another application
	    QPoint pp = w->mapToGlobal( QPoint(0,0) );
	    p = QPoint( pp.x() + w->width()/2,
			pp.y() + w->height()/ 2 );
	} else {
	    p = QPoint( desk->width()/2, desk->height()/2 );
	}

	p = QPoint( p.x()-width()/2 - extraw,
		    p.y()-height()/2 - extrah );

	if ( p.x() + extraw + width() > desk->width() )
	    p.setX( desk->width() - width() - extraw );
	if ( p.x() < 0 )
	    p.setX( 0 );

	if ( p.y() + extrah + height() > desk->height() )
	    p.setY( desk->height() - height() - extrah );
	if ( p.y() < 0 )
	    p.setY( 0 );

	move( p );
    }
    NK2Window::show();

}

void NK2Dialog::hide()
{
    // Reimplemented to exit a modal when the dialog is hidden.
    NK2Window::hide();
    if ( in_loop ) {
	in_loop = FALSE;
	qApp->exit_loop();
    }
}

/*****************************************************************************
  Detects any widget geometry changes done by the user.
 *****************************************************************************/

void NK2Dialog::move( int x, int y )
{
    did_move = TRUE;
    QWidget::move( x, y );
}

void NK2Dialog::move( const QPoint &p )
{
    did_move = TRUE;
    QWidget::move( p );
}

void NK2Dialog::resize( int w, int h )
{
    did_resize = TRUE;
    QWidget::resize( w, h );
}

void NK2Dialog::resize( const QSize &s )
{
    did_resize = TRUE;
    QWidget::resize( s );
}

void NK2Dialog::setGeometry( int x, int y, int w, int h )
{
    did_move   = TRUE;
    did_resize = TRUE;
    QWidget::setGeometry( x, y, w, h );
}

void NK2Dialog::setGeometry( const QRect &r )
{
    did_move   = TRUE;
    did_resize = TRUE;
    QWidget::setGeometry( r );
}

void NK2Dialog::setOrientation( Orientation orientation )
{
    d->orientation = orientation;
}

Qt::Orientation NK2Dialog::orientation() const
{
    return d->orientation;
}

void NK2Dialog::setExtension( QWidget* extension )
{
    delete d->extension;
    d->extension = extension;

    if ( !extension )
	return;

    if ( extension->parentWidget() != this )
	extension->reparent( this, QPoint(0,0) );
    else
	extension->hide();
}

QWidget* NK2Dialog::extension() const
{
    return d->extension;
}

void NK2Dialog::showExtension( bool showIt )
{
    if ( !d->extension )
	return;
    if ( !testWState(WState_Visible) )
	return;

    if ( showIt ) {
	if ( d->extension->isVisible() )
	    return;
	d->size = size();
	d->min = minimumSize();
	d->max = maximumSize();
	if ( layout() )
	    layout()->setEnabled( FALSE );
	QSize s( d->extension->sizeHint() );
	if ( d->orientation == Horizontal ) {
	    d->extension->setGeometry( width(), 0, s.width(), height() );
	    setFixedSize( width() + s.width(), height() );
	} else {
	    d->extension->setGeometry( 0, height(), width(), s.height() );
	    setFixedSize( width(), height() + s.height() );
	}
	d->extension->show();
    } else {
	if ( !d->extension->isVisible() )
	    return;
	d->extension->hide();
	setMinimumSize( d->min );
	setMaximumSize( d->max );
	resize( d->size );
	if ( layout() )
	    layout()->setEnabled( TRUE );
    }
}

QSize NK2Dialog::sizeHint() const
{
    QSize s = NK2Window::sizeHint();
    if ( d->extension )
	if ( d->orientation == Horizontal )
	    s = QSize( s.width(), QMAX( s.height(),d->extension->sizeHint().height() ) );
	else
	    s = QSize( QMAX( s.width(), d->extension->sizeHint().width() ), s.height() );

    extern Q_EXPORT QRect qt_maxWindowRect;
    QSize ds = qt_maxWindowRect.size();
    QSize extraSize( frameGeometry().width() - geometry().width(),
		     frameGeometry().height() - geometry().height() );
    extraSize = extraSize.boundedTo( QSize(10, 40) );
    ds.setWidth( ds.width() - extraSize.width() );
    ds.setHeight( ds.height() - extraSize.height() );
    if ( s.width() > ds.width() || s.height() > ds.height() ) {
	s = s.boundedTo( ds ).expandedTo( minimumSizeHint() );
    }

    return s;
}

QSize NK2Dialog::minimumSizeHint() const
{
    if ( d->extension )
	if (d->orientation == Horizontal )
	    return QSize( NK2Window::minimumSizeHint().width(),
			QMAX( NK2Window::minimumSizeHint().height(), d->extension->minimumSizeHint().height() ) );
	else
	    return QSize( QMAX( NK2Window::minimumSizeHint().width(), d->extension->minimumSizeHint().width() ),
			NK2Window::minimumSizeHint().height() );

    return NK2Window::minimumSizeHint();
}

bool NK2Dialog::isSizeGripEnabled() const
{
    return FALSE;
}

void NK2Dialog::setSizeGripEnabled(bool enabled)
{
    Q_UNUSED(enabled);
}

void NK2Dialog::resizeEvent( QResizeEvent * )
{
}

