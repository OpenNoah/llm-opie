#include "pelineeditpic.h"

PELineEditPic::PELineEditPic(QWidget *parent, const char *name)
    : QComboBox(parent, name)
{
    setEdited(FALSE);
}

PELineEditPic::PELineEditPic(bool rw, QWidget *parent, const char *name)
    : QComboBox(rw, parent, name)
{
    setEdited(FALSE);
}

PELineEditPic::~PELineEditPic()
{
}

void PELineEditPic::setEdited(bool edited)
{
    m_edited = edited;
}

bool PELineEditPic::edited() const
{
    return m_edited;
}

void PELineEditPic::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    switch (e->key()) {
    case Key_Return:
    case Key_Enter:
        popup();
        break;
    default:
        QComboBox::keyPressEvent(e);
        break;
    case Key_Escape:
    case Key_Left:
    case Key_Up:
    case Key_Right:
    case Key_Down:
        emit PE_ReturnPress(e->key());
        break;
    }
}