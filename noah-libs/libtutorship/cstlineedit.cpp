// CSTLineEdit: a line of text that shows its frame only while it has the focus (libtutorship.so).
#include "cstlineedit.h"

CSTLineEdit::CSTLineEdit(QWidget *parent, const char *name)
    : QLineEdit(parent, name)
{
    setFocusEnable(true);
    clearFocus();
    QLineEdit::setFrame(false);
}

CSTLineEdit::CSTLineEdit(const QString &text, QWidget *parent, const char *name)
    : QLineEdit(text, parent, name)
{
    setFocusEnable(true);
    clearFocus();
    QLineEdit::setFrame(false);
}

CSTLineEdit::~CSTLineEdit()
{
}

void CSTLineEdit::mouseDoubleClickEvent(QMouseEvent *)
{
    emit doubleClicked();
}

void CSTLineEdit::focusInEvent(QFocusEvent *e)
{
    if (focusEnabled) {
        QLineEdit::focusInEvent(e);
        setFrame(true);
    }
    // RE: vendor: called twice when focusEnabled is set
    QLineEdit::focusInEvent(e);
}

void CSTLineEdit::focusOutEvent(QFocusEvent *e)
{
    if (focusEnabled) {
        QLineEdit::focusOutEvent(e);
        setFrame(false);
    }
    QLineEdit::focusOutEvent(e);
}

void CSTLineEdit::setFocusEnable(bool b)
{
    focusEnabled = b;
    if (!b)
        setFrame(false);
}
