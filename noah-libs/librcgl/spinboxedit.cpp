#include <qapplication.h>
#include <qbitmap.h>
#include <qfontmetrics.h>
#include <qlineedit.h>
#include <qpainter.h>
#include <qpushbutton.h>
#include <qstyle.h>
#include <qwmatrix.h>
#include "nspinbox.h"

SpinBoxEdit::SpinBoxEdit( QWidget *parent, char *name )
    : QFrame( parent, name )
{
    init();
}

SpinBoxEdit::~SpinBoxEdit()
{
    delete m_up;
    delete m_down;
    delete m_edit;
}

void SpinBoxEdit::init()
{
    m_up = new QPushButton( this, "up" );
    m_up->setFocusPolicy( QWidget::NoFocus );
    m_up->setAutoDefault( FALSE );
    m_up->setAutoRepeat( TRUE );

    m_down = new QPushButton( this, "down" );
    m_down->setFocusPolicy( QWidget::NoFocus );
    m_down->setAutoDefault( FALSE );
    m_down->setAutoRepeat( TRUE );

    m_edit = new QLineEdit( this, "line editor" );
    m_edit->setFrame( FALSE );
    setFocusProxy( m_edit );
    setFocusPolicy( StrongFocus );
    m_edit->setReadOnly( TRUE );
    m_edit->setMaxLength( 10 );
    m_edit->installEventFilter( this );

    if ( style() == WindowsStyle )
        setFrameStyle( WinPanel | Sunken );
    else
        setFrameStyle( Panel | Sunken );
    setLineWidth( 2 );

    setPalettePropagation( AllChildren );
    setFontPropagation( AllChildren );

    setSizePolicy( QSizePolicy( QSizePolicy::Minimum, QSizePolicy::Fixed ) );

    connect( m_up, SIGNAL(clicked()), this, SLOT(UpActivated()) );
    connect( m_down, SIGNAL(clicked()), this, SLOT(DownActivated()) );
}

QSize SpinBoxEdit::sizeHint() const
{
    constPolish();
    QFontMetrics fm = fontMetrics();
    int h = fm.height();
    if ( h < 12 )
        h = 12;
    int w = 120;
    QSize r( h * style().pixelMetric( QStyle::SpinBoxButtonScale )
             + style().pixelMetric( QStyle::SpinBoxHMargin )
             + w,
             frameWidth() * 2
             + style().pixelMetric( QStyle::SpinBoxVMargin )
             + h );
    return r.expandedTo( QApplication::globalStrut() );
}

QSizePolicy SpinBoxEdit::sizePolicy() const
{
    return QWidget::sizePolicy();
}

void SpinBoxEdit::UpActivated()
{
    emit UpOrDown( TRUE );
}

void SpinBoxEdit::DownActivated()
{
    emit UpOrDown( FALSE );
}

void SpinBoxEdit::resizeEvent( QResizeEvent * )
{
    arrangeWidgets();
}

void SpinBoxEdit::arrangeWidgets()
{
    if ( !m_up || !m_down )
        return;

    QSize bs;
    if ( style() == WindowsStyle )
        bs.setHeight( height() / 2 - frameWidth() );
    else
        bs.setHeight( height() / 2 );
    if ( bs.height() < 8 )
        bs.setHeight( 8 );
    bs.setWidth( bs.height() * 8 / 5 );
    if ( style() == WindowsStyle )
        setFrameRect( QRect( 0, 0, 0, 0 ) );
    else
        setFrameRect( QRect( 0, 0, width() - bs.width(), height() ) );

    if ( m_up->size() != bs || m_down->size() != bs ) {
        m_up->resize( bs );
        m_down->resize( bs );
        updateButtonSymbols();
    }

    int y = style() == WindowsStyle ? frameWidth() : 0;
    int x = width() - y - bs.width();
    m_up->move( x, y );
    m_down->move( x, height() - y - m_up->height() );
    if ( style() == WindowsStyle )
        m_edit->setGeometry( frameWidth(), frameWidth(),
                             x - frameWidth(), height() - 2 * frameWidth() );
    else
        m_edit->setGeometry( contentsRect() );
}

void SpinBoxEdit::updateButtonSymbols()
{
    QBitmap upBm;
    QBitmap dnBm;
    QPainter p;

    int w = m_down->width() - 4;
    if ( w < 3 )
        return;
    else if ( !( w & 1 ) )
        w--;
    w -= ( w / 7 ) * 2;
    int h = w / 2 + 2;
    dnBm.resize( w, h );
    p.begin( &dnBm );
    p.eraseRect( 0, 0, w, h );
    QPointArray a;
    a.setPoints( 3, 0, 1, w - 1, 1, h - 2, h - 1 );
    p.setBrush( color1 );
    p.drawPolygon( a );
    p.end();
    QWMatrix wm;
    wm.scale( 1, -1 );
    upBm = dnBm.xForm( wm );
    m_down->setPixmap( dnBm );
    m_up->setPixmap( upBm );
}

void SpinBoxEdit::styleChange( QStyle &old )
{
    if ( style() == WindowsStyle )
        setFrameStyle( WinPanel | Sunken );
    else
        setFrameStyle( Panel | Sunken );
    arrangeWidgets();
    QWidget::styleChange( old );
}
