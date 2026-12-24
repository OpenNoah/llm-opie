#include "nspinbox.h"

NSpinBox::NSpinBox( QWidget *parent, const char *name )
    : QSpinBox( parent, name )
{
}

NSpinBox::NSpinBox( int min, int max, int step, QWidget *parent, const char *name )
    : QSpinBox( min, max, step, parent, name )
{
}

NSpinBox::~NSpinBox()
{
}

QLineEdit *NSpinBox::LineEditor() const
{
    return editor();
}

QString NSpinBox::mapValueToText( int value )
{
    QString s = QString::number( value );
    if ( value < 10 )
        s.insert( 0, '0' );
    return s;
}
