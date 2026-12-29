#include <iostream>
#include "NSSBaseLineEdit.h"
#include "NSSPublic.h"

NSSBaseLineEdit::NSSBaseLineEdit( QWidget *parent )
    : QLineEdit( parent )
{
    setFixedWidth( 60 );
    initUI();
}

NSSBaseLineEdit::~NSSBaseLineEdit()
{
}

void NSSBaseLineEdit::initUI()
{
    setBackgroundColor( white );
    QPalette pal = palette();
    pal.setColor( QColorGroup::Dark, white );
    pal.setColor( QColorGroup::Base, white );
    pal.setColor( QColorGroup::Button, white );
    pal.setColor( QColorGroup::Background, white );
    setPalette( pal );
    setInputMethodEnable( true );
}

void NSSBaseLineEdit::mousePressEvent( QMouseEvent *e )
{
    QLineEdit::mousePressEvent( e );
    emit clicked();
}
