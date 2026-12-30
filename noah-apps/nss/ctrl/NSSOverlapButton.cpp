#include <qbitmap.h>
#include <qimage.h>
#include <qobjectlist.h>
#include <qpainter.h>
#include "NSSOverlapButton.h"

NSSOverlapButton::NSSOverlapButton( const QPixmap &pm, QWidget *parent, const char *name, uint flags )
    : QWidget( parent, name, flags ), m_pixmap( pm )
{
    m_raise = 35;
    if ( !m_pixmap.isNull() ) {
        setFixedSize( m_pixmap.size() );
        QBitmap mask;
        mask.convertFromImage( m_pixmap.convertToImage().createAlphaMask() );
        if ( !mask.isNull() )
            setMask( mask );
    }
    setFocusPolicy( ClickFocus );
    m_id = -1;
    m_region = QRegion( rect() );
}

NSSOverlapButton::~NSSOverlapButton()
{
}

// RE: empty and not called.
void NSSOverlapButton::clearBrother()
{
}

void NSSOverlapButton::paintBrother()
{
    QPainter p( this );
    p.drawPixmap( 0, 0, m_pixmap );
}

void NSSOverlapButton::paintEvent( QPaintEvent * )
{
    paintBrother();
}

void NSSOverlapButton::keyReleaseEvent( QKeyEvent *e )
{
    if ( e->key() == Key_Enter )
        emit enter( m_id );
}

void NSSOverlapButton::mouseMoveEvent( QMouseEvent *e )
{
    QWidget::mouseMoveEvent( e );
}

void NSSOverlapButton::mousePressEvent( QMouseEvent *e )
{
    if ( e->button() == LeftButton && m_region.contains( e->pos() ) )
        QWidget::mousePressEvent( e );
}

void NSSOverlapButton::mouseReleaseEvent( QMouseEvent *e )
{
    QWidget::mouseReleaseEvent( e );
    QRect r = m_region.boundingRect();
    r.setHeight( r.height() + m_raise );
    if ( e->button() == LeftButton && r.contains( e->pos() ) )
        emit clicked( m_id );
}

void NSSOverlapButton::focusInEvent( QFocusEvent * )
{
    QRect r = geometry();
    move( r.x(), r.y() - m_raise );
    update();
}

void NSSOverlapButton::focusOutEvent( QFocusEvent * )
{
    QRect r = geometry();
    move( r.x(), r.y() + m_raise );
    update();
}

// RE: not called, the pictures below this one.
QList<QWidget> NSSOverlapButton::getBrothers( QWidget *widget )
{
    QList<QWidget> list;
    if ( !widget )
        return list;
    if ( widget->parentWidget() && widget->isVisible() ) {
        QObjectList *all = widget->parentWidget()->queryList( "NSSOverlapButton", 0, false, false );
        if ( all ) {
            QObjectListIt it( *all );
            QRect r = widget->frameGeometry();
            it.toFirst();
            QObject *o;
            while ( ( o = it.current() ) != 0 ) {
                ++it;
                NSSOverlapButton *button = (NSSOverlapButton *)o;
                if ( !button->isVisible() )
                    continue;
                QRect common = button->frameGeometry();
                common &= r;
                if ( !common.isValid() )
                    continue;
                if ( widget == button )
                    break;
                list.append( button );
            }
            delete all;
        }
    }
    return list;
}
