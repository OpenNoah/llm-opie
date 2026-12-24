#include "dsmonthview.h"
#include "dsdatejudge.h"
#include <qpainter.h>
#include <qheader.h>

static QColor SELECT_COLOR( "#FFFFFF" );
static QDate NULL_DATE;         // RE: not used

void DSMonthView::paintCell( QPainter *p, int row, int col, const QRect &cr, bool selected )
{
    if ( !p )
        return;
    QTable::paintCell( p, row, col, cr, selected );
    if ( row < 0 || row >= 4 || col < 0 || col >= 3 )
        return;
    QRect rect( QPoint( 0, 0 ), cr.size() );
    INT32 month = row * 3 + col + 1;
    if ( month == m_date.month() ) {
        p->setBrush( SELECT_COLOR );
        p->setPen( colorGroup().foreground() );
        m_row = row;
        m_col = col;
        setCurrentCell( row, col );
    }
    p->setPen( colorGroup().foreground() );
    QString text = QString( "%1" ).arg( month );
    p->drawText( rect, AlignCenter, text );
}

DSMonthView::DSMonthView( QWidget *parent, const char *name )
    : QTable( parent, name )
{
    initWidgets();
    setDate( QDate::currentDate() );
}

DSMonthView::DSMonthView( const QDate &date, QWidget *parent, const char *name )
    : QTable( parent, name )
{
    initWidgets();
    setDate( date );
}

void DSMonthView::initWidgets()
{
    m_col = m_row = -1;
    setNumCols( 3 );
    setNumRows( 4 );
    horizontalHeader()->hide();
    verticalHeader()->hide();
    setTopMargin( 0 );
    setLeftMargin( 0 );
    setShowGrid( FALSE );
    setSelectionMode( (QTable::SelectionMode)2 );
    setFocusPolicy( StrongFocus );
    setFrameShape( NoFrame );
    setVScrollBarMode( AlwaysOff );
    setHScrollBarMode( AlwaysOff );
    setGridReadOnly();
    connect( this, SIGNAL(pressed(int, int, int, const QPoint &)),
             this, SLOT(procMousePressed(int, int, int, const QPoint &)) );
}

void DSMonthView::setGridReadOnly()
{
    for ( INT32 row = 0; row < 4; row++ )
        for ( INT32 col = 0; col < 3; col++ )
            setItem( row, col, new QTableItem( this, QTableItem::Never, " " ) );
}

void DSMonthView::keyPressEvent( QKeyEvent *e )
{
    if ( !e )
        return;
    switch ( e->key() ) {
    case Key_Up:
        if ( m_row <= 0 )
            setDate( addMonths( m_date, -3 ) );
        else
            changeSelection( m_row - 1, m_col );
        break;
    case Key_Down:
        if ( m_row >= 3 )
            setDate( addMonths( m_date, 3 ) );
        else
            changeSelection( m_row + 1, m_col );
        break;
    case Key_Left:
        if ( m_col <= 0 )
            setDate( addMonths( m_date, -1 ) );
        else
            changeSelection( m_row, m_col - 1 );
        break;
    case Key_Right:
        if ( m_col >= 2 )
            setDate( addMonths( m_date, 1 ) );
        else
            changeSelection( m_row, m_col + 1 );
        break;
    default:
        emit someKeyPressed( e->key() );
        break;
    }
}

DSMonthView::~DSMonthView()
{
}

void DSMonthView::decMonth()
{
    setDate( addMonths( m_date, -1 ) );
}

void DSMonthView::incMonth()
{
    setDate( addMonths( m_date, 1 ) );
}

void DSMonthView::procMousePressed( int row, int col, int, const QPoint & )
{
    changeSelection( row, col );
}

void DSMonthView::changeSelection( INT32 row, INT32 col )
{
    if ( row < 0 || row >= 4 || col < 0 || col >= 3 )
        return;
    if ( row == m_row && col == m_col )
        return;
    INT32 month = row * 3 + col + 1;
    setDate( addMonths( m_date, month - m_date.month() ) );
}

void DSMonthView::setDate( const QDate &date )
{
    if ( date == m_date )
        return;
    if ( !DSDateJudge::isValid( date ) )
        return;
    bool first = m_date.isNull();
    m_date = date;
    if ( !first ) {
        INT32 index = m_date.month() - 1;
        INT32 row = m_row;
        INT32 col = m_col;
        updateCell( index / 3, index % 3 );
        updateCell( row, col );
    }
    emit dateChanged( m_date );
}

void DSMonthView::resizeEvent( QResizeEvent *e )
{
    if ( !e )
        return;
    QTable::resizeEvent( e );
    QSize size = viewportSize( 0, 0 );
    INT32 width = size.width() / 3;
    INT32 height = size.height() / 4;
    for ( INT32 row = 0; row < 4; row++ )
        setRowHeight( row, height );
    for ( INT32 col = 0; col < 3; col++ )
        setColumnWidth( col, width );
}

bool DSMonthView::event( QEvent *e )
{
    if ( !e )
        return TRUE;
    QWidget::event( e );
    // RE: vendor quirk: the event counts as not handled
    switch ( e->type() ) {
    case QEvent::FocusIn:
        procFocusInEvent();
        break;
    case QEvent::FocusOut:
        procFocusOutEvent();
        break;
    default:
        break;
    }
    return FALSE;
}

void DSMonthView::procFocusInEvent()
{
    updateAllCell();
    emit focusIn();
}

// A day the new month does not have becomes its last day.
QDate DSMonthView::addMonths( const QDate &date, INT32 months )
{
    INT32 year = date.year();
    INT32 month = date.month() + months;
    if ( month > 0 ) {
        year += ( month - 1 ) / 12;
        month = ( month - 1 ) % 12 + 1;
    } else {
        year += month / 12 - 1;
        month = month % 12 + 12;
    }
    if ( !QDate::isValid( year, month, 1 ) )
        return date;
    QDate d = date;
    while ( !QDate::isValid( year, month, d.day() ) )
        d = d.addDays( -1 );
    d.setYMD( year, month, d.day() );
    return d;
}

void DSMonthView::procFocusOutEvent()
{
    updateAllCell();
}

void DSMonthView::updateAllCell()
{
    for ( INT32 row = 0; row < 4; row++ )
        for ( INT32 col = 0; col < 3; col++ )
            updateCell( row, col );
}

QDate DSMonthView::getDate() const
{
    return m_date;
}
