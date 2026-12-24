#include "pecombobox.h"

PEComboBox::PEComboBox(QWidget *parent, const char *name)
    : QComboBox(parent, name)
{
    setEdited(FALSE);
    connect(this, SIGNAL(activated(int )), this, SLOT(toSetEdited()));
}

PEComboBox::PEComboBox(bool rw, QWidget *parent, const char *name)
    : QComboBox(rw, parent, name)
{
    setEdited(FALSE);
    connect(this, SIGNAL(activated(int )), this, SLOT(toSetEdited()));
}

PEComboBox::~PEComboBox()
{
}

void PEComboBox::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    switch (e->key()) {
    case Key_Escape:
        emit PE_ReturnPress(e->key());
        break;
    case Key_Return:
    case Key_Enter:
        popup();
        return;
    case Key_Left:
    case Key_Up:
    case Key_Right:
    case Key_Down:
        emit PE_ReturnPress(e->key());
        return;
    default:
        break;
    }
    QComboBox::keyPressEvent(e);
}

void PEComboBox::setEdited(bool edited)
{
    m_edited = edited;
}

bool PEComboBox::edited() const
{
    return m_edited;
}

void PEComboBox::toSetEdited()
{
    setEdited(TRUE);
}
