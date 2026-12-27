// QIntValidator::validate of Qt 2.3.10, and no spaces.
#include "myvalidator.h"
#include <qregexp.h>
#include <opie2/odebug.h>
#ifdef NOAH_HOST_PORT                   // without libopiecore2
#undef onp1000debug
#define onp1000debug Opie::Core::ondDebug()
#endif

using namespace Opie::Core;

MyValidator::MyValidator(int bottom, int top, QWidget *parent)
    : QIntValidator(bottom, top, parent)
{
    m_top = top;
    m_bottom = bottom;
}

MyValidator::~MyValidator()
{
}

QValidator::State MyValidator::validate(QString &input, int &) const
{
    #line 23 "myvalidator.cpp"
    onp1000debug << "accesse" << oendl;
    if (input.find(' ') != -1)
        return Invalid;
    QRegExp empty(QString::fromLatin1("^ *-? *$"));
    if (empty.match(input) >= 0)
        return Intermediate;
    bool ok;
    long int tmp = input.toLong(&ok);
    if (!ok)
        return Invalid;
    else if (tmp < m_bottom || tmp > m_top)
        return Intermediate;
    else
        return Acceptable;
}
