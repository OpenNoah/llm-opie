/* vlcedittable.cpp: vlcEditTable. See vlcedittable.h. */

#include "vlcedittable.h"
#include <qpe/global.h>

/* A touch or the focus opens the input method. Vendor quirk: QWidget::event instead of QTable::event, and an event
 * never counts as handled. */
bool vlcEditTable::event(QEvent* e)
{
    if (!e)
        return true;
    QWidget::event(e);
    switch (e->type()) {
    case QEvent::MouseButtonPress:
    case QEvent::MouseMove:
    case QEvent::FocusIn:
        Global::showInputMethod();
        break;
    default:
        break;
    }
    return false;
}

void vlcEditTable::keyPressEvent(QKeyEvent* e)
{
    switch (e->key()) {
    case Key_Escape:
        emit pressEscKey();
        break;
    case Key_Enter:
        emit pressEnterKey();
        break;
    default:
        QTable::keyPressEvent(e);
        break;
    }
}

vlcEditTable::~vlcEditTable()
{
}

vlcEditTable::vlcEditTable(int rows, int cols, QWidget* parent, char* name)
    : QTable(parent, name)
{
    m_rows = rows;
    m_cols = cols;
    setNumRows(m_rows);
    setNumCols(m_cols);
}
