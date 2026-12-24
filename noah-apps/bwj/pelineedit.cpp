#include <qpainter.h>
#include <qpe/global.h>
#include "pelineedit.h"

PELineEdit::PELineEdit(QWidget *parent, const char *name)
    : QLineEdit(parent, name)
{
    m_hint = "";
    setFrame(FALSE);
    m_focus = FALSE;
    setInvalidedContent(FALSE);
    connect(this, SIGNAL(textChanged(const QString &)), this, SLOT(tosetInvalidedContent()));
}

PELineEdit::PELineEdit(const QString &text, QWidget *parent, const char *name)
    : QLineEdit(text, parent, name)
{
    m_hint = "";
    m_focus = FALSE;
    setFrame(FALSE);
    setInvalidedContent(FALSE);
    connect(this, SIGNAL(textChanged(const QString &)), this, SLOT(tosetInvalidedContent()));
}

PELineEdit::~PELineEdit()
{
}

void PELineEdit::focusInEvent(QFocusEvent *e)
{
    if (invalidedContent()) {
        bool edited = this->edited();
        clear();
        setEdited(edited);
    }
    m_focus = TRUE;
    QLineEdit::focusInEvent(e);
}

void PELineEdit::focusOutEvent(QFocusEvent *e)
{
    Global::hideInputMethod();
    if (text().isEmpty()) {
        bool edited = this->edited();
        setText(m_hint);
        setInvalidedContent(TRUE);
        setEdited(edited);
    }
    m_focus = FALSE;
    QLineEdit::focusOutEvent(e);
}

void PELineEdit::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    switch (e->key()) {
    case Key_Escape:
    case Key_Return:
    case Key_Enter:
    case Key_Up:
    case Key_Down:
        emit PE_ReturnPress(e->key());
        break;
    case Key_Left:
        if (cursorPosition() == 0 || isReadOnly())
            emit PE_ReturnPress(Key_Left);
        break;
    case Key_Right:
        if ((int)text().length() == cursorPosition() || isReadOnly())
            emit PE_ReturnPress(Key_Right);
        break;
    }
    QLineEdit::keyPressEvent(e);
}

void PELineEdit::paintEvent(QPaintEvent *e)
{
    QLineEdit::paintEvent(e);
    QPainter p;
    p.begin(this);
    if (m_focus)
        p.setPen(gray);
    else
        p.setPen(lightGray);
    p.drawRect(0, 0, width(), height());
    p.end();
}

bool PELineEdit::invalidedContent()
{
    return m_invalid;
}

void PELineEdit::setInvalidedContent(bool b)
{
    m_invalid = b;
}

void PELineEdit::setInvalidedText(const QString &text)
{
    m_hint = text;
    setText(m_hint);
    setInvalidedContent(TRUE);
}

void PELineEdit::tosetInvalidedContent()
{
    setInvalidedContent(FALSE);
}
