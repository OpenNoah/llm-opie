#include <stdlib.h>
#include <string.h>
#include <qimage.h>
#include <qpainter.h>
#include <qscrollbar.h>
#include "NSSManuscriptDlg.h"
#include "NSSPublic.h"
#include "NSSPushButton.h"

#define PAPERCOUNT 3

int WH[PAPERCOUNT] = { 215, 126, 215 };
QString PaperName[PAPERCOUNT] = { "manumask.png", "littlemask.png", "bigmask.png" };
QString BUTTONSPIXAMP[] = { "blackpen", "whitepen", "rubber", "trash" };
QString ConfigName[PAPERCOUNT] = { "manumaskRect", "littlemaskRect", "bigmaskRect" };

NSSManuscriptDlg::NSSManuscriptDlg( int paper, QWidget *parent, const char *name, QWidget *owner )
    : NSSQDialog( parent, name, true, WType_TopLevel )
{
    m_pOwner = owner;
    m_paper = PAPER;
    m_last = QPoint( 0, 0 );
    if ( paper >= 0 && paper < PAPERCOUNT )
        m_paper = paper;
    m_bDraw = true;
    m_pScrollBar = 0;
    initUI();
    m_bChanged = true;
}

NSSManuscriptDlg::~NSSManuscriptDlg()
{
}

int NSSManuscriptDlg::exec()
{
    return QDialog::exec();
}

void NSSManuscriptDlg::initUI()
{
    setFixedSize( 320, WH[m_paper] );
    QSize desktop( NSSPublic::getDesktopSize().width(), NSSPublic::getDesktopSize().height() );
    m_barHeight = 40;
    m_width = 298;
    if ( m_paper == BIG )
        m_width = 282;
    m_height = WH[m_paper] - 59;
    m_answer = createTransferPixmap( m_width, m_height );
    m_empty = m_answer;
    m_x = ( desktop.width() - width() ) / 2;
    m_y = ( desktop.height() - height() ) / 2;
    QPixmap mask( NSS_PIC( PaperName[m_paper] ) );
    m_back = NSSPublic::catchScreen( m_x, m_y, width(), height() );
    if ( m_back.isNull() )
        NSSLOG( 133, ( "back pixmap is null !" ) )
    else {
        QPainter p( &m_back );
        p.drawPixmap( 0, 0, mask );
        p.end();
    }
    move( m_x, m_y );
    m_x = 11;
    m_y = 11;
    int x = 20;
    for ( int i = 0; i < 4; i++ ) {
        QString normalName;
        QString hitName;
        QString size( "" );
        if ( m_paper != PAPER )
            size = "1";
        normalName = NSS_PIC( BUTTONSPIXAMP[i] + size + ".png" );
        hitName = NSS_PIC( BUTTONSPIXAMP[i] + size + "_hit.png" );
        NSSPushButton *button = new NSSPushButton( QPixmap( normalName ), QPixmap( hitName ), this );
        connect( button, SIGNAL( play(int) ), this, SLOT( selectedItem(int) ) );
        button->move( x, height() - 1 - m_barHeight / 2 - button->height() / 2 - 7 );
        button->setBackgroundPixmap( m_back );
        button->setBackgroundOrigin( ParentOrigin );
        button->setId( i );
        m_buttons.append( button );
        if ( i != TRASH )
            button->setToggleButton( true );
        x += button->width() + 6;
    }
    if ( m_paper == PAPER ) {
        NSSPushButton *button = new NSSPushButton( QPixmap( NSS_PIC( "close.png" ) ), QPixmap( NSS_PIC( "close_hit.png" ) ), this );
        connect( button, SIGNAL( play(int) ), this, SLOT( selectedItem(int) ) );
        button->move( 300 - button->width(), height() - 1 - m_barHeight / 2 - button->height() / 2 - 7 );
        button->setBackgroundPixmap( m_back );
        button->setBackgroundOrigin( ParentOrigin );
        button->setId( CLOSE );
        m_buttons.append( button );
    }
    else {
        NSSPushButton *button = new NSSPushButton( QPixmap( NSS_PIC( "complete.png" ) ), QPixmap( NSS_PIC( "complete_hit.png" ) ), this );
        connect( button, SIGNAL( play(int) ), this, SLOT( selectedItem(int) ) );
        button->move( 300 - button->width(), height() - 1 - m_barHeight / 2 - button->height() / 2 - 7 );
        button->setBackgroundPixmap( m_back );
        button->setBackgroundOrigin( ParentOrigin );
        button->setId( CLOSE );
        m_buttons.append( button );
        if ( m_paper == BIG ) {
            NSSPushButton *button = new NSSPushButton( QPixmap( NSS_PIC( "addlong.png" ) ), QPixmap( NSS_PIC( "addlong_hit.png" ) ), this );
            connect( button, SIGNAL( play(int) ), this, SLOT( selectedItem(int) ) );
            button->move( x, height() - 1 - m_barHeight / 2 - button->height() / 2 - 7 );
            button->setBackgroundPixmap( m_back );
            button->setBackgroundOrigin( ParentOrigin );
            button->setId( ADDLONG );
            m_buttons.append( button );
            m_pScrollBar = new QScrollBar( QScrollBar::Vertical, this );
            m_pScrollBar->setGeometry( 293, m_y, 16, m_height );
            m_pScrollBar->setLineStep( 20 );
            m_pScrollBar->setPageStep( m_height );
            connect( m_pScrollBar, SIGNAL( valueChanged(int) ), this, SLOT( ScrollbarValChange(int) ) );
            m_pScrollBar->hide();
        }
    }
    m_pen = BLACK;
    m_drawPen = QPen( black, 3 );
    m_bPressed = false;
    selectedItem( m_pen );
    setBackgroundPixmap( m_back );
}

void NSSManuscriptDlg::ScrollbarValChange( int )
{
    repaint( m_x, m_y, m_width, m_height );
}

// An empty picture one can see through.
QPixmap NSSManuscriptDlg::createTransferPixmap( int w, int h )
{
    QImage image( w, h, 32 );
    image.setAlphaBuffer( true );
    // vendor: the first point is not quite clear, so the picture keeps its alpha channel
    char pixel[4] = { 0xff, 0xff, 0xff, 0x01 };
    memcpy( image.bits(), pixel, 4 );
    memset( image.bits() + 4, 0, w * h * 4 - 4 );
    QPixmap pm;
    pm.convertFromImage( image, 4 );
    return pm;
}

void NSSManuscriptDlg::paintEvent( QPaintEvent *e )
{
    QRect r = e->rect();
    QPainter p( this );
    r = QRect( m_x, m_y, m_width, m_height ) & r;
    int y = r.y();
    if ( m_pScrollBar && m_pScrollBar->isVisible() )
        y += m_pScrollBar->value();
    p.drawTiledPixmap( r.x(), r.y(), r.width(), r.height(), m_answer, r.x() - m_x, y - m_y );
}

void NSSManuscriptDlg::mousePressEvent( QMouseEvent *e )
{
    if ( e->button() & LeftButton && m_bDraw ) {
        m_bPressed = false;
        if ( e->x() >= m_x && e->x() < m_x + m_width && e->y() >= m_y && e->y() < m_y + m_height ) {
            m_bPressed = true;
            m_last = e->pos();
        }
    }
}

void NSSManuscriptDlg::mouseMoveEvent( QMouseEvent *e )
{
    if ( ( e->state() & LeftButton ) && m_bDraw ) {
        if ( e->x() >= m_x && e->x() < m_x + m_width && e->y() >= m_y && e->y() < m_y + m_height ) {
            if ( !m_bPressed ) {
                m_bPressed = true;
                m_last = e->pos();
                return;
            }
            if ( m_pen == BLACK || m_pen == RED ) {
                m_bChanged = true;
                QPoint from = m_last;
                QPoint to = e->pos();
                if ( m_pScrollBar && m_pScrollBar->isVisible() ) {
                    from.setY( from.y() + m_pScrollBar->value() );
                    to.setY( to.y() + m_pScrollBar->value() );
                }
                QPainter p( &m_answer );
                p.save();
                p.translate( -m_x, -m_y );
                p.setPen( m_drawPen );
                p.drawLine( from.x(), from.y(), to.x(), to.y() );
                p.restore();
                p.end();
                QRect r( m_last, e->pos() );
                r = r.normalize();
                r.setWidth( r.width() + 2 );
                r.setHeight( r.height() + 2 );
                update( r.x() - 2, r.y() - 2, r.width() + 4, r.height() + 4 );
            }
            else if ( m_pen == RUBBER ) {
                m_bChanged = true;
                QPoint from = m_last;
                QPoint to = e->pos();
                if ( m_pScrollBar && m_pScrollBar->isVisible() ) {
                    from.setY( from.y() + m_pScrollBar->value() );
                    to.setY( to.y() + m_pScrollBar->value() );
                }
                from.setX( from.x() - m_x );
                to.setX( to.x() - m_x );
                from.setY( from.y() - m_y );
                to.setY( to.y() - m_y );
                QRect r( from, to );
                r = r.normalize();
                r.setX( r.x() - 4 );
                r.setY( r.y() - 4 );
                r.setWidth( r.width() + 8 );
                r.setHeight( r.height() + 8 );
                bitBlt( &m_answer, r.x(), r.y(), &m_empty, r.x(), r.y(), r.width(), r.height() );
                QRect r1( m_last, e->pos() );
                r1 = r1.normalize();
                r1.setX( r1.x() - 4 );
                r1.setY( r1.y() - 4 );
                r1.setWidth( r1.width() + 8 );
                r1.setHeight( r1.height() + 8 );
                update( r1 );
            }
            m_last = e->pos();
        }
    }
}

void NSSManuscriptDlg::mouseReleaseEvent( QMouseEvent *e )
{
    if ( e->button() & LeftButton && m_bDraw )
        m_bPressed = false;
}

bool NSSManuscriptDlg::eventFilter( QObject *o, QEvent *e )
{
    if ( o == this ) {
        if ( e->type() == QEvent::WindowDeactivate )
            releaseKeyboard();
        else if ( e->type() == QEvent::WindowActivate )
            grabKeyboard();
    }
    return QObject::eventFilter( o, e );
}

void NSSManuscriptDlg::setAnswer( const QPixmap &answer )
{
    if ( answer.isNull() )
        return;
    m_answer = answer;
    if ( m_answer.size() != m_empty.size() )
        m_empty = createTransferPixmap( m_answer.width(), m_answer.height() );
    if ( m_answer.height() > m_height ) {
        if ( m_pScrollBar ) {
            m_pScrollBar->show();
            m_pScrollBar->setMaxValue( m_answer.height() - m_height );
            m_pScrollBar->setMinValue( 0 );
        }
    }
    else if ( m_pScrollBar )
        m_pScrollBar->hide();
    repaint( m_x, m_y, m_answer.width(), m_answer.height() );
}

// The pens, the rubber and the longer paper; closing always works
void NSSManuscriptDlg::setDrawEnabled( bool on )
{
    m_bDraw = on;
    for ( uint i = 0; i < m_buttons.count() && i < CLOSE; i++ )
        m_buttons.at( i )->setEnabled( on );
    if ( m_buttons.count() > ADDLONG )
        m_buttons.at( ADDLONG )->setEnabled( on );
}

void NSSManuscriptDlg::keyPressEvent( QKeyEvent *e )
{
    if ( e->key() == Key_Up ) {
        if ( m_pScrollBar && m_pScrollBar->isVisible() )
            m_pScrollBar->setValue( m_pScrollBar->value() - m_pScrollBar->pageStep() );
    }
    else if ( e->key() == Key_Down ) {
        if ( m_pScrollBar && m_pScrollBar->isVisible() )
            m_pScrollBar->setValue( m_pScrollBar->value() + m_pScrollBar->pageStep() );
    }
    else if ( e->key() == Key_Escape || e->key() == Key_Enter )
        close();
}

void NSSManuscriptDlg::selectedItem( int id )
{
    if ( id >= 0 && id < TRASH ) {
        for ( int i = 0; i < TRASH; i++ ) {
            if ( i == id )
                m_buttons.at( i )->setOn( true );
            else
                m_buttons.at( i )->setOn( false );
        }
    }
    switch ( id ) {
    case ADDLONG:
        if ( m_answer.height() < 1024 ) {
            m_bChanged = true;
            int h = m_answer.height() + 100;
            if ( h > 1024 )
                h = 1024;
            QPixmap longer = createTransferPixmap( m_width, h );
            m_empty = longer;
            if ( m_pScrollBar && !m_pScrollBar->isVisible() ) {
                m_pScrollBar->setMinValue( 0 );
                m_pScrollBar->setValue( 0 );
                m_pScrollBar->show();
            }
            bitBlt( &longer, 0, 0, &m_answer, 0, 0, m_answer.width(), m_answer.height() );
            m_answer = longer;
            m_pScrollBar->setMaxValue( longer.height() - m_height );
        }
        break;
    case BLACK:
        if ( m_pen != BLACK ) {
            m_drawPen.setColor( black );
            m_pen = BLACK;
        }
        break;
    case CLOSE:
        close();
        break;
    case TRASH:
        if ( m_bChanged ) {
            m_answer = createTransferPixmap( m_width, m_height );
            m_empty = m_answer;
            if ( m_pScrollBar && m_pScrollBar->isVisible() )
                m_pScrollBar->hide();
            repaint( m_x, m_y, m_width, m_height );
            m_bChanged = false;
        }
        break;
    case RUBBER:
        m_pen = RUBBER;
        break;
    case RED:
        if ( m_pen != RED ) {
            m_drawPen.setColor( red );
            m_pen = RED;
        }
        break;
    }
}
