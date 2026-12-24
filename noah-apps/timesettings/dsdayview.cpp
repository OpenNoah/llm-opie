#include "dsdayview.h"
#include "dsdatejudge.h"
#include <qpainter.h>
#include <qheader.h>

static QColor WEEKDAY_COLOR = Qt::black;
static QColor WEEKEND_COLOR = Qt::black;    // RE: not used, like the next one
static QColor BACK_COLOR = Qt::white;
static QColor SELECT_COLOR( 0, 0, 255 );
static QSize CELL_BORDER( 1, 1 );           // RE: not used

DSDayView::DSDayView( QWidget *parent, const char *name )
    : QTable( parent, name )
{
    initWidgets();
    setDate( QDate::currentDate() );
}

void DSDayView::procFocusOutEvent()
{
    updateAllCell();
}

void DSDayView::paintCell( QPainter *p, int row, int col, const QRect &cr, bool )
{
    if ( !p )
        return;
    if ( row < 0 || row >= 6 || col < 0 || col >= 7 )
        return;
    QPen old = p->pen();
    QRect rect( QPoint( 0, 0 ), cr.size() );
    p->eraseRect( rect );
    INT32 day = gridToDay( row, col );
    if ( day >= 0 ) {
        if ( day == m_date.day() ) {
            m_row = row;
            m_col = col;
            setCurrentCell( row, col );
            p->setPen( SELECT_COLOR );
        } else {
            p->setPen( WEEKDAY_COLOR );
        }
        p->drawText( rect, AlignCenter, QString( "%1" ).arg( day ) );
        p->setPen( old );
    }
}

DSDayView::~DSDayView()
{
}

void DSDayView::initWidgets()
{
    setPalette( QPalette( Qt::white ) );
    m_col = m_row = -1;
    setNumCols( 7 );
    setNumRows( 6 );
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

void DSDayView::setDate( const QDate &date )
{
    if ( date == m_date )
        return;
    if ( !DSDateJudge::isValid( date ) )
        return;
    bool first = m_date.isNull();
    bool newMonth = m_date.year() != date.year() || m_date.month() != date.month();
    m_date = date;
    if ( !first ) {
        if ( !newMonth ) {
            INT32 index = date.day() + getFirstWeek() - 1;
            INT32 row = m_row;
            INT32 col = m_col;
            updateCell( index / 7, index % 7 );
            updateCell( row, col );
        } else {
            updateAllCell();
        }
    }
    emit dateChanged( m_date );
}

void DSDayView::resizeEvent( QResizeEvent *e )
{
    if ( !e )
        return;
    QSize size = viewportSize( 0, 0 );
    INT32 width = size.width() / 7;
    INT32 height = size.height() / 6;
    for ( INT32 row = 0; row < 6; row++ )
        setRowHeight( row, height );
    for ( INT32 col = 0; col < 7; col++ )
        setColumnWidth( col, width );
}

void DSDayView::procFocusInEvent()
{
    updateAllCell();
    emit focusIn();
}

void DSDayView::setGridReadOnly()
{
    for ( INT32 row = 0; row < 6; row++ )
        for ( INT32 col = 0; col < 7; col++ )
            setItem( row, col, new QTableItem( this, QTableItem::Never, " " ) );
}

void DSDayView::procMousePressed( int row, int col, int, const QPoint & )
{
    qDebug( "----come here ...row=%d, col=%d\n", row, col );
    changeSelection( row, col );
}

DSDayView::DSDayView( const QDate &date, QWidget *parent, const char *name )
    : QTable( parent, name )
{
    initWidgets();
    setDate( date );
}

QDate DSDayView::getDate() const
{
    return m_date;
}

void DSDayView::keyPressEvent( QKeyEvent *e )
{
    if ( !e )
        return;
    switch ( e->key() ) {
    case Key_Up:
        if ( gridToDay( m_row - 1, m_col ) >= 0 )
            changeSelection( m_row - 1, m_col );
        else
            setDate( m_date.addDays( -7 ) );
        break;
    case Key_Down:
        if ( gridToDay( m_row + 1, m_col ) >= 0 )
            changeSelection( m_row + 1, m_col );
        else
            setDate( m_date.addDays( 7 ) );
        break;
    case Key_Left:
        if ( gridToDay( m_row, m_col - 1 ) >= 0 )
            changeSelection( m_row, m_col - 1 );
        else
            setDate( m_date.addDays( -1 ) );
        break;
    case Key_Right:
        if ( gridToDay( m_row, m_col + 1 ) >= 0 )
            changeSelection( m_row, m_col + 1 );
        else
            setDate( m_date.addDays( 1 ) );
        break;
    default:
        emit someKeyPressed( e->key() );
        break;
    }
}

bool DSDayView::event( QEvent *e )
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

// The column of the first day of the month: 0 = Sunday.
INT32 DSDayView::getFirstWeek()
{
    QDate first( m_date.year(), m_date.month(), 1 );
    INT32 week = first.dayOfWeek();
    return week == 7 ? 0 : week;
}

void DSDayView::decDay()
{
    setDate( m_date.addDays( -1 ) );
}

void DSDayView::incDay()
{
    setDate( m_date.addDays( 1 ) );
}

// No frame around the date
void DSDayView::paintFocus( QPainter *, const QRect & )
{
}

void DSDayView::updateAllCell()
{
    for ( INT32 row = 0; row < 6; row++ )
        for ( INT32 col = 0; col < 7; col++ )
            updateCell( row, col );
}

// -1: an empty cell
INT32 DSDayView::gridToDay( INT32 row, INT32 col )
{
    if ( row < 0 || row >= 6 || col < 0 || col >= 7 )
        return -1;
    INT32 day = row * 7 + col - getFirstWeek() + 1;
    if ( day <= 0 || day > m_date.daysInMonth() )
        return -1;
    return day;
}

void DSDayView::changeSelection( INT32 row, INT32 col )
{
    if ( row < 0 || row >= 6 || col < 0 || col >= 7 )
        return;
    if ( row == m_row && col == m_col )
        return;
    INT32 day = gridToDay( row, col );
    if ( day < 0 )
        return;
    setDate( m_date.addDays( day - m_date.day() ) );
}
