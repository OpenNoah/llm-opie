#include <qbuttongroup.h>
#include <qpainter.h>
#include <qpixmap.h>
#include "mywidthview.h"
#include "nmradiobutton.h"

MyWidthView::MyWidthView( QWidget *parent, const char *name, WFlags f )
    : QWidget( parent, name, f | WRepaintNoErase )
{
    m_radio1 = new NMRadioButton( "", this, 0 );
    m_radio1->setGeometry( 20, 43, 20, 20 );
    m_radio1->setBackgroundOrigin( ParentOrigin );
    m_radio2 = new NMRadioButton( "", this, 0 );
    m_radio2->setGeometry( 135, 43, 20, 20 );
    m_radio2->setBackgroundOrigin( ParentOrigin );
    m_radio3 = new NMRadioButton( "", this, 0 );
    m_radio3->setGeometry( 20, 114, 20, 20 );
    m_radio3->setBackgroundOrigin( ParentOrigin );
    m_radio4 = new NMRadioButton( "", this, 0 );
    m_radio4->setGeometry( 135, 114, 20, 20 );
    m_radio4->setBackgroundOrigin( ParentOrigin );
    m_group = new QButtonGroup( this );
    m_group->hide();
    m_group->insert( m_radio1, 0 );
    m_group->insert( m_radio2, 1 );
    m_group->insert( m_radio3, 2 );
    m_group->insert( m_radio4, 3 );
    connect( m_group, SIGNAL(clicked(int)), this, SLOT(slotProcGroupClicked(int)) );
}

void MyWidthView::paintEvent( QPaintEvent *e )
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

MyWidthView::~MyWidthView()
{
}

void MyWidthView::paintContent( QPainter &p )
{
    QPen old = p.pen();
    QPen pen( Qt::black );
    pen.setWidth( 1 );
    p.setPen( pen );
    p.drawLine( 45, 52, 80, 52 );
    pen.setWidth( 2 );
    p.setPen( pen );
    p.drawLine( 160, 52, 195, 52 );
    pen.setWidth( 3 );
    p.setPen( pen );
    p.drawLine( 45, 123, 80, 123 );
    pen.setWidth( 4 );
    p.setPen( pen );
    p.drawLine( 160, 123, 195, 123 );
    p.setPen( old );
}

void MyWidthView::slotProcGroupClicked( int index )
{
    emit clicked( index );
}

void MyWidthView::initConfig( int index )
{
    m_group->setButton( index );
}
