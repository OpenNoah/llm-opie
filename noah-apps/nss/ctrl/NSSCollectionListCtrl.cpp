#include <stdlib.h>
#include <qlayout.h>
#include "NSSCollectionListCtrl.h"
#include "NSSPublic.h"

NSSQTableItem::NSSQTableItem( QTable *table, EditType et, const QString &text )
    : QTableItem( table, et, text )
{
    m_align = -1;
}

NSSQTableItem::NSSQTableItem( QTable *table, EditType et, const QString &text, const QPixmap &pm )
    : QTableItem( table, et, text, pm )
{
    m_align = -1;
}

NSSQTableItem::~NSSQTableItem()
{
}

int NSSQTableItem::alignment() const
{
    if ( m_align < 0 )
        return QTableItem::alignment();
    return m_align;
}

void NSSQTable::drawContents( QPainter *p, int cx, int cy, int cw, int ch )
{
    QTable::drawContents( p, cx, cy, cw, ch );
}

void NSSQTable::setText( int row, int col, const QString &text )
{
    QTableItem *old = item( row, col );
    if ( old ) {
        old->setText( text );
        updateCell( row, col );
    }
    else {
        NSSQTableItem *cell = new NSSQTableItem( this, QTableItem::OnTyping, text, QPixmap() );
        cell->setAlignment( m_pAligns[col] );
        setItem( row, col, cell );
    }
}

void NSSQTable::setPixmap( int row, int col, const QPixmap &pm )
{
    QTableItem *old = item( row, col );
    if ( old ) {
        old->setPixmap( pm );
        updateCell( row, col );
    }
    else {
        NSSQTableItem *cell = new NSSQTableItem( this, QTableItem::OnTyping, QString::null, pm );
        cell->setAlignment( m_pAligns[col] );
        setItem( row, col, cell );
    }
}

NSSCollectionListCtrl::NSSCollectionListCtrl( QWidget *parent, const char *name )
    : QFrame( parent, name ), m_pAll( 0 ), m_sortCol( -1 ), m_onlySortCol( -1 ), m_rowHeight( 36 )
{
    m_upPixmap.load( NSS_PIC( "bookmark_up.png" ) );
    m_downPixmap.load( NSS_PIC( "bookmark_down.png" ) );
    m_rowHeight = 36;
    initUI();
}

NSSCollectionListCtrl::~NSSCollectionListCtrl()
{
}

void NSSCollectionListCtrl::initUI()
{
    setFrameStyle( NoFrame );
    m_pTitle = new NSSQTable( this );
    m_pTitle->horizontalHeader()->hide();
    m_pTitle->verticalHeader()->hide();
    m_pTitle->setLeftMargin( 0 );
    m_pTitle->setTopMargin( 0 );
    m_pTitle->setSelectionMode( QTable::NoSelection );
    m_pTitle->setVScrollBarMode( QScrollView::AlwaysOff );
    m_pTitle->setHScrollBarMode( QScrollView::AlwaysOff );
    connect( m_pTitle, SIGNAL( clicked ( int , int , int , const QPoint & ) ), this, SLOT( sort(int, int, int) ) );
    m_pTitle->setNumRows( 1 );
    m_pTitle->setRowHeight( 0, 36 );
    m_pTitle->setColumnMovingEnabled( false );
    m_pTitle->setRowMovingEnabled( false );
    m_pTitle->setFixedHeight( 36 );
    m_pTable = new NSSQTable( this );
    m_pTable->horizontalHeader()->hide();
    m_pTable->verticalHeader()->hide();
    m_pTable->setLeftMargin( 0 );
    m_pTable->setTopMargin( 0 );
    m_pTable->setSelectionMode( QTable::NoSelection );
    m_pTable->setVScrollBarMode( QScrollView::AlwaysOff );
    m_pTable->setHScrollBarMode( QScrollView::AlwaysOff );
    m_pTable->setColumnMovingEnabled( false );
    m_pTable->setRowMovingEnabled( false );
    QVBoxLayout *layout = new QVBoxLayout( this );
    layout->addWidget( m_pTitle );
    layout->addWidget( m_pTable );
}

int NSSCollectionListCtrl::getCheckboxW()
{
    return CHECKBOX_WIDTH;
}

// RE: not called.
void NSSCollectionListCtrl::setTitleColAlignment( int col, int align )
{
    m_pTitle->setColAlignment( col + 1, align );
}

void NSSCollectionListCtrl::setItemColAlignment( int col, int align )
{
    m_pTable->setColAlignment( col + 1, align );
}

void NSSCollectionListCtrl::setTitleColor( const QColor &back, const QColor &text )
{
    QPalette pal = m_pTitle->palette();
    pal.setColor( QColorGroup::Base, back );
    pal.setColor( QColorGroup::Text, text );
    pal.setColor( QColorGroup::Foreground, pal.color( QPalette::Normal, QColorGroup::Midlight ) );
    m_pTitle->setPalette( pal );
    m_titleColor = back;
    if ( m_pAll )
        m_pAll->setBackgroundColor( m_titleColor );
}

void NSSCollectionListCtrl::setItemColor( const QColor &back, const QColor &text )
{
    QPalette pal = m_pTable->palette();
    pal.setColor( QColorGroup::Base, back );
    pal.setColor( QColorGroup::Text, text );
    pal.setColor( QColorGroup::Foreground, QColor( 214, 214, 214 ) );
    pal.setColor( QColorGroup::Midlight, QColor( 214, 214, 214 ) );
    m_pTable->setPalette( pal );
    m_itemColor = back;
}

// A click on the title; the second one on the same column turns the order round.
void NSSCollectionListCtrl::sort( int, int col, int button )
{
    if ( col != 0 && ( m_onlySortCol == -1 || col == m_onlySortCol + 1 ) && button == LeftButton ) {
        if ( col == m_sortCol ) {
            m_bAscending = !m_bAscending;
            m_pTable->sortColumn( col, m_bAscending, true );
            m_pTitle->setPixmap( 0, col, m_bAscending ? m_upPixmap : m_downPixmap );
        }
        else {
            m_bAscending = true;
            m_pTable->sortColumn( col, true, true );
            m_pTitle->setPixmap( 0, col, m_bAscending ? m_upPixmap : m_downPixmap );
            if ( m_sortCol != -1 )
                m_pTitle->setPixmap( 0, m_sortCol, QPixmap() );
            m_sortCol = col;
        }
    }
}

void NSSCollectionListCtrl::clear()
{
    for ( int i = 0; i < m_pTable->numRows(); i++ )
        m_pTable->clearCellWidget( i, 0 );
    m_pTable->setNumRows( 0 );
    m_boxes.clear();
}

void NSSCollectionListCtrl::setRowsCount( int rows )
{
    clear();
    m_pTable->setNumRows( rows );
    for ( int i = 0; i < rows; i++ )
        m_pTable->setRowHeight( i, m_rowHeight );
    for ( int i = 1; i < m_pTitle->numCols(); i++ )
        m_pTitle->setPixmap( 0, i, QPixmap() );
}

void NSSCollectionListCtrl::setTileText( int col, const QString &text )
{
    if ( m_pTitle->numRows() != 1 ) {
        m_pTitle->setNumRows( 1 );
        m_pTitle->setRowHeight( 0, 36 );
    }
    m_pTitle->setText( 0, col + 1, text );
}

// RE: not called.
void NSSCollectionListCtrl::setTileText( const QStringList &texts )
{
    if ( m_pTitle->numRows() != 1 ) {
        m_pTitle->setNumRows( 1 );
        m_pTitle->setRowHeight( 0, 36 );
    }
    for ( int i = 0; i < m_pTitle->numCols(); i++ ) {
        if ( i >= (int)texts.count() )
            break;
        m_pTitle->setText( 0, i + 1, texts[i] );
    }
}

void NSSCollectionListCtrl::setColumnCount( int cols, int *widths )
{
    m_pTitle->setNumCols( cols + 1 );
    m_pTable->setNumCols( cols + 1 );
    m_pTitle->setColumnWidth( 0, CHECKBOX_WIDTH );
    m_pTable->setColumnWidth( 0, CHECKBOX_WIDTH );
    for ( int i = 0; i < cols; i++ ) {
        m_pTitle->setColumnWidth( i + 1, widths[i] );
        m_pTable->setColumnWidth( i + 1, widths[i] );
    }
    if ( !m_pAll ) {
        m_pAll = new NSSQCheckBox( -1, this );
        connect( m_pAll, SIGNAL( clicked() ), this, SLOT( selectAll() ) );
        m_pTitle->setCellWidget( 0, 0, m_pAll );
        m_pAll->setBackgroundColor( m_titleColor );
    }
}

NSSQCheckBox *NSSCollectionListCtrl::createNSSQCheckBox( int id )
{
    NSSQCheckBox *box = new NSSQCheckBox( id, this );
    return box;
}

void NSSCollectionListCtrl::resizeEvent( QResizeEvent *e )
{
    QFrame::resizeEvent( e );
}

// Four rows on a page
int NSSCollectionListCtrl::getRowsPerPage()
{
    m_rowHeight = ( height() - m_pTitle->height() ) / 4;
    return 4;
}

void NSSCollectionListCtrl::setItemCheched( int row, bool on )
{
    if ( row >= 0 && row < (int)m_boxes.count() )
        m_boxes.at( row )->setChecked( on );
}

void NSSCollectionListCtrl::selectAll()
{
    for ( NSSQCheckBox *box = m_boxes.first(); box; box = m_boxes.next() )
        box->setChecked( m_pAll->isChecked() );
}

void NSSCollectionListCtrl::checkBoxClicked()
{
    bool all = true;
    for ( NSSQCheckBox *box = m_boxes.first(); box; box = m_boxes.next() ) {
        if ( !box->isChecked() ) {
            all = false;
            break;
        }
    }
    if ( m_boxes.isEmpty() )
        m_pAll->setChecked( false );
    else
        m_pAll->setChecked( all );
}

// RE: not called.
void NSSCollectionListCtrl::setAllCheched( bool on )
{
    m_pAll->setChecked( on );
    selectAll();
}

// RE: not called.
void NSSCollectionListCtrl::insertItem( int id, int row, int col, QWidget *widget )
{
    m_pAll->setChecked( false );
    if ( row >= 0 && row <= m_pTable->numRows() ) {
        m_bAscending = true;
        if ( (int)m_boxes.count() < row + 1 ) {
            NSSQCheckBox *box = createNSSQCheckBox( id );
            m_pTable->setCellWidget( row, 0, box );
            m_boxes.append( box );
            box->setBackgroundColor( m_itemColor );
            connect( box, SIGNAL( clicked() ), this, SLOT( checkBoxClicked() ) );
        }
        m_pTable->setCellWidget( row, col + 1, widget );
    }
}

void NSSCollectionListCtrl::insertItem( int id, int row, int col, const QPixmap &pm )
{
    m_pAll->setChecked( false );
    if ( row >= 0 && row <= m_pTable->numRows() ) {
        m_bAscending = true;
        if ( (int)m_boxes.count() < row + 1 ) {
            NSSQCheckBox *box = createNSSQCheckBox( id );
            m_pTable->setCellWidget( row, 0, box );
            m_boxes.append( box );
            box->setBackgroundColor( m_itemColor );
            connect( box, SIGNAL( clicked() ), this, SLOT( checkBoxClicked() ) );
        }
        m_pTable->setPixmap( row, col + 1, pm );
    }
}

// RE: not called.
void NSSCollectionListCtrl::insertItem( int id, int row, int col, const QString &text )
{
    m_pAll->setChecked( false );
    if ( row >= 0 && row <= m_pTable->numRows() ) {
        m_bAscending = true;
        if ( (int)m_boxes.count() < row + 1 ) {
            NSSQCheckBox *box = createNSSQCheckBox( id );
            m_pTable->setCellWidget( row, 0, box );
            m_boxes.append( box );
            box->setBackgroundColor( m_itemColor );
            connect( box, SIGNAL( clicked() ), this, SLOT( checkBoxClicked() ) );
        }
        m_pTable->setText( row, col + 1, NSSPublic::getShortString( text, m_pTable->columnWidth( col + 1 ), m_pTable->font() ) );
    }
}

QValueList<int> NSSCollectionListCtrl::getSelected()
{
    QValueList<int> list;
    for ( NSSQCheckBox *box = m_boxes.first(); box; box = m_boxes.next() ) {
        if ( box->isChecked() && box->id() != -1 )
            list.append( box->id() );
    }
    return list;
}
