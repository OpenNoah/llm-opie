#include "nk2table.h"

NK2Table::NK2Table(QWidget* parent, const char* name)
    : QTable(parent, name)
{
    m_flag328 = 0;
}

NK2Table::NK2Table(int numRows, int numCols, QWidget* parent,
                   const char* name)
    : QTable(numRows, numCols, parent, name)
{
    m_flag328 = 0;
}

void NK2Table::keyPressEvent(QKeyEvent* e)
{
    switch (e->key()) {
    case Qt::Key_Escape:
        emit pressEsc();
        break;
    case Qt::Key_Enter:
        emit pressEnter();
        break;
    }
    if (m_flag328 == 0)
        QTable::keyPressEvent(e);
}

NK2Table::~NK2Table()
{
    /* The vendor: D0/D1 + the QPD thunks — the standard set (gcc 4.1
     * emits D0/D1/D2 + the _ZThn36_ thunks — the vtable 836 B). */
}

