// MYLineEdit (see mylineedit.h).

#include "mylineedit.h"

MYLineEdit::MYLineEdit(QString text, QWidget *parent, const char *name)
    : QLineEdit(text, parent, name)
{
}

MYLineEdit::~MYLineEdit()
{
}

void MYLineEdit::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Enter || e->key() == Key_Return)
        emit presseEnter();
    else
        QLineEdit::keyPressEvent(e);
}
