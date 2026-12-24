#include <qimage.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qpe/qpeapplication.h>
#include "mycolorview.h"

QColor colorArray[20] = {
    QColor( 0, 0, 0 ),
    QColor( 134, 134, 134 ),
    QColor( 0, 107, 0 ),
    QColor( 97, 137, 2 ),
    QColor( 135, 255, 122 ),
    QColor( 0, 154, 172 ),
    QColor( 4, 51, 188 ),
    QColor( 0, 113, 200 ),
    QColor( 122, 147, 255 ),
    QColor( 136, 255, 248 ),
    QColor( 246, 77, 165 ),
    QColor( 168, 4, 188 ),
    QColor( 255, 103, 246 ),
    QColor( 195, 143, 254 ),
    QColor( 170, 226, 255 ),
    QColor( 131, 0, 0 ),
    QColor( 255, 82, 35 ),
    QColor( 200, 108, 0 ),
    QColor( 255, 168, 56 ),
    QColor( 242, 255, 35 ),
};

void MyColorView::paintEvent( QPaintEvent *e )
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

void MyColorView::paintContent( QPainter &p )
{
    p.drawImage( 13, 72, QImage( QPEApplication::qpeDir() + "pics/np1000/systemsettings/palette_main.png" ) );
    for ( int i = 0; i < 4; i++ ) {
        for ( int j = 0; j < 5; j++ ) {
            if ( m_index == i * 5 + j )
                p.drawImage( 68 + j * 29, 36 + i * 31,
                             QImage( QPEApplication::qpeDir() + "pics/np1000/systemsettings/palette_on.png" ).smoothScale( 26, 26 ) );
            else
                p.drawImage( 68 + j * 29, 36 + i * 31,
                             QImage( QPEApplication::qpeDir() + "pics/np1000/systemsettings/palette_off.png" ).smoothScale( 26, 26 ) );
        }
    }
    QPen oldPen = p.pen();
    QBrush oldBrush = p.brush();
    QPen pen( colorArray[m_index] );
    pen.setWidth( 2 );
    p.setPen( pen );
    p.drawRect( 26, 85, 22, 22 );
    p.setBrush( colorArray[m_index] );
    p.fillRect( 31, 90, 12, 12, p.brush() );
    for ( int i = 0; i < 4; i++ ) {
        for ( int j = 0; j < 5; j++ ) {
            p.setBrush( colorArray[i * 5 + j] );
            p.fillRect( 75 + j * 29, 43 + i * 31, 12, 12, p.brush() );
        }
    }
    p.setPen( oldPen );
    p.setBrush( oldBrush );
}

MyColorView::MyColorView( QWidget *parent, const char *name, WFlags f )
    : QWidget( parent, name, f | WRepaintNoErase )
{
}

MyColorView::~MyColorView()
{
}

void MyColorView::mouseReleaseEvent( QMouseEvent *e )
{
    for ( int i = 0; i < 4; i++ ) {
        for ( int j = 0; j < 5; j++ ) {
            QRect r( 68 + j * 29, 36 + i * 31, 26, 26 );
            if ( r.contains( e->pos() ) ) {
                m_index = i * 5 + j;
                emit clicked( m_index );
                update();
            }
        }
    }
}

void MyColorView::keyPressEvent( QKeyEvent *e )
{
    switch ( e->key() ) {
    case Key_Left:
        m_index--;
        if ( m_index < 0 )
            m_index = 19;
        emit clicked( m_index );
        update();
        break;
    case Key_Right:
        m_index++;
        if ( m_index > 19 )
            m_index = 0;
        emit clicked( m_index );
        update();
        break;
    case Key_Up:
        m_index -= 5;
        if ( m_index < 0 )
            m_index += 20;
        emit clicked( m_index );
        update();
        break;
    case Key_Down:
        m_index += 5;
        if ( m_index > 19 )
            m_index -= 20;
        emit clicked( m_index );
        update();
        break;
    }
}

void MyColorView::initConfig( int index )
{
    m_index = index;
}
