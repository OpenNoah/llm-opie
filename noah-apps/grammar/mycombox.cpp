// MYComBox (see mycombox.h).

#include "mycombox.h"

MYComBox::MYComBox(QWidget *parent, const char *name)
    : QComboBox(parent, name)
{
}

MYComBox::~MYComBox()
{
}

void MYComBox::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Enter || e->key() == Key_Return)
        emit presseEnter();
    else
        QComboBox::keyPressEvent(e);
}
