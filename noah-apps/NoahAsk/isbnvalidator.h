// ISBNValidator: lets digits, 'X' and '-' through.

#ifndef ISBNVALIDATOR_H
#define ISBNVALIDATOR_H

#include <qvalidator.h>

class ISBNValidator : public QValidator
{
    Q_OBJECT
public:
    ISBNValidator(QWidget *parent = 0, char *name = 0);
    ~ISBNValidator();

    virtual State validate(QString &text, int &pos) const;
};

#endif
