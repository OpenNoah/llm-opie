#include <math.h>
#include <qpainter.h>
#include <qtimer.h>
#include "NSSZhihongCtrl.h"

NSSZhihongCtrl::NSSZhihongCtrl( QWidget *parent, const char *name )
    : MyNMQTextView( parent, name ), m_states( TURN ), m_bClick( false )
{
    setFrameStyle( NoFrame );
    m_bDrawing = false;
    m_color.setRgb( white.rgb() ^ 0xffff66 );
    m_pen.setWidth( 1 );
    m_pen.setColor( m_color );
    m_brush.setColor( m_color );
    m_brush.setStyle( SolidPattern );
    m_linePen.setWidth( 2 );
    m_linePen.setColor( QColor( 0, 255, 255 ) );
    m_pTimer = new QTimer( this );
    connect( m_pTimer, SIGNAL( timeout() ), this, SLOT( doubletimeout() ) );
    setTextFormat( RichText );
}

// RE: not called.
NSSZhihongCtrl::NSSZhihongCtrl( const QString &text, const QString &context, QWidget *parent, const char *name )
    : MyNMQTextView( text, context, parent, name )
{
    m_states = TURN;
    setFrameStyle( NoFrame );
    m_bDrawing = false;
    m_color.setRgb( blue.rgb() ^ white.rgb() );
    m_pen.setWidth( 16 );
    m_pen.setColor( m_color );
}

NSSZhihongCtrl::~NSSZhihongCtrl()
{
}

void NSSZhihongCtrl::viewportMouseDoubleClickEvent( QMouseEvent * )
{
}

// RE: two empty functions, not called.
void NSSZhihongCtrl::reserved1()
{
}

void NSSZhihongCtrl::reserved2()
{
}

void NSSZhihongCtrl::setPencilPixmap( const QPixmap &pm )
{
    m_pencil = pm;
    m_saved = pm;
}

// The pen is held down for a second.
void NSSZhihongCtrl::doubletimeout()
{
    m_bDouble = true;
    emit clickedDouble();
}

void NSSZhihongCtrl::resizeContents( int w, int h )
{
    MyNMQTextView::resizeContents( w, h );
    emit contentsizechange( w, h );
}

void NSSZhihongCtrl::setStates( int states )
{
    if ( m_states != states ) {
        m_states = states;
        clearSelection();
    }
}

void NSSZhihongCtrl::viewportMousePressEvent( QMouseEvent *e )
{
    if ( e->button() == LeftButton ) {
        m_bDouble = false;
        m_pTimer->start( 1000, true );
        if ( m_states == TURN ) {
            m_start = e->pos();
            m_bClick = true;
        }
        else if ( m_states == SELECT )
            MyNMQTextView::viewportMousePressEvent( e );
        else if ( m_states == HIGHLIGHT ) {
            m_start = e->pos();
            m_old = m_start;
            m_bDrawing = true;
            if ( m_pencil.isNull() || m_pencil.size() != QSize( contentsWidth(), contentsHeight() ) ) {
                m_pencil.resize( contentsWidth(), contentsHeight() );
                m_pencil.fill( black );
                m_saved = m_pencil;
            }
        }
        else if ( m_states == ERASER )
            m_start = e->pos();
        else if ( m_states == PENCIL ) {
            if ( e->button() == LeftButton ) {
                m_start = e->pos();
                m_bDrawing = true;
                if ( m_pencil.isNull() || m_pencil.size() != QSize( contentsWidth(), contentsHeight() ) ) {
                    m_pencil.resize( contentsWidth(), contentsHeight() );
                    m_pencil.fill( black );
                    m_saved = m_pencil;
                }
            }
        }
    }
}

// The text, and the drawing over it.
void NSSZhihongCtrl::drawContentsOffset( QPainter *p, int ox, int oy, int cx, int cy, int cw, int ch )
{
    if ( !m_buffer.isNull() ) {
        QPainter q( &m_buffer );
        MyNMQTextView::drawContentsOffset( &q, ox, oy, cx, cy, cw, ch );
        RasterOp rop = q.rasterOp();
        q.setRasterOp( XorROP );
        if ( !m_pencil.isNull() )
            q.drawPixmap( cx - ox, cy - oy, m_pencil, cx, cy, QMIN( cw, m_pencil.width() - cx ), QMIN( ch, m_pencil.height() - cy ) );
        q.setRasterOp( rop );
        q.end();
        p->drawPixmap( cx - ox, cy - oy, m_buffer, cx - ox, cy - oy, cw, ch );
    }
}

void NSSZhihongCtrl::viewportResizeEvent( QResizeEvent *e )
{
    MyNMQTextView::viewportResizeEvent( e );
    if ( m_buffer.isNull() || m_buffer.size() != viewport()->size() )
        m_buffer.resize( viewport()->size() );
}

// The rectangle along a line.
QPointArray NSSZhihongCtrl::getRect( const QPoint &from, const QPoint &to, int width )
{
    int dx = from.x() - to.x();
    int dy = from.y() - to.y();
    double len = sqrt( (double)( dx * dx + dy * dy ) );
    double sina = (double)( from.y() - to.y() ) / len;
    double cosa = (double)( from.x() - to.x() ) / len;
    double half = -( width * 0.5 + 0.5 );
    int x = (int)( half * sina );
    int y = (int)( half * cosa );
    QPointArray points( 4 );
    points.setPoint( 0, x + from.x(), from.y() - y );
    points.setPoint( 1, from.x() - x, y + from.y() );
    points.setPoint( 2, to.x() - x, y + to.y() );
    points.setPoint( 3, x + to.x(), to.y() - y );
    return points;
}

void NSSZhihongCtrl::viewportMouseReleaseEvent( QMouseEvent *e )
{
    if ( e->button() == LeftButton ) {
        m_pTimer->stop();
        if ( !m_bDouble ) {
            if ( m_states == TURN ) {
                if ( m_bClick ) {
                    m_bClick = false;
                    if ( e->y() < visibleHeight() / 2 )
                        emit clickedType( 1 );
                    else
                        emit clickedType( 2 );
                }
                else if ( viewport()->rect().contains( e->pos() ) )
                    emit Scroll( e->x() - m_start.x(), e->y() - m_start.y() );
            }
            else if ( m_states == SELECT )
                MyNMQTextView::viewportMouseReleaseEvent( e );
            else if ( m_states == HIGHLIGHT ) {
                m_end = e->pos();
                QRect r = QRect( m_start, m_end ).normalize();
                r.setLeft( r.left() - 16 );
                r.setTop( r.top() - 16 );
                r.setWidth( r.width() + 32 );
                r.setHeight( r.height() + 32 );
                QPainter p( &m_pencil );
                p.setPen( m_pen );
                p.setBrush( m_brush );
                QPoint from = viewportToContents( m_start );
                QPoint to = viewportToContents( m_end );
                QPointArray points = getRect( from, to, 16 );
                p.drawPolygon( points, true );
                p.end();
                m_saved = m_pencil;
                viewport()->repaint( r, false );
            }
            else if ( m_states == ERASER )
                m_saved = m_pencil;
            else if ( m_states == PENCIL ) {
                m_end = e->pos();
                QRect r = QRect( m_start, m_end ).normalize();
                r.setLeft( r.left() - 2 );
                r.setTop( r.top() - 2 );
                r.setWidth( r.width() + 4 );
                r.setHeight( r.height() + 4 );
                if ( !m_pencil.isNull() ) {
                    QPainter p( &m_pencil );
                    p.setPen( m_linePen );
                    QPoint from = viewportToContents( m_start );
                    QPoint to = viewportToContents( m_end );
                    p.drawLine( from, to );
                    p.end();
                    QPoint pos = viewportToContents( r.topLeft() );
                    bitBlt( &m_saved, pos.x(), pos.y(), &m_pencil, pos.x(), pos.y(), r.width(), r.height() );
                }
                viewport()->repaint( r, false );
            }
            m_bDrawing = false;
        }
        else
            m_bDouble = false;
    }
}

void NSSZhihongCtrl::viewportMouseMoveEvent( QMouseEvent *e )
{
    m_pTimer->stop();
    if ( m_states == TURN ) {
        if ( e->state() & LeftButton ) {
            m_bClick = false;
            if ( viewport()->rect().contains( e->pos() ) ) {
                emit Scroll( e->x() - m_start.x(), e->y() - m_start.y() );
                m_start = e->pos();
            }
        }
    }
    else if ( m_states == SELECT )
        MyNMQTextView::viewportMouseMoveEvent( e );
    else if ( m_states == HIGHLIGHT ) {
        if ( ( e->state() & LeftButton ) && m_bDrawing ) {
            m_end = e->pos();
            QRect old = QRect( m_start, m_old ).normalize();
            if ( old.isValid() ) {
                old.setLeft( old.left() - 16 );
                old.setTop( old.top() - 16 );
                old.setWidth( old.width() + 32 );
                old.setHeight( old.height() + 32 );
            }
            QPoint pos = viewportToContents( old.topLeft() );
            bitBlt( &m_pencil, pos.x(), pos.y(), &m_saved, pos.x(), pos.y(), old.width(), old.height() );
            QPainter p( &m_pencil );
            p.setPen( m_pen );
            p.setBrush( m_brush );
            QPoint from = viewportToContents( m_start );
            QPoint to = viewportToContents( m_end );
            QPointArray points = getRect( from, to, 16 );
            p.drawPolygon( points, true );
            p.end();
            QRect r( m_start, m_end );
            r = r.normalize();
            if ( r.isValid() ) {
                r.setLeft( r.left() - 16 );
                r.setTop( r.top() - 16 );
                r.setWidth( r.width() + 32 );
                r.setHeight( r.height() + 32 );
            }
            r = r | old;
            viewport()->repaint( r, false );
            m_old = m_end;
        }
    }
    else if ( m_states == ERASER ) {
        if ( e->state() & LeftButton ) {
            m_end = e->pos();
            QRect r = QRect( m_start, m_end ).normalize();
            r.setLeft( r.left() - 4 );
            r.setTop( r.top() - 4 );
            r.setWidth( r.width() + 8 );
            r.setHeight( r.height() + 8 );
            if ( !m_pencil.isNull() ) {
                QPainter p( &m_pencil );
                QPoint pos = viewportToContents( r.topLeft() );
                p.fillRect( pos.x(), pos.y(), r.width(), r.height(), black );
                p.end();
            }
            m_start = m_end;
            viewport()->repaint( r, false );
        }
    }
    else if ( m_states == PENCIL ) {
        if ( ( e->state() & LeftButton ) && m_bDrawing ) {
            m_end = e->pos();
            QRect r = QRect( m_start, m_end ).normalize();
            r.setLeft( r.left() - 2 );
            r.setTop( r.top() - 2 );
            r.setWidth( r.width() + 4 );
            r.setHeight( r.height() + 4 );
            if ( !m_pencil.isNull() ) {
                QPainter p( &m_pencil );
                p.setPen( m_linePen );
                QPoint from = viewportToContents( m_start );
                QPoint to = viewportToContents( m_end );
                p.drawLine( from, to );
                p.end();
                QPoint pos = viewportToContents( r.topLeft() );
                bitBlt( &m_saved, pos.x(), pos.y(), &m_pencil, pos.x(), pos.y(), r.width(), r.height() );
            }
            m_start = m_end;
            viewport()->repaint( r, false );
        }
    }
}
