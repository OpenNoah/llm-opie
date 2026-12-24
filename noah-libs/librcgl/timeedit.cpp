#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qregexp.h>
#include "timeedit.h"

TimeEditor::TimeEditor( QWidget *parent, const char *name )
    : QWidget( parent, name )
{
    int w = fontMetrics().maxWidth();
    m_hourLabel = new QLabel( tr( "H" ), this );
    m_hourLabel->setFixedWidth( w );
    m_hour = new NSpinBox( 0, 23, 1, this );
    m_hour->setWrapping( TRUE );
    m_hour->setFixedWidth( w + 25 );
    m_hour->LineEditor()->setDefInputMethods( 0x301f, 2 );
    connect( m_hour->LineEditor(), SIGNAL(textChanged(const QString &)),
             this, SLOT(changeHTime(const QString &)) );
    m_minuteLabel = new QLabel( tr( "M" ), this );
    m_minuteLabel->setFixedWidth( w );
    m_minute = new NSpinBox( 0, 59, 1, this );
    m_minute->setWrapping( TRUE );
    m_minute->setFixedWidth( w + 25 );
    m_minute->LineEditor()->setDefInputMethods( 0x301f, 2 );
    connect( m_minute->LineEditor(), SIGNAL(textChanged(const QString &)),
             this, SLOT(changeMTime(const QString &)) );
    m_layout = new QHBoxLayout( this );
    m_layout->setAlignment( AlignLeft );
    m_layout->setSpacing( 4 );
    m_layout->addWidget( m_hour );
    m_layout->addWidget( m_hourLabel );
    m_layout->addWidget( m_minute );
    m_layout->addWidget( m_minuteLabel );
}

TimeEditor::~TimeEditor()
{
    delete m_hour;
    delete m_hourLabel;
    delete m_minute;
    delete m_minuteLabel;
}

void TimeEditor::setTime( const MyTime &time )
{
    m_hour->setValue( time.hour() );
    m_minute->setValue( time.minute() );
}

MyTime TimeEditor::time()
{
    return MyTime( m_hour->text().toUInt(), m_minute->text().toUInt(), 0 );
}

void TimeEditor::changeHTime( const QString &text )
{
    bool ok;
    QString s = text;
    int h = s.toInt( &ok );
    if ( ok ) {
        if ( h >= 24 )
            m_hour->LineEditor()->setText( QString::number( 23 ) );
        else if ( h < 10 )
            m_hour->LineEditor()->setText( "0" + QString::number( h ) );
        else
            m_hour->LineEditor()->setText( QString::number( h ) );
    }
}

void TimeEditor::changeMTime( const QString &text )
{
    bool ok;
    QString s = text;
    int m = s.toInt( &ok );
    if ( ok ) {
        if ( m >= 60 )
            m_minute->LineEditor()->setText( QString::number( 59 ) );
        else if ( m < 10 )
            m_minute->LineEditor()->setText( "0" + QString::number( m ) );
        else
            m_minute->LineEditor()->setText( QString::number( m ) );
    }
}

TimeEdit::TimeEdit( QWidget *parent, char *name )
    : SpinBoxEdit( parent, name )
{
    init();
}

TimeEdit::~TimeEdit()
{
}

void TimeEdit::init()
{
    m_time = MyTime( QTime::currentTime() );
    m_edit->setCursorPosition( 0 );
    m_edit->setText( m_time.toString( "hh: mm: ss" ) );
    connect( this, SIGNAL(UpOrDown( bool )), this, SLOT(TimeInc(bool)) );
}

// RE: vendor bug: the time now, not the time shown
MyTime TimeEdit::time()
{
    return MyTime( QTime::currentTime() );
}

void TimeEdit::setTime( MyTime time )
{
    m_edit->setCursorPosition( 0 );
    m_time = time;
    UpdateDisplay();
}

void TimeEdit::UpdateDisplay()
{
    int pos = m_edit->cursorPosition();
    m_edit->setText( m_time.toString( "hh: mm: ss" ) );
    UpdateCursor( pos );
}

void TimeEdit::UpdateCursor( int pos )
{
    m_edit->deselect();
    m_edit->setCursorPosition( pos );
    m_edit->setSelection( pos, 1 );
}

void TimeEdit::TimeInc( bool up )
{
    int pos = m_edit->cursorPosition();
    int secs = 0;
    if ( pos >= 0 && pos <= 2 )
        secs = up ? 3600 : -3600;
    else if ( pos >= 4 && pos <= 6 )
        secs = up ? 60 : -60;
    else if ( pos >= 8 && pos <= 10 )
        secs = up ? 1 : -1;
    if ( pos == 0 || pos == 4 || pos == 8 )
        secs *= 10;
    m_time = MyTime( m_time.addSecs( secs ) );
    UpdateDisplay();
}

bool TimeEdit::eventFilter( QObject *o, QEvent *e )
{
    if ( o != m_edit )
        return FALSE;
    if ( e->type() == QEvent::FocusIn ) {
        UpdateCursor( 0 );
        return TRUE;
    }
    if ( e->type() == QEvent::MouseButtonPress || e->type() == QEvent::MouseButtonRelease
         || e->type() == QEvent::MouseButtonDblClick || e->type() == QEvent::MouseMove )
        return TRUE;
    if ( e->type() == QEvent::KeyPress ) {
        QKeyEvent *k = (QKeyEvent *)e;
        int pos = m_edit->cursorPosition();
        if ( k->key() == Key_Right ) {
            if ( pos < m_edit->maxLength() - 1 ) {
                pos++;
                if ( !m_edit->text().mid( pos, 1 ).contains( QRegExp( "[0-9]" ) ) )
                    pos += 2;
                UpdateCursor( pos );
            }
        } else if ( k->key() == Key_Left ) {
            if ( pos > 0 ) {
                pos--;
                if ( !m_edit->text().mid( pos, 1 ).contains( QRegExp( "[0-9]" ) ) )
                    pos -= 2;
                UpdateCursor( pos );
            }
        } else if ( k->key() == Key_Up )
            TimeInc( TRUE );
        else if ( k->key() == Key_Down )
            TimeInc( FALSE );
        else if ( k->text().contains( QRegExp( "[0-9]" ) ) ) {
            QString s = m_edit->text().replace( m_edit->cursorPosition(), 1, k->text() );
            s = s.replace( QRegExp( " " ), "" );
            MyTime::StringToTime( m_time, s );
            UpdateDisplay();
        }
        return TRUE;
    }
    return FALSE;
}
