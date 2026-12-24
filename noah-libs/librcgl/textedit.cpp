#include <iostream>
#include <qpainter.h>
#include <qpe/global.h>
#include "textedit.h"

TextEdit::TextEdit( QWidget *parent, const char *name )
    : QMultiLineEdit( parent, name )
{
    setFocusPolicy( StrongFocus );
    setWordWrap( WidgetWidth );
    setWrapPolicy( Anywhere );
    setFrameShape( NoFrame );
    QFrame::setFrameStyle( Plain );
    setMargin( 4 );
    Global::setInputMethods( 0x301f );
}

TextEdit::~TextEdit()
{
}

void TextEdit::drawFrame( QPainter *p )
{
    p->setPen( QColor( 83, 130, 238 ) );
    p->drawRect( frameRect() );
}
