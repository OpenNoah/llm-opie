#include "nk2lineedit.h"

NK2LineEdit::NK2LineEdit(QWidget *parent, const char *name)
    : QLineEdit(parent, name)
{
}

NK2LineEdit::NK2LineEdit(const QString &text, QWidget *parent, const char *name)
    : QLineEdit(text, parent, name)
{
}

NK2LineEdit::~NK2LineEdit()
{
}

void NK2LineEdit::keyPressEvent(QKeyEvent *e)
{
    QLineEdit::keyPressEvent(e);
    keyPressed(e);
}

void NK2LineEdit::mousePressEvent(QMouseEvent *e)
{
    QLineEdit::mousePressEvent(e);
    clicked();
}

void NK2LineEdit::mouseDoubleClickEvent(QMouseEvent *e)
{
    QLineEdit::mouseDoubleClickEvent(e);
    doubleClicked();
}

void NK2LineEdit::focusInEvent(QFocusEvent *e)
{
    QLineEdit::focusInEvent(e);
    focusIn();
}

void NK2LineEdit::focusOutEvent(QFocusEvent *e)
{
    QLineEdit::focusOutEvent(e);
    focusOut();
}

