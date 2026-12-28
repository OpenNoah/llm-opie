#include "jieqidialog.h"
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include "chinesecalendar.h"
#include <qlayout.h>
#include <qtextview.h>

JieQiDialog::JieQiDialog( const QDate &date, QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar )
    : NMQDialog( parent, name, modal, f, hasTaskBar )
{
    NOAH_VIEW_SCALED( this )
    setCaption( tr( "二十四节气" ) );
    setName( "jqhelp" );
    qt_vendor_reserved = TRUE;
    clearWFlags( WStyle_Minimize );
    setWFlags( WStyle_ContextHelp );
    m_text = new QTextView( this );
    QPalette pal( m_text->palette() );
    pal.setColor( QColorGroup::Highlight, m_text->colorGroup().base() );
    pal.setColor( QColorGroup::HighlightedText, m_text->colorGroup().text() );
    m_text->setPalette( pal );
    m_layout = new QVBoxLayout( this, 2 );
    m_layout->addWidget( m_text );
    showMaximized();
    m_date = date;
    if ( m_date.isValid() ) {
        if ( m_date.year() < 1901 || m_date.year() > 2100 )
            m_text->setText( "date is out of range demanded" );
        else
            displayItems();
    } else {
        m_text->setText( "date is invalid" );
    }
}

void JieQiDialog::displayItems()
{
    QString year;
    QString month;
    QString first;
    QString second;
    QString str = QString::number( m_date.year() ) + tr( "年24节气具体时间：" ) + "\n";
    for ( int i = 1; i <= 12; i++ ) {
        if ( !m_date.setYMD( m_date.year(), i, 1 ) )
            break;
        ChineseCalendar calendar( m_date, this );
        int sectional = calendar.getSectionalTerm();
        int principle = calendar.getPrincipleTerm();
        year = QString::number( m_date.year() );
        month = QString::number( m_date.month() );
        if ( m_date.month() < 10 )
            month = "0" + month;
        first = "0" + QString::number( sectional );     // always before the 10th
        second = QString::number( principle );
        int index = m_date.month() - 1;
        str += tr( ( sectionalTermName[index] + " " + year + "年" + month + "月" + first + "日" ).latin1() ) + "\n";
        str += tr( ( principleTermName[index] + " " + year + "年" + month + "月" + second + "日" ).latin1() ) + "\n";
    }
    m_text->setText( str );
}

JieQiDialog::~JieQiDialog()
{
    delete m_text;
    m_text = 0;
}
