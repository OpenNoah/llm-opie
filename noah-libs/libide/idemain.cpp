#include <qheader.h>
#include <qhbox.h>
#include <qlayout.h>
#include <qpixmap.h>
#include "file.xpm"
#include "idemain.h"

IdeMain::IdeMain( QWidget *parent, const char *name, int fontSize )
    : NMQWidget( parent, name, 0, true )
{
    QVBoxLayout *layout = new QVBoxLayout( this, 0, -1, "ez_mainlayout" );
    QHBox *box = new QHBox( this );
    m_docs = 0;
    m_reserved = 0;
    m_editor = 0;
    m_build = 0;

    m_docs = new QListView( box, "listSrc" );
    m_docs->addColumn( tr( "Icon" ), 12 );
    m_docs->addColumn( tr( "Name" ), 78 );
    m_docs->setAllColumnsShowFocus( true );
    m_docs->setVScrollBarMode( QScrollView::Auto );
    m_docs->setHScrollBarMode( QScrollView::AlwaysOff );
    m_docs->setMargin( 1 );
    m_docs->setItemMargin( 1 );
    m_docs->setFont( QFont( "times", 12 ) );
    m_docs->header()->hide();
    m_docs->setFixedWidth( 90 );

    m_editor = new IdeEditor( box, "edit_main" );
    m_editor->setFont( QFont( "Courier", fontSize ) );
    layout->addWidget( box );

    m_build = new QMultiLineEdit( this, "edit_build" );
    m_build->setMaximumHeight( 75 );
    m_build->setReadOnly( true );
    m_editor->setWordWrap( QMultiLineEdit::NoWrap );
    m_build->setWordWrap( QMultiLineEdit::WidgetWidth );
    m_build->setWrapPolicy( QMultiLineEdit::Anywhere );
    layout->addWidget( m_build );
}

void IdeMain::removeDoc( IdeDoc &doc )
{
    QListViewItem *item = m_docs->firstChild();
    while ( item ) {
        if ( item->text( 6 ) == doc.getPath() ) {
            m_docs->takeItem( item );
            return;
        }
        item = item->itemBelow();
    }
}

void IdeMain::setBuildOutput( QString text, bool clear )
{
    if ( clear )
        m_build->setText( text );
    else
        m_build->append( text );
    m_build->append( "\n" );
#ifdef NOAH_HOST_PORT
    m_build->setCursorPosition( m_build->numLines() - 1, 0 );       // in view
#endif
}

void IdeMain::addDoc( IdeDoc &doc )
{
    QListViewItem *item = new QListViewItem( m_docs );
    item->setPixmap( 0, QPixmap( (const char **)file_xpm ) );
    item->setText( 1, doc.getName() );
    item->setText( 6, doc.getPath() );
#ifdef NOAH_HOST_PORT           // the list shows which file is in the editor
    m_docs->setSelected( item, true );
#endif
}

void IdeMain::setContent( IdeDoc &doc )
{
    m_editor->render( doc );
#ifdef NOAH_HOST_PORT
    for ( QListViewItem *item = m_docs->firstChild(); item; item = item->nextSibling() )
        if ( item->text( 6 ) == doc.getPath() && !item->isSelected() )
            m_docs->setSelected( item, true );
#endif
}

QString IdeMain::getContent()
{
    return m_editor->text();
}

int IdeMain::getCurLineNum()
{
    int line = 0;
    int col = 0;
    m_editor->getCursorPosition( &line, &col );
    return line + 1;
}

QMultiLineEdit *IdeMain::getBuild()
{
    return m_build;
}
