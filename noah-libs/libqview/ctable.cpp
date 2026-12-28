// CTable, TableToolTip: a table that can be read only, and tips with the full text of its cells (libqview.so).
#include "ctable.h"

#include <iostream>

#include <qheader.h>

void TableToolTip::showTip(int row, int col)
{
    QString text = table->text(row, col);
    QRect r = table->cellGeometry(row, col);
    r.moveTopLeft(table->contentsToViewport(r.topLeft()));
    tip(r, text, "This is a cell in a table");
}

void TableToolTip::showTip(const QPoint &pos)
{
    QPoint p = table->viewportToContents(pos);
    int row = table->rowAt(p.y());
    int col = table->columnAt(p.x());
    QString text = table->text(row, col);
    QRect r = table->cellGeometry(row, col);
    r.moveTopLeft(table->contentsToViewport(r.topLeft()));
    tip(r, text, "This is a cell in a table");
}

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

CTable::CTable(int rows, int cols, QWidget *parent, const char *name)
    : QTable(rows, cols, parent, name)
{
    readOnly = false;
    horizontalHeader()->setClickEnabled(false);
    verticalHeader()->setClickEnabled(false);
    new QToolTipGroup(this->parent());
}

CTable::CTable(QWidget *parent, const char *name)
    : QTable(parent, name)
{
    readOnly = false;
    horizontalHeader()->setClickEnabled(false);
    verticalHeader()->setClickEnabled(false);
}

CTable::~CTable()
{
}

TableToolTip::TableToolTip(QTable *t, QToolTipGroup *group)
    : QToolTip(t->viewport(), group)
{
    table = t;
}

void TableToolTip::maybeTip(const QPoint &pos)
{
}
