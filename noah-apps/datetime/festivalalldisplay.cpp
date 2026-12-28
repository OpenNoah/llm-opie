#include "festival.h"
#include "festivalalldisplay.h"
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include <qfile.h>
#include <qlayout.h>
#include <qtextstream.h>
#include <qtextview.h>

extern QString g_pPath;

static QString dataPath = "/data/datetime/festivaldata/";

FestivalAllDisplay::FestivalAllDisplay( QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar )
    : NMQDialog( parent, name, modal, f, hasTaskBar )
{
    NOAH_VIEW_SCALED( this )
    setBackgroundMode( PaletteBase );
    setCaption( tr( "全年节日" ) );
    qt_vendor_reserved = TRUE;
    setName( "jrhelp" );
    clearWFlags( WStyle_Minimize );
    setWFlags( WStyle_ContextHelp );
    m_text = new QTextView( this );
    m_text->setHScrollBarMode( QScrollView::AlwaysOff );
    QPalette pal( m_text->palette() );
    pal.setColor( QColorGroup::Highlight, m_text->colorGroup().base() );
    pal.setColor( QColorGroup::HighlightedText, m_text->colorGroup().text() );
    m_text->setPalette( pal );
    m_layout = new QVBoxLayout( this, 2 );
    m_layout->addWidget( m_text );
    showMaximized();
    displayFestivals();
}

void FestivalAllDisplay::displayFestivals()
{
    QString path = g_pPath + dataPath + QString( "festival.txt" );
    QFile file( path );
    if ( file.open( IO_ReadOnly ) ) {
        QTextStream stream( &file );
        m_text->setText( stream.read() );
        file.close();
    } else {
        qDebug( "do not open file" );
        qDebug( ( "path is :" + path ).latin1() );
    }
}

FestivalAllDisplay::~FestivalAllDisplay()
{
    delete m_text;
    m_text = 0;
}
