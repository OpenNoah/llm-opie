/* Four capital letters */
#ifndef REGEDITVALIDATOR_H
#define REGEDITVALIDATOR_H

#include <qvalidator.h>

class RegEditValidator : public QValidator
{
public:
    RegEditValidator(QWidget *parent);
    ~RegEditValidator();

    State validate(QString &text, int &pos) const;
};

#endif
