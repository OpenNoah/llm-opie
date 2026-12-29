/****************************************************************************
** $Id: qt/src/widgets/qscrollbar.cpp   2.3.10   edited 2005-01-24 $
**
** Implementation of MyCDQScrollBar class
**
** Created : 940427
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

#include "mycdqscrollbar.h"
#ifndef QT_NO_SCROLLBAR
#include "qpainter.h"
#include "qbitmap.h"
#include "qapplication.h"
#include "qtimer.h"
#include <limits.h>
#include <stdio.h>

// REVISED: warwick
/*!
  \class MyCDQScrollBar qscrollbar.h

  \brief The MyCDQScrollBar widget provides a vertical or horizontal scroll bar.

  \ingroup basic

  A scroll bar allows the user to control a value within a
  program-definable range, and to give the user visible indication of
  the current value of a \link QRangeControl range control \endlink.

  Scroll bars include four separate controls:
  <ul>
   <li> The \e line-up and \e line-down controls are little button with
    which the user can move one line up or down.  The meaning of "line"
    is configurable.  In editors and list boxes it means one line of text,
    while an image viewer it might mean 20 pixels.
   <li> The \e slider is the handle that indicates the current value
    of the scroll bar, and which the user can drag to change the value.
    This part of the scroll bar is sometimes called the "thumb".
   <li> The \a page-up/down control is the area on which the slider
    slides (the scroll bar's background).  Clicking here moves the scroll
    bar towards the click.  The meaning of page is also configurable
    - in editors and list boxes it means as many lines as there is space
    for in the widget.
  </ul>

  MyCDQScrollBar has not much of an API of its own; it mostly relies on
  QRangeControl.  The most useful functions are setValue() to set the
  scroll bar directly to some value; addPage(), addLine(), subtractPage()
  and subtractLine() to simulate the effects of clicking (useful for
  accelerator keys; setSteps() to define the values of pageStep() and
  lineStep(); and setRange() to set the minValue()
  and maxValue() of the scroll bar.  MyCDQScrollBar has a convenience
  constructor with which you can set most of these properties.

  Some GUI styles, for example the provided Windows and Motif styles,
  also use the pageStep() value to calculate the size of the slider.

  In addition to the access functions from QRangeControl, MyCDQScrollBar
  has a comprehensive set of signals:
  <ul>
  <li> valueChanged() - emitted when the scroll bar's value has changed.
	  The tracking() determines whether this signal is emitted
	    \e during interaction.
  <li> sliderPressed() - emitted when the user starts to drag the
	  slider
  <li> sliderMoved() - emitted when the user drags the slider
  <li> sliderReleased() - emitted when the user releases the slider
  <li> nextLine() - emitted when the scroll bar has moved one line
	  down/rightwards.  Line is defined in QRangeControl.
  <li> prevLine() - emitted when the scroll bar has moved one line
	  up/leftwards.
  <li> nextPage() - emitted when the scroll bar has moved one page
	  down/rightwards.
  <li> prevPage() - emitted when the scroll bar has moved one page
      up/leftwards.
  </ul>

  MyCDQScrollBar only offers integer ranges.  Note that while MyCDQScrollBar
  handles very large numbers, scroll bars on today's screens cannot
  usefully control ranges above about 100,000 pixels.  Beyond that,
  it becomes difficult for the user to control the
  scroll bar using either keyboard or mouse.

  A scroll bar can be controlled by the keyboard, but it has a
  default focusPolicy() of \c NoFocus. Use setFocusPolicy() to
  enable keyboard focus. See keyPressEvent() for a list of
  key bindings.

  If you need to add scrollbars to an interface, consider using the
  QScrollView class which encapsulates the common uses for scrollbars.

  <img src=qscrbar-m.png> <img src=qscrbar-w.png>

  \sa QSlider QSpinBox QScrollView
  <a href="guibooks.html#fowler">GUI Design Handbook: Scroll Bar</a>
*/


/*!
  \fn void MyCDQScrollBar::valueChanged( int value )
  This signal is emitted when the scroll bar value has changed, with the
  new scroll bar value as an argument.
*/

/*!
  \fn void MyCDQScrollBar::sliderPressed()
  This signal is emitted when the user presses the slider with the mouse.
*/

/*!
  \fn void MyCDQScrollBar::sliderMoved( int value )

  This signal is emitted when the slider is moved by the user, with
  the new scroll bar value as an argument.

  This signal is emitted even when tracking is turned off.

  \sa tracking() valueChanged() nextLine() prevLine() nextPage() prevPage()
*/

/*!
  \fn void MyCDQScrollBar::sliderReleased()
  This signal is emitted when the user releases the slider with the mouse.
*/

/*!
  \fn void MyCDQScrollBar::nextLine()
  This signal is emitted when the scroll bar scrolls one line down/right.
*/

/*!
  \fn void MyCDQScrollBar::prevLine()
  This signal is emitted when the scroll bar scrolls one line up/left.
*/

/*!
  \fn void MyCDQScrollBar::nextPage()
  This signal is emitted when the scroll bar scrolls one page down/right.
*/

/*!
  \fn void MyCDQScrollBar::prevPage()
  This signal is emitted when the scroll bar scrolls one page up/left.
*/



static const int thresholdTime = 500;
static const int repeatTime	= 50;

#define HORIZONTAL	(orientation() == Horizontal)
#define VERTICAL	!HORIZONTAL
#define MOTIF_BORDER	2
#define SLIDER_MIN	9


/* The vendor's bar is drawn with four pictures from the skin directory: the two ends, the
   middle and the slider. */
QString scrollbarpixmap[2][4] = {
    { "scrollbar_up", "scrollbar_down", "scrollbar_vm", "scrollbar_vslik" },
    { "scrollbar_left", "scrollbar_right", "scrollbar_hm", "scrollbar_hslik" }
};

// RE: not called.
MyCDQScrollBar::MyCDQScrollBar( const QString &skin, QWidget *parent, const char *name )
    : QWidget( parent, name )
{
    orient = Vertical;
    setSkinPath( skin );
    init();
}

MyCDQScrollBar::MyCDQScrollBar( const QString &skin, Orientation orientation, QWidget *parent,
			const char *name )
    : QWidget( parent, name )
{
    orient = orientation;
    setSkinPath( skin );
    init();
}

// RE: not called.
MyCDQScrollBar::MyCDQScrollBar( const QString &skin, int minValue, int maxValue, int lineStep, int pageStep,
			int value, Orientation orientation, QWidget *parent, const char *name )
    : QWidget( parent, name ),
      QRangeControl( minValue, maxValue, lineStep, pageStep, value )
{
    orient = orientation;
    setSkinPath( skin );
    init();
}


void MyCDQScrollBar::init()
{
    track = TRUE;
    sliderPos = 0;
    pressedControl = QStyle::NoScroll;
    clickedAt = FALSE;
    setFocusPolicy( NoFocus );

    repeater = 0;
    d = 0;

    if ( style() == MotifStyle )
	setBackgroundMode( PaletteMid );
    else
	setBackgroundMode( PaletteBackground );

    QString *name;
    if ( orient == Horizontal ) {
	setSizePolicy( QSizePolicy( QSizePolicy::Minimum, QSizePolicy::Fixed ) );
	name = scrollbarpixmap[1];
    } else {
	setSizePolicy( QSizePolicy(  QSizePolicy::Fixed, QSizePolicy::Minimum ) );
	name = scrollbarpixmap[0];
    }
    for ( int i = 0; i < 4; i++ )
	pix[i].load( skinPath + "/" + name[i] + ".png" );
}

void MyCDQScrollBar::setSkinPath( const QString &path )
{
    if ( path != skinPath ) {
	skinPath = path;
	QString *name;
	if ( orient == Horizontal )
	    name = scrollbarpixmap[1];
	else
	    name = scrollbarpixmap[0];
	for ( int i = 0; i < 4; i++ )
	    pix[i].load( skinPath + "/" + name[i] + ".png" );
	drawControls();
    }
}


/*!
  Sets the scroll bar orientation.  The \e orientation must be
  MyCDQScrollBar::Vertical or MyCDQScrollBar::Horizontal.
  \sa orientation()
*/

void MyCDQScrollBar::setOrientation( Orientation orientation )
{
    if ( (uint) orientation == orient )
	return;

    QSizePolicy pol = sizePolicy();
    setSizePolicy( QSizePolicy( pol.verData(), pol.horData() ) );
	
    orient = orientation;

    positionSliderFromValue();
    update();
}

/*!
  \fn Orientation MyCDQScrollBar::orientation() const
  Returns the orientation of the scroll bar; MyCDQScrollBar::Vertical or
  MyCDQScrollBar::Horizontal.
  \sa setOrientation()
*/

/*!
  \fn void MyCDQScrollBar::setTracking( bool enable )
  Enables scroll bar tracking if \e enable is TRUE, or disables tracking
  if \e enable is FALSE.

  If tracking is enabled (the default), the scroll bar emits the
  valueChanged() signal while the slider is being dragged.  If
  tracking is disabled, the scroll bar emits the valueChanged() signal
  only when the user releases the mouse button after moving the
  slider.

  \sa tracking()
*/

/*!
  \fn bool MyCDQScrollBar::tracking() const
  Returns TRUE if tracking is enabled, or FALSE if tracking is disabled.

  Tracking is initially enabled.

  \sa setTracking()
*/


/*!
  Returns TRUE if the user has clicked the mouse on the slider
  and is currently dragging it, or FALSE if not.
*/

bool MyCDQScrollBar::draggingSlider() const
{
    return pressedControl == QStyle::Slider;
}


/*!
  Reimplements the virtual function QWidget::setPalette().

  Sets the background color to the mid color for Motif style scroll bars.
*/

void MyCDQScrollBar::setPalette( const QPalette &p )
{
    QWidget::setPalette( p );
    if ( style() == MotifStyle )
	setBackgroundMode( PaletteMid );
    else
	setBackgroundMode( PaletteBackground );
}


/*!\reimp
*/
QSize MyCDQScrollBar::sizeHint() const
{
    constPolish();
    QSize sbextent = style().scrollBarExtent();

    if ( orient == Horizontal ) {
	return QSize( 30, sbextent.height() );
    } else {
	return QSize( sbextent.width(), 30 );
    }
}

/*!\reimp
*/
QSizePolicy MyCDQScrollBar::sizePolicy() const
{
    //### removeme 3.0
    return QWidget::sizePolicy();
}


/*!
  \internal
  Implements the virtual QRangeControl function.
*/

void MyCDQScrollBar::valueChange()
{
    int tmp = sliderPos;
    positionSliderFromValue();
    if ( tmp != sliderPos )
	drawControls();
    emit valueChanged(value());
}

/*!
  \internal
  Implements the virtual QRangeControl function.
*/

void MyCDQScrollBar::stepChange()
{
    rangeChange();
}

/*!
  \internal
  Implements the virtual QRangeControl function.
*/

void MyCDQScrollBar::rangeChange()
{
    positionSliderFromValue();
    drawControls();
}


/*!
  Handles timer events for the scroll bar.
*/

void MyCDQScrollBar::doAutoRepeat()
{
    if ( clickedAt ){
	if ( repeater )
	    repeater->changeInterval( repeatTime );
	pressedControl = pointOver( clickPos );
	action( (QStyle::ScrollControl) pressedControl );
	QApplication::syncX();
    } else {
	stopAutoRepeat();
    }
}


/*! Starts the auto-repeat logic.  Some time after this function is
called, the auto-repeat starts taking effect, and from then on repeats
until stopAutoRepeat() is called.
*/

void MyCDQScrollBar::startAutoRepeat()
{
    if ( !repeater ) {
	repeater = new QTimer( this, "auto-repeat timer" );
	connect( repeater, SIGNAL(timeout()),
		 this, SLOT(doAutoRepeat()) );
    }
    repeater->start( thresholdTime, FALSE );
}


/*! Stops the auto-repeat logic. */

void MyCDQScrollBar::stopAutoRepeat()
{
    delete repeater;
    repeater = 0;
}


/*!\reimp
*/
void MyCDQScrollBar::wheelEvent( QWheelEvent *e ){
    static float offset = 0;
    static MyCDQScrollBar* offset_owner = 0;
    if (offset_owner != this){
	offset_owner = this;
	offset = 0;
    }
    e->accept();
    int step = QMIN( QApplication::wheelScrollLines()*lineStep(),
		     pageStep() );
    if ( e->state() & ControlButton )
	step = pageStep();
    offset += -e->delta()*step/120;
    if (QABS(offset)<1)
	return;
    setValue( value() + int(offset) );
    offset -= int(offset);
}


/*!\reimp
*/
void MyCDQScrollBar::keyPressEvent( QKeyEvent *e )
{
    //   <ul>
    //     <li>Left/Right move a horizontal scrollbar by one line.
    //     <li>Up/Down move a vertical scrollbar by one line.
    //     <li>PageUp moves up one page.
    //     <li>PageDown moves down one page.
    //     <li>Home moves to the start (minValue()).
    //     <li>End moves to the end (maxValue()).
    //   </ul>

    //   Note that unless you call setFocusPolicy(), the default NoFocus
    //   will apply and the user will not be able to use the keyboard to
    //   interact with the scrollbar.
    switch ( e->key() ) {
    case Key_Left:
	if ( orient == Horizontal )
	    subtractLine();
	break;
    case Key_Right:
	if ( orient == Horizontal )
	    addLine();
	break;
    case Key_Up:
	if ( orient == Vertical )
	    subtractLine();
	break;
    case Key_Down:
	if ( orient == Vertical )
	    addLine();
	break;
    case Key_PageUp:
	subtractPage();
	break;
    case Key_PageDown:
	addPage();
	break;
    case Key_Home:
	setValue( minValue() );
	break;
    case Key_End:
	setValue( maxValue() );
	break;
    default:
	e->ignore();
	break;
    }
}


/*!\reimp
*/
void MyCDQScrollBar::resizeEvent( QResizeEvent * )
{
    buffer.resize( width(), height() );
    buffer.fill();
    positionSliderFromValue();
}


/*!\reimp
*/
void MyCDQScrollBar::paintEvent( QPaintEvent * )
{
    drawControls();
}

static QCOORD sliderStartPos = 0;

/*!\reimp
*/
void MyCDQScrollBar::mousePressEvent( QMouseEvent *e )
{
    if ( !(e->button() == LeftButton ||
	   (/*style() == MotifStyle &&*/ e->button() == MidButton) ) )
	return;

    if ( maxValue() == minValue() ) // nothing to be done
	return;

    clickedAt	   = TRUE;
    clickPos = e->pos();
    pressedControl = pointOver( e->pos() );

    if ( (pressedControl == QStyle::AddPage ||
	  pressedControl == QStyle::SubPage ||
	  pressedControl == QStyle::Slider ) &&
	 /*style() == MotifStyle &&*/
	 e->button() == MidButton ) {
	int sliderMin, dummy2, dummy3, sliderLength;
	metrics( sliderMin, dummy2, sliderLength, dummy3 );
	int newSliderPos = (HORIZONTAL ? e->pos().x() : e->pos().y())
			   - sliderLength/2;
	newSliderPos = QMAX( sliderMin, newSliderPos );
	setValue( sliderPosToRangeValue(newSliderPos) );
	sliderPos = newSliderPos;
	pressedControl = QStyle::Slider;
    }

    if ( pressedControl == QStyle::Slider ) {
	clickOffset = (QCOORD)( (HORIZONTAL ? e->pos().x() : e->pos().y())
				- sliderPos );
	slidePrevVal   = value();
	sliderStartPos = sliderPos;
	drawControls();
	emit sliderPressed();
    } else if ( pressedControl != QStyle::NoScroll ) {
	drawControls();
	action( (QStyle::ScrollControl) pressedControl );
	startAutoRepeat();
    }
}


/*!\reimp
*/
void MyCDQScrollBar::mouseReleaseEvent( QMouseEvent *e )
{
    if ( !clickedAt || !( e->button() == LeftButton ||
			  e->button() == MidButton ) )
	return;
    QStyle::ScrollControl tmp = (QStyle::ScrollControl) pressedControl;
    clickedAt = FALSE;
    stopAutoRepeat();
    mouseMoveEvent( e );  // Might have moved since last mouse move event.
    pressedControl = QStyle::NoScroll;

    if (tmp == QStyle::Slider) {
	directSetValue( calculateValueFromSlider() );
	emit sliderReleased();
	if ( value() != prevValue() )
	    emit valueChanged( value() );
    }
    drawControls();
    if ( e->button() == MidButton )
	repaint( FALSE );
}


/*!\reimp
*/
void MyCDQScrollBar::mouseMoveEvent( QMouseEvent *e )
{
    if ( !isVisible() ) {
	clickedAt = FALSE;
	return;
    }

    if ( !clickedAt || !(e->state() & LeftButton ||
			 ((e->state() & MidButton) /*&&
			  style() == MotifStyle*/)) )
	return;

    clickPos = e->pos();
    int newSliderPos;
    if ( pressedControl == QStyle::Slider ) {
	int sliderMin, sliderMax;
	sliderMinMax( sliderMin, sliderMax );
	QRect r = rect();
	int m = style().maximumSliderDragDistance();
	if ( m >= 0 ) {
	    if ( orientation() == Horizontal )
		r.setRect( r.x() - m, r.y() - 2*m, r.width() + 2*m, r.height() + 4*m );
	    else
		r.setRect( r.x() - 2*m, r.y() - m, r.width() + 4*m, r.height() + 2*m );
	    if ( style() == WindowsStyle && !r.contains( e->pos() ) )
		newSliderPos = sliderStartPos;
	    else
		newSliderPos = (HORIZONTAL ? e->pos().x() :
				e->pos().y()) -clickOffset;
	}
	else
	    newSliderPos = (HORIZONTAL ? e->pos().x() :
			    e->pos().y()) -clickOffset;

	if ( newSliderPos < sliderMin )
	    newSliderPos = sliderMin;
	else if ( newSliderPos > sliderMax )
	    newSliderPos = sliderMax;
	if ( newSliderPos == sliderPos )
	    return;
	int newVal = sliderPosToRangeValue(newSliderPos);
	if ( newVal != slidePrevVal )
	    emit sliderMoved( newVal );
	if ( track && newVal != value() ) {
	    directSetValue( newVal ); // Set directly, painting done below
	    emit valueChanged( value() );
	}
	slidePrevVal = newVal;
	sliderPos = (QCOORD)newSliderPos;
	drawControls();
    }
    else if ( style() == WindowsStyle ) {
	// stop scrolling when the mouse pointer leaves a control
	// similar to push buttons
	if ( (int)pressedControl != pointOver( e->pos() ) ) {
	    drawControls();
	    stopAutoRepeat();
	} else if ( !repeater ) {
	    drawControls();
	    action( (QStyle::ScrollControl) pressedControl );
	    startAutoRepeat();
	}
    }
}


/*!
  \fn int MyCDQScrollBar::sliderStart() const
  Returns the pixel position where the scroll bar slider starts.

  It is equivalent to sliderRect().y() for vertical
  scroll bars or sliderRect().x() for horizontal scroll bars.
*/


void MyCDQScrollBar::positionSliderFromValue()
{
    sliderPos = (QCOORD)rangeValueToSliderPos( value() );
}

int MyCDQScrollBar::calculateValueFromSlider() const
{
    return sliderPosToRangeValue( sliderPos );
}


void MyCDQScrollBar::sliderMinMax( int &sliderMin, int &sliderMax) const
{
    int dummy1, dummy2;
    metrics( sliderMin, sliderMax, dummy1, dummy2 );
}


void MyCDQScrollBar::metrics( int &sliderMin, int &sliderMax,
			  int &sliderLength, int& buttonDim ) const
{

    sliderMin = 0;
    sliderMax = HORIZONTAL ? width() - pix[3].width() : height() - pix[3].height();
    if ( HORIZONTAL )
	sliderLength = pix[3].width();
    else
	sliderLength = pix[3].height();
    buttonDim = 0;
}


QStyle::ScrollControl MyCDQScrollBar::pointOver(const QPoint &p) const
{
    int x, y;
    if ( orient == Horizontal ) {
	x = value() * ( width() - pix[3].width() ) / ( maxValue() - minValue() );
	y = ( height() - pix[3].height() ) / 2;
    } else {
	x = ( width() - pix[3].width() ) / 2;
	y = ( height() - pix[3].height() ) * value() / ( maxValue() - minValue() );
    }
    int x2 = x + pix[3].width();
    int y2 = y + pix[3].height();
    if ( QRect( x, y, x2 - x, y2 - y ).contains( p ) )
	return QStyle::Slider;
    if ( orient == Horizontal ) {
	if ( p.x() < x )
	    return QStyle::SubLine;
	if ( p.x() > x2 )
	    return QStyle::AddLine;
    } else {
	if ( p.y() < y )
	    return QStyle::SubLine;
	if ( p.y() > y2 )
	    return QStyle::AddLine;
    }
    return QStyle::NoScroll;
}


int MyCDQScrollBar::rangeValueToSliderPos( int v ) const
{
    int sliderMin, sliderMax;
    sliderMinMax( sliderMin, sliderMax );
    return positionFromValue( v, sliderMax-sliderMin ) + sliderMin;
}

int MyCDQScrollBar::sliderPosToRangeValue( int pos ) const
{
    int sliderMin, sliderMax;
    sliderMinMax( sliderMin, sliderMax );
    return  valueFromPosition( pos - sliderMin, sliderMax - sliderMin );
}


void MyCDQScrollBar::action( QStyle::ScrollControl control )
{
    switch( control ) {
    case QStyle::AddLine:
	emit nextLine();
	addLine();
	break;
    case QStyle::SubLine:
	emit prevLine();
	subtractLine();
	break;
    case QStyle::AddPage:
	emit nextPage();
	addPage();
	break;
    case QStyle::SubPage:
	emit prevPage();
	subtractPage();
	break;
    case QStyle::First:
	emit valueChanged( minValue() );
	setValue( minValue() );
	break;
    case QStyle::Last:
	emit valueChanged( maxValue() );
	setValue( maxValue() );
	break;
    default:
#if defined(CHECK_RANGE)
	    qWarning( "MyCDQScrollBar::action: (%s) internal error", name() );
#else
	    ;
#endif
    }
}


// RE: not called.
QRect MyCDQScrollBar::sliderRect() const
{
    int sliderMin, sliderMax, sliderLength, buttonDim;
    metrics( sliderMin, sliderMax, sliderLength, buttonDim );
    int b = style() == MotifStyle ? MOTIF_BORDER : 0;

    if ( HORIZONTAL )
	return QRect( sliderStart(), b,
		      sliderLength, height() - b*2 );
    else
	return QRect( b, sliderStart(),
		      width() - b*2, sliderLength );
}

// RE: not called; the vendor took the drawing out.
void MyCDQScrollBar::drawControls( uint, uint ) const
{
    if ( isVisible() )
	QPainter p( this );
}

void MyCDQScrollBar::drawControls()
{
    if ( buffer.isNull() ) {
	printf( "--------111-----------\n" );
	return;
    }
    QPainter p( &buffer );
    QRect r = rect();
    if ( parentWidget() ) {
	QPixmap bg( size() );
	bg.fill( parentWidget(), x(), y() );
	p.drawPixmap( QPoint( 0, 0 ), bg );
    }
    if ( pix[0].isNull() || pix[1].isNull() || pix[2].isNull() || pix[3].isNull() )
	return;
    int w = r.width();
    int h = r.height();
    if ( orient == Horizontal ) {
	p.drawPixmap( 0, ( h - pix[0].height() ) / 2, pix[0] );
	p.drawPixmap( w - pix[1].width(), ( h - pix[1].height() ) / 2, pix[1] );
	int x = pix[0].width();
	int len = w - x - pix[1].width();
	int n = len / pix[2].width() + ( len % pix[2].width() ? 1 : 0 );
	for ( int i = 0; i < n; i++ ) {
	    if ( pix[2].width() + pix[1].width() + x > w )
		x = w - pix[1].width() - pix[2].width();
	    p.drawPixmap( x, ( h - pix[2].height() ) / 2, pix[2] );
	    x += pix[2].width();
	}
	int max = maxValue();
	int min = minValue();
	if ( max == min )
	    x = 0;
	else
	    x = value() * ( w - pix[3].width() ) / ( max - min );
	p.drawPixmap( x, ( h - pix[3].height() ) / 2, pix[3] );
    } else {
	p.drawPixmap( ( w - pix[0].width() ) / 2, 0, pix[0] );
	p.drawPixmap( ( w - pix[1].width() ) / 2, h - pix[1].height(), pix[1] );
	int y = pix[0].height();
	int len = h - y - pix[1].height();
	int n = len / pix[2].height() + ( len % pix[2].height() ? 1 : 0 );
	for ( int i = 0; i < n; i++ ) {
	    if ( pix[2].height() + pix[1].height() + y > h )
		y = h - pix[1].height() - pix[2].height();
	    p.drawPixmap( ( w - pix[2].width() ) / 2, y, pix[2] );
	    y += pix[2].height();
	}
	int max = maxValue();
	int min = minValue();
	if ( max == min )
	    y = 0;
	else
	    y = ( h - pix[3].height() ) * value() / ( max - min );
	p.drawPixmap( ( w - pix[3].width() ) / 2, y, pix[3] );
    }
    p.end();
    QPainter q( this );
    q.drawPixmap( 0, 0, buffer );
}

/*!\reimp
 */
void MyCDQScrollBar::styleChange( QStyle& old )
{
    positionSliderFromValue();
    if ( style() == MotifStyle )
	setBackgroundMode( PaletteMid );
    else
	setBackgroundMode( PaletteBackground );

    QWidget::styleChange( old );
}

/*!
  \reimp
*/
int MyCDQScrollBar::minValue() const
{
    return QRangeControl::minValue();
}

/*!
  \reimp
*/
int MyCDQScrollBar::maxValue() const
{
    return QRangeControl::maxValue();
}

/*!
  A convenience function which just calls
  setRange( i, maxValue() )

  \sa setRange()
*/
void MyCDQScrollBar::setMinValue( int i )
{
    setRange( i, maxValue() );
}

/*!
  A convenience function which just calls
  setRange( minValue(), i )

  \sa setRange()
*/
void MyCDQScrollBar::setMaxValue( int i )
{
    setRange( minValue(), i );
}

/*!
  \reimp
*/
int MyCDQScrollBar::lineStep() const
{
    return QRangeControl::lineStep();
}

/*!
  \reimp
*/
int MyCDQScrollBar::pageStep() const
{
    return QRangeControl::pageStep();
}

/*!
  Sets the line step to \e i.

  Calls the virtual stepChange() function if the new line step is
  different from the previous setting.

  \sa lineStep() QRangeControl::setSteps() setPageStep() setRange()
*/
void MyCDQScrollBar::setLineStep( int i )
{
    setSteps( i, pageStep() );
}

/*!
  Sets the page step to \e i.

  Calls the virtual stepChange() function if the new page step is
  different from the previous setting.

  \sa pageStep() QRangeControl::setSteps() setLineStep() setRange()
*/
void MyCDQScrollBar::setPageStep( int i )
{
    setSteps( lineStep(), i );
}

/*!
  \reimp
*/
int MyCDQScrollBar::value() const
{
    return QRangeControl::value();
}

/*!
  \reimp
*/
void MyCDQScrollBar::setValue( int i )
{
    QRangeControl::setValue( i );
}

#undef ADD_LINE_ACTIVE
#undef SUB_LINE_ACTIVE
#endif
