#include "reginputedit.h"
#include "regeditvalidator.h"

#include <qapplication.h>

void CRegInputEdit::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Backspace) {
        if (cursorPosition() != 0) {
            QLineEdit::keyPressEvent(e);
            return;
        }
        if (m_prev) {
            m_prev->setFocus();
            m_prev->end(FALSE);
            return;
        }
    }
    if (e->key() == Key_Left && cursorPosition() == 0 && m_prev) {
        m_prev->setFocus();
        m_prev->end(FALSE);
        return;
    }
    if (e->key() == Key_Right) {
        int pos = cursorPosition();
        int length = text().length();
        if (pos == length && m_next) {
            m_next->setFocus();
            m_next->home(FALSE);
            return;
        }
    }
    if (e->ascii()) {
        if (cursorPosition() == maxLength() && !hasMarkedText()) {
            if (m_next) {
                m_next->setFocus();
                qApp->notify(m_next, e);
            }
            return;
        }
        if (text().length() == maxLength() && !hasMarkedText())
            return;
    }
    QLineEdit::keyPressEvent(e);
}

CRegInputEdit::CRegInputEdit(QWidget *parent, CRegInputEdit *prev, CRegInputEdit *next)
    : QLineEdit(parent), m_prev(prev), m_next(next)
{
    setValidator(new RegEditValidator(this));
    setMaxLength(4);
}
