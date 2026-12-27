#include "regeditvalidator.h"

#include <qregexp.h>

/* Makes the text upper case. */
QValidator::State RegEditValidator::validate(QString &text, int &) const
{
    text = text.upper();
    QRegExp letters(QString::fromLatin1("[A-Z]*"));
    int len;
    letters.match(text, 0, &len);
    if (len == 0 && text.length() != 0)
        return Invalid;
    if (len != text.length())
        return Invalid;
    return len == 4 ? Acceptable : Valid;
}

RegEditValidator::RegEditValidator(QWidget *parent)
    : QValidator(parent)
{
}

RegEditValidator::~RegEditValidator()
{
}
