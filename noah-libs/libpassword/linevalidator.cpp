#include <qregexp.h>
#include "linevalidator.h"

extern int PWLENGTH;

namespace lineValidator {

MyValidator::MyValidator( QWidget *parent )
    : QValidator( parent )
{
}

MyValidator::~MyValidator()
{
}

QValidator::State MyValidator::validate( QString &text, int & ) const
{
    QRegExp exp( QString::fromLatin1( "[a-zA-Z0-9]*" ) );
    int len;
    exp.match( text, 0, &len );
    if ( len == 0 && text.length() != 0 )
        return Invalid;
    if ( len != (int)text.length() )
        return Invalid;
    return len == PWLENGTH ? Acceptable : Valid;
}

}
