#include <qpainter.h>
#include <qpixmap.h>
#include <qslider.h>
#include <qtextcodec.h>
#include "nmbatteryview.h"

// Not used. RE: the binary has no name for it
void NMBatteryView::initialize()
{
}

NMBatteryView::NMBatteryView( QWidget *parent, const char *name, WFlags )
    : QWidget( parent, name, WRepaintNoErase )
{
    m_slider = new QSlider( 0, 10, 1, 5, QSlider::Horizontal, this );
    m_slider->setGeometry( 40, 70, 150, 15 );
}

void NMBatteryView::showBattery()
{
}

void NMBatteryView::updateStatus()
{
}

NMBatteryView::~NMBatteryView()
{
}

void NMBatteryView::paintEvent( QPaintEvent *e )
{
    QWidget::paintEvent( e );
    QRect r = e->rect();
    QPixmap pix( r.size() );
    pix.fill( this, r.topLeft() );
    QPainter p( &pix );
    p.translate( -r.x(), -r.y() );
    paintContent( p );
    p.end();
    bitBlt( this, r.x(), r.y(), &pix );
}

void NMBatteryView::setValue( int value )
{
    m_slider->setValue( value );
}

int NMBatteryView::value()
{
    return m_slider->value();
}

static QString toUnicode( const char *text )
{
    QString s = text;
    s = QTextCodec::codecForName( "GBK" )->toUnicode( text );
    return s;
}

void NMBatteryView::paintContent( QPainter &p )
{
    p.drawText( 20, 50, 190, 55, AlignLeft | AlignVCenter, toUnicode( "慢" ) );
    p.drawText( 20, 50, 190, 55, AlignRight | AlignVCenter, toUnicode( "快" ) );
    p.drawText( 20, 50, 190, 55, AlignHCenter | AlignBottom, toUnicode( "正常" ) );
}
