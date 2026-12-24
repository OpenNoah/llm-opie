/*
 * ctsetuplabel.cpp: CTSetupLabel (see ctsetuplabel.h).
 *
 * Reconstructed from the vendor binary.
 */
#include "ctsetuplabel.h"

CTSetupLabel::CTSetupLabel(UINT32 index, QWidget *parent, const char *name, WFlags f)
    : QLabel(parent, name, f), m_index(index)
{
    initUI();
}

CTSetupLabel::~CTSetupLabel()
{
}

void CTSetupLabel::initUI()
{
    m_focus = 0;
    setFocusPolicy(StrongFocus);
    setAlignment(AlignCenter);
}

void CTSetupLabel::focusInEvent(QFocusEvent *e)
{
    if (!e)
        return;
    m_focus++;
    emit getFocus(m_index);
}

void CTSetupLabel::focusOutEvent(QFocusEvent *e)
{
    if (!e)
        return;
    m_focus = 0;
}

void CTSetupLabel::mouseReleaseEvent(QMouseEvent *e)
{
    if (!e)
        return;
    emit getFocus(m_index);
    emit mouseDoubleClicked(m_index);
}

void CTSetupLabel::mouseDoubleClickEvent(QMouseEvent *e)
{
    if (!e)
        return;
    emit mouseDoubleClicked(m_index);
}

void CTSetupLabel::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    switch (e->key()) {
    case Key_Return:
    case Key_Enter:
        emit mouseDoubleClicked(m_index);
        break;
    default:
        emit keyPressed(m_index, e);
        break;
    }
}
