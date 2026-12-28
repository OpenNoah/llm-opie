#include <qpainter.h>
#include <qscrollbar.h>
#include <qpe/global.h>
#include "petextedit.h"

PETextEdit::PETextEdit(QWidget *parent, const char *name)
    : QMultiLineEdit(parent, name)
{
    setFrameStyle(NoFrame);
    m_focus = FALSE;
    connect(verticalScrollBar(), SIGNAL(sliderMoved( int )), this, SLOT(slot_update()));
    connect(verticalScrollBar(), SIGNAL(valueChanged( int )), this, SLOT(slot_update()));
}

PETextEdit::~PETextEdit()
{
}

void PETextEdit::slot_update()
{
    update();
}

void PETextEdit::focusInEvent(QFocusEvent *e)
{
    Global::setInputMethods(0x301f);
    m_focus = TRUE;
    QMultiLineEdit::focusInEvent(e);
    update();
}

void PETextEdit::focusOutEvent(QFocusEvent *e)
{
    Global::hideInputMethod();
    m_focus = FALSE;
    QMultiLineEdit::focusOutEvent(e);
    update();
}

void PETextEdit::mousePressEvent(QMouseEvent *e)
{
    QMultiLineEdit::mousePressEvent(e);
#ifndef NOAH_HOST_PORT
    emit PE_ReturnPress(text());
#endif
}

#ifdef NOAH_HOST_PORT           // a window opened by the press loses its first click
void PETextEdit::mouseReleaseEvent(QMouseEvent *e)
{
    QMultiLineEdit::mouseReleaseEvent(e);
    if (rect().contains(e->pos()))
        emit PE_ReturnPress(text());
}
#endif

void PETextEdit::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    int key = e->key();
    if (isReadOnly()) {
        switch (key) {
        case Key_Left:
        case Key_Right:
        case Key_Escape:
            emit PE_ReturnPress(key);
            break;
        case Key_Up:
        case Key_Down:
            emit PE_ReturnPress(key);
            return;
        case Key_Return:
        case Key_Enter:
            emit PE_ReturnPress(text());
            break;
        }
    } else {
        int lines = numLines();
        int line = 0;
        int col = 0;
        getCursorPosition(&line, &col);
        switch (key) {
        case Key_Escape:
            emit PE_ReturnPress(key);
            break;
        case Key_Left:
            if (col == 0 && line == 0)
                emit PE_ReturnPress(key);
            break;
        case Key_Up:
            if (line == 0)
                emit PE_ReturnPress(key);
            break;
        case Key_Right:
            if (length() == col && line == lines - 1)
                emit PE_ReturnPress(key);
            break;
        case Key_Down:
            if (line == lines - 1)
                emit PE_ReturnPress(key);
            break;
        }
    }
    QMultiLineEdit::keyPressEvent(e);
    update();
}

void PETextEdit::paintEvent(QPaintEvent *e)
{
    QMultiLineEdit::paintEvent(e);
    drawTextFrame();
}

void PETextEdit::drawTextFrame()
{
    QPainter p;
    p.begin(this);
    if (m_focus)
        p.setPen(cyan);
    else
        p.setPen(QColor(83, 130, 238));
    p.drawRect(frameRect());
    p.end();
}
