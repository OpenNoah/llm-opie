#include <qlayout.h>
#include "linevalidator.h"
#include "mylineedit.h"

// Longest password
int PWLENGTH = 6;

namespace myLineEdit {

MyLineEdit::MyLineEdit( QWidget *parent )
    : QFrame( parent )
{
    setBackgroundMode( PaletteBase );
    setFrameStyle( Box | Plain );
    setLineWidth( 1 );
    QPalette p = palette();
    p.setColor( QColorGroup::Foreground, QColor( 49, 87, 191 ) );
    setPalette( p );
    m_edit = new QLineEdit( this );
    m_edit->installEventFilter( this );
    m_edit->setFrame( FALSE );
    m_edit->setMaxLength( PWLENGTH );
    setFocusProxy( m_edit );
    m_validator = new lineValidator::MyValidator( this );
    m_edit->setValidator( m_validator );
    m_edit->setEchoMode( QLineEdit::Password );
    m_edit->setDefInputMethods( 3, 2 );
    m_layout = new QHBoxLayout( this, 1, 0 );
    m_layout->addWidget( m_edit );
}

MyLineEdit::~MyLineEdit()
{
    delete m_edit;
    m_edit = 0;
    delete m_layout;
    m_layout = 0;
    delete m_validator;
    m_validator = 0;
}

}
