// NK2SpinBox (see nk2spinbox.h).

#include "nk2spinbox.h"
#include <qbitmap.h>
#include <qlineedit.h>
#include <qpainter.h>
#include <qpixmapcache.h>
#include <qpushbutton.h>

NK2SpinBox::NK2SpinBox(QWidget *parent, const char *name)
    : QSpinBox(parent, name)
{
}

NK2SpinBox::NK2SpinBox(int minValue, int maxValue, int step, QWidget *parent,
                       const char *name)
    : QSpinBox(minValue, maxValue, step, parent, name)
{
}

NK2SpinBox::~NK2SpinBox()
{
}

void NK2SpinBox::resizeEvent(QResizeEvent *)
{
    int w = width();
    int h = height();
    downButton()->setGeometry(0, 0, 15, h);
    upButton()->setGeometry(w - 15, 0, 15, h);
    editor()->setGeometry(15, 0, w - 30, h);
    updateButtonSymbols();
}

// QSpinBox::updateButtonSymbols() of Qt 2.3 with the arrows turned to the sides.
void NK2SpinBox::updateButtonSymbols()
{
    QPushButton *up = upButton();
    QPushButton *down = downButton();
    QString key( QString::fromLatin1( "$qt$qspinbox$" ) );
    bool pmSym = buttonSymbols() == PlusMinus;
    key += QString::fromLatin1( pmSym ? "+-" : "^v" );
    key += QString::number( down->height() );
    QString upKey = key + QString::fromLatin1( "$right" );
    QString dnKey = key + QString::fromLatin1( "$left" );
    QBitmap upBm;
    QBitmap dnBm;

    bool found = QPixmapCache::find( dnKey, dnBm )
		 && QPixmapCache::find( upKey, upBm );

    if ( !found ) {
	QPainter p;
	if ( pmSym ) {
	    int h = down->height()-4;
	    if ( h < 3 )
		return;
	    else if ( h == 4 )
		h = 3;
	    else if ( (h > 6) && (h & 1) )
		h--;
	    h -= ( h / 8 ) * 2;		// Empty border
	    dnBm.resize( h, h );
	    p.begin( &dnBm );
	    p.eraseRect( 0, 0, h, h );
	    p.setBrush( color1 );
	    int c = h/2;
	    p.drawLine( 0, c, h, c );
	    if ( !(h & 1) )
		p.drawLine( 0, c-1, h, c-1 );
	    p.end();
	    upBm = dnBm;
	    p.begin( &upBm );
	    p.drawLine( c, 0, c, h );
	    if ( !(h & 1) )
		p.drawLine( c-1, 0, c-1, h );
	    p.end();
	}
	else {
	    int w = down->width()-4;
	    if ( w < 3 )
		return;
	    else if ( !(w & 1) )
		w--;
	    int h = down->height()-4;
	    w -= ( w / 7 ) * 2;		// Empty border
	    h -= ( h / 7 ) * 2;
	    dnBm.resize( w, h );
	    p.begin( &dnBm );
	    p.eraseRect( 0, 0, w, h );
	    QPointArray a;
	    a.setPoints( 3,  1, h/2,  w-1, 1,  w-1, h-1 );
	    p.setBrush( color1 );
	    p.drawPolygon( a );
	    p.end();
	    QWMatrix wm;
	    wm.scale( 1, -1 );	// vendor: upside down, so both arrows point to the left
	    upBm = dnBm.xForm( wm );
	}
	QPixmapCache::insert( dnKey, dnBm );
	QPixmapCache::insert( upKey, upBm );
    }
    down->setPixmap( dnBm );
    up->setPixmap( upBm );
}

void NK2SpinBox::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    if (e->key() == Key_Enter)
        updateDisplay();
    QSpinBox::keyPressEvent(e);
}

// vendor: empty, left from the other versions of the class
void NK2SpinBox::initUI()
{
}

void NK2SpinBox::enableFocus()
{
    setFocus();
}

void NK2SpinBox::focusOutEvent(QFocusEvent *)
{
    updateDisplay();
}

void NK2SpinBox::textChanged()
{
    updateDisplay();
}
