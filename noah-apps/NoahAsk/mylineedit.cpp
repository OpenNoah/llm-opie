// MyLineEdit (see mylineedit.h).

#include "mylineedit.h"

MyLineEdit::MyLineEdit(QWidget *parent, const char *name)
    : QLineEdit(parent, name)
{
    m_hint = "";
}

MyLineEdit::MyLineEdit(const QString &hint, QWidget *parent, const char *name)
    : QLineEdit(parent, name)
{
    m_hint = hint;
}

MyLineEdit::~MyLineEdit()
{
}

void MyLineEdit::setText(const QString &hint)
{
    m_hint = hint;
    QLineEdit::setText(m_hint);
}

void MyLineEdit::focusInEvent(QFocusEvent *e)
{
    if (!m_hint.isEmpty()) {
        bool ok;
        text().toUInt(&ok);
        if (!ok)
            QLineEdit::setText("");
    }
    QLineEdit::focusInEvent(e);
}

void MyLineEdit::focusOutEvent(QFocusEvent *e)
{
    if (text().isEmpty())
        QLineEdit::setText(m_hint);
    QLineEdit::focusOutEvent(e);
}

void MyLineEdit::mouseDoubleClickEvent(QMouseEvent *)
{
    emit doubleClicked();
}
