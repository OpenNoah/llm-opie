// ISBNValidator (see isbnvalidator.h).

#include "isbnvalidator.h"

ISBNValidator::ISBNValidator(QWidget *parent, char *name)
    : QValidator(parent, name)
{
}

ISBNValidator::~ISBNValidator()
{
}

QValidator::State ISBNValidator::validate(QString &text, int &pos) const
{
    int i = pos - 1;
    if (pos > 0) {
        char c = ((const QString &)text).at(i);
        if (!(c >= '0' && c <= '9') && c != 'X' && c != '-') {
            pos = i;
            text.remove(i, 1);
        }
    }
    return Acceptable;
}
