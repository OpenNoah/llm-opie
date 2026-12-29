#include "nk2multlineedit.h"

void NK2MultiLineEdit::paintEvent(QPaintEvent* e)
{

    QTableView::paintEvent(e);
}

void NK2MultiLineEdit::keyPressEvent(QKeyEvent *e)
{

#ifdef NK2_RTX
    if (e->key() == Qt::Key_Menu || e->key() == Qt::Key_F3 || e->key() == Qt::Key_F4
        || e->key() == Qt::Key_F2)
        return;
#endif
    QMultiLineEdit::keyPressEvent(e);
    emit keyPressed(e);
}

void NK2MultiLineEdit::mousePressEvent(QMouseEvent *e)
{

    QMultiLineEdit::mousePressEvent(e);
    emit clicked();
}

void NK2MultiLineEdit::mouseDoubleClickEvent(QMouseEvent *e)
{

    QMultiLineEdit::mouseDoubleClickEvent(e);
    emit doubleClicked();
}

void NK2MultiLineEdit::focusOutEvent(QFocusEvent *e)
{

    QMultiLineEdit::focusOutEvent(e);
    emit focusOut();
}

void NK2MultiLineEdit::focusInEvent(QFocusEvent *e)
{

    QMultiLineEdit::focusInEvent(e);
    emit focusIn();
}

NK2MultiLineEdit::~NK2MultiLineEdit()
{

}

/* Nobody calls it. */
NK2MultiLineEdit::NK2MultiLineEdit(QWidget* parent, const char* name)
    : QMultiLineEdit(parent, name)
{
    setFrameStyle(0);
    m_flag328 = 1;
}

