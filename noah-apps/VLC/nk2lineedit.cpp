#ifdef NK2_RTX
#include <stdio.h>
#endif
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
#ifdef NK2_RTX
    printf(">>>>^@^<<<<key:%d\n", e->key());
    if (e->key() == Qt::Key_Menu || e->key() == Qt::Key_F3 || e->key() == Qt::Key_F4
        || e->key() == Qt::Key_F2)
        return;
#endif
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

