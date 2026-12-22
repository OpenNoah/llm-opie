// NK2LineEdit (see nk2lineedit.h). Vendor object 4, after NK2MessageBox
// (0x4292e0..0x4296c0).

#include "nk2lineedit.h"

void NK2LineEdit::keyPressEvent(QKeyEvent *e)
{
    QLineEdit::keyPressEvent(e);
    emit keyPressed(e);
}

void NK2LineEdit::mousePressEvent(QMouseEvent *e)
{
    QLineEdit::mousePressEvent(e);
    emit clicked();
}

void NK2LineEdit::mouseDoubleClickEvent(QMouseEvent *e)
{
    QLineEdit::mouseDoubleClickEvent(e);
    emit doubleClicked();
}

void NK2LineEdit::focusOutEvent(QFocusEvent *e)
{
    QLineEdit::focusOutEvent(e);
    emit focusOut();
}

void NK2LineEdit::focusInEvent(QFocusEvent *e)
{
    QLineEdit::focusInEvent(e);
    emit focusIn();
}

NK2LineEdit::~NK2LineEdit()
{
}

NK2LineEdit::NK2LineEdit(const QString &text, QWidget *parent, const char *name)
    : QLineEdit(text, parent, name)
{
}

NK2LineEdit::NK2LineEdit(QWidget *parent, const char *name)
    : QLineEdit(parent, name)
{
}
