// Letters and digits only.
#ifndef LINEVALIDATOR_H
#define LINEVALIDATOR_H

#include <qvalidator.h>

namespace lineValidator {

class MyValidator : public QValidator
{
public:
    MyValidator( QWidget *parent );
    ~MyValidator();
    State validate( QString &text, int &pos ) const;
};

}

#endif
