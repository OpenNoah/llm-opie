// A line for digits only.
#include "mylineedit.h"
#include "myvalidator.h"

MyLineEdit::MyLineEdit(QWidget *parent)
    : QLineEdit(parent)
{
    setFrame(FALSE);
    setDefInputMethods(2, 0);
    m_validator = new MyValidator(0, 9, this);
    setValidator(m_validator);
}

MyLineEdit::~MyLineEdit()
{
    delete m_validator;
    m_validator = 0;
}
