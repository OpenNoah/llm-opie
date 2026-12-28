// CTable: a table that can be read only (libtutorship.so).
#include "ctable.h"

#include <iostream>

#include <qheader.h>

void CTable::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Escape) {
        QWidget *w = this;
        while (w->parentWidget())
            w = w->parentWidget();
        w->close();
        return;
    }
    if (cellWidget(currentRow(), currentColumn())) {
        cellWidget(currentRow(), currentColumn())->setFocus();
        if (e->key() != Key_Left && e->key() != Key_Up && e->key() != Key_Right && e->key() != Key_Down)
            return;
    }
    if (!readOnly || e->key() == Key_Left || e->key() == Key_Up || e->key() == Key_Right || e->key() == Key_Down
        || e->key() == Key_Escape)
        QTable::keyPressEvent(e);
}

void CTable::setReadOnly(bool b)
{
    readOnly = b;
}

CTable::CTable(QWidget *parent, const char *name)
    : QTable(parent, name)
{
    readOnly = false;
    horizontalHeader()->setClickEnabled(false);
    verticalHeader()->setClickEnabled(false);
}

CTable::CTable(int rows, int cols, QWidget *parent, const char *name)
    : QTable(rows, cols, parent, name)
{
    readOnly = false;
    horizontalHeader()->setClickEnabled(false);
    verticalHeader()->setClickEnabled(false);
}
