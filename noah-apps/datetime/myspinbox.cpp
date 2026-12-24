#include "myspinbox.h"
#include "mybutton.h"
#include <qlabel.h>
#include <qlineedit.h>

extern QString g_pPath;

static QString picPath = "/pics/np1000/datetime/mainwidgetpic/";

void MySpinBox::enableFocus()
{
    setFocus();
}

MySpinBox::MySpinBox( int minValue, int maxValue, int step, QWidget *parent )
    : QSpinBox( minValue, maxValue, step, parent )
{
    setFixedHeight( 26 );
    setWrapping( TRUE );
    setFrameStyle( QFrame::NoFrame );
    upButton()->hide();
    downButton()->hide();
    m_right = new MyButton( g_pPath + picPath + "right.png", g_pPath + picPath + "right_clk.png", QString::null, "", this );
    m_right->setFocusPolicy( NoFocus );
    m_left = new MyButton( g_pPath + picPath + "left.png", g_pPath + picPath + "left_clk.png", QString::null, "", this );
    m_left->setFocusPolicy( NoFocus );
    QPalette pal( palette() );
    pal.setColor( QColorGroup::Foreground, QColor( 167, 172, 176 ) );
    m_top = new QLabel( this );
    m_top->installEventFilter( this );
    m_top->setFrameStyle( QFrame::Box | QFrame::Plain );
    m_top->setPalette( pal );
    m_leftLine = new QLabel( this );
    m_leftLine->installEventFilter( this );
    m_leftLine->setFrameStyle( QFrame::Box | QFrame::Plain );
    m_leftLine->setPalette( pal );
    m_bottom = new QLabel( this );
    m_bottom->installEventFilter( this );
    m_bottom->setFrameStyle( QFrame::Box | QFrame::Plain );
    m_bottom->setPalette( pal );
    m_rightLine = new QLabel( this );
    m_rightLine->installEventFilter( this );
    m_rightLine->setFrameStyle( QFrame::Box | QFrame::Plain );
    m_rightLine->setPalette( pal );
    m_edit = editor();
    m_edit->setAlignment( AlignCenter );
    m_edit->setInputMethodEnable( FALSE );
    pal = m_edit->palette();
    pal.setColor( QColorGroup::Light, QColor( 167, 172, 176 ) );
    pal.setColor( QColorGroup::Midlight, QColor( 167, 172, 176 ) );
    pal.setColor( QColorGroup::Dark, QColor( 167, 172, 176 ) );
    pal.setColor( QColorGroup::Mid, QColor( 167, 172, 176 ) );
    pal.setColor( QColorGroup::Shadow, QColor( 167, 172, 176 ) );
    pal.setColor( QColorGroup::Base, QColor( 221, 225, 230 ) );
    pal.setColor( QColorGroup::Text, QColor( black ) );
    m_edit->setPalette( pal );
    connect( m_right, SIGNAL(clicked()), this, SLOT(enableFocus()) );
    connect( m_right, SIGNAL(clicked()), this, SLOT(stepUp()) );
    connect( m_left, SIGNAL(clicked()), this, SLOT(enableFocus()) );
    connect( m_left, SIGNAL(clicked()), this, SLOT(stepDown()) );
}

void MySpinBox::resizeEvent( QResizeEvent * )
{
    int w = width();
    int h = height();
    m_right->setGeometry( w - 25, 0, 25, 26 );
    m_left->setGeometry( 0, 0, 25, 26 );
    m_edit->setGeometry( 27, 1, w - 54, h - 2 );
    m_top->setGeometry( 26, 0, w - 52, 1 );
    m_leftLine->setGeometry( 26, 0, 1, h );
    m_bottom->setGeometry( 26, 25, w - 52, 1 );
    m_rightLine->setGeometry( w - 27, 0, 1, h );
}

MySpinBox::~MySpinBox()
{
    delete m_right;
    m_right = 0;
    delete m_left;
    m_left = 0;
    delete m_edit;
    m_edit = 0;
    delete m_top;
    m_top = 0;
    delete m_leftLine;
    m_leftLine = 0;
    delete m_bottom;
    m_bottom = 0;
    delete m_rightLine;
    m_rightLine = 0;
}

void MySpinBox::keyPressEvent( QKeyEvent *e )
{
    if ( !e )
        return;
    if ( e->key() == Key_Enter )
        updateDisplay();
    QWidget::keyPressEvent( e );
}

bool MySpinBox::eventFilter( QObject *o, QEvent *e )
{
    if ( e->type() == QEvent::MouseButtonRelease ) {
        // RE: vendor bug: the last one is not compared, so this is always true
        if ( o == m_top || o == m_leftLine || o == m_bottom || m_rightLine ) {
            qDebug( "get focus" );
            setFocus();
            return TRUE;
        } else {
            return QSpinBox::eventFilter( o, e );
        }
    }
    return QSpinBox::eventFilter( o, e );
}

void MySpinBox::focusOutEvent( QFocusEvent * )
{
    updateDisplay();
}

void MySpinBox::textChanged()
{
    updateDisplay();
}
