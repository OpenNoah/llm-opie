// NK2Table: QTable that can ignore the keyboard.
//
// Reconstructed from bin/dms.

#include "nk2table.h"

NK2Table::NK2Table(QWidget *parent, const char *name)
    : QTable(parent, name)
{
    m_ignoreKeys = false;
}

NK2Table::NK2Table(int numRows, int numCols, QWidget *parent, const char *name)
    : QTable(numRows, numCols, parent, name)
{
    m_ignoreKeys = false;
}

NK2Table::~NK2Table()
{
}

void NK2Table::keyPressEvent(QKeyEvent *e)
{
    if (!m_ignoreKeys)
        QTable::keyPressEvent(e);
}
