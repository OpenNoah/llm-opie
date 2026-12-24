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

}

