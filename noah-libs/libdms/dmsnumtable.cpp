// The table widget of the statistics: what each cell computes, and its editor.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <qiconset.h>
#include <qlineedit.h>
#include <qpixmap.h>

#include "dmsgeometry.h"
#include "dmsnumtable.h"
#include "dmsstatputinsettingdlg.h"
#include "dmstypes.h"
#include "myqheader.h"
#include "myqtable.h"

void DMSNumTable::adjustRow()
{
    MyQHeader *header = verticalHeader();
    if (!header)
        return;
    uint len = 0;
    int rows = numRows();
    int longest = 0;
    for (int i = 0; i < rows; i++) {
        if (header->label(i).length() > len) {
            len = header->label(i).length();
            longest = i;
        }
    }
    int width = header->fontMetrics().width(header->label(longest)) + 10;
    setLeftMargin(width);
}

QWidget *DMSNumTable::createEditor(int row, int col, bool init) const
{
    QLineEdit *edit = (QLineEdit *)MyQTable::createEditor(row, col, init);
    if (edit) {
        edit->setMaxLength(16);
        edit->setText(text(row, col));
    }
    return edit;
}

void DMSNumTable::adjustColumn(int col)
{
    MyQHeader *header = horizontalHeader();
    if (!header)
        return;
    int w = header->fontMetrics().width(header->label(col)) + 10;
    if (header->iconSet(col))
        w += header->iconSet(col)->pixmap().width();
    w = QMAX(w, 40);
    w = QMIN(w, 200);
    for (int i = 0; i < numRows(); i++) {
        MyQTableItem *it = item(i, col);
        if (!it)
            continue;
        w = QMAX(w, it->sizeHint().width());
        if (w > 200)
            w = 200;
    }
    setColumnWidth(col, w);
}

QRect DMSNumTable::cellGeometry(int row, int col) const
{
    MyQTableItem *it = item(row, col);
    if (!it || (it->rowSpan() == 1 && it->colSpan() == 1))
        return QRect(columnPos(col), rowPos(row), columnWidth(col), rowHeight(row));
    while (row > 0 && it->row() != row)
        row--;
    while (col > 0 && col != it->col())
        col--;
    QRect rect(columnPos(col), rowPos(row), columnWidth(col), rowHeight(row));
    for (int r = 1; r < it->rowSpan(); r++)
        rect.setHeight(rect.height() + rowHeight(r + row));
    for (int c = 1; c < it->colSpan(); c++)
        rect.setWidth(rect.width() + columnWidth(col + c));
    return rect;
}

void DMSNumTable::setComputeType(int row, int col, tag_ComputeRect type)
{
    DMSNumTableItem *it = (DMSNumTableItem *)item(row, col);
    if (it)
        it->setComputeType(type);
}

void DMSNumTable::clearRowsCompute()
{
    int rows = numRows();
    int cols = numCols();
    int row = rows - 1;
    int col = cols - 1;
    for (int i = 0; i < row; i++) {
        clearComputeType(i, col);
        updateCell(i, col);
    }
    DMSNumTableItem *it = (DMSNumTableItem *)item(row, col);
    int plain = it && !it->computeType().m_1;
    if (plain && it->computeType().m_0 >= 0)
        clearComputeType(row, col);
}

void DMSNumTable::clearColsCompute()
{
    int rows = numRows();
    int cols = numCols();
    int col = cols - 1;
    int row = rows - 1;
    for (int i = 0; i < col; i++) {
        clearComputeType(row, i);
        updateCell(row, i);
    }
    DMSNumTableItem *it = (DMSNumTableItem *)item(row, col);
    if (it) {
        if (it->computeType().m_1 && it->computeType().m_0 >= 0) {
            clearComputeType(row, col);
        }
    }
}

DMSNumTable::DMSNumTable(QWidget *parent, const char *name)
    : MyQTable(parent, name)
{
    m_336 = false;
}

DMSNumTable::DMSNumTable(int n, int n2, QWidget *parent, const char *name)
    : MyQTable(n, n2, parent, name)
{
}

DMSNumTable::~DMSNumTable()
{
}

void DMSNumTable::endEdit(int n, int n2, bool ok, bool ok2)
{
    MyQTable::endEdit(n, n2, ok, ok2);
    m_336 = false;
}

QWidget*DMSNumTable::beginEdit(int n, int n2, bool ok)
{
    QWidget *widget = MyQTable::beginEdit(n, n2, ok);
    m_336 = true;
    return widget;
}

void DMSNumTable::setText(int row, int col, const QString &str)
{
    MyQTableItem *it = item(row, col);
    if (it) {
        it->setText(str);
        updateCell(row, col);
    } else {
        DMSNumTableItem *newItem = new DMSNumTableItem(this, MyQTableItem::OnTyping, str, QPixmap());
        setItem(row, col, newItem);
    }
}

void DMSNumTable::cleanRow(int row)
{
    if (row >= 0 && row < numRows()) {
        int n = numCols();
        for (int i = 0; i < n; i++) {
            clearCell(row, i);
            updateCell(row, i);
        }
    }
}

void DMSNumTable::cleanCol(int n3)
{
    int n;
    int n2;
    if (n3 > -1) {
        n = numCols();
        if (n3 < n) {
            n = numRows();
            if (n > 0) {
                n2 = 0;
                do {
                    clearCell(n2, n3);
                    updateCell(n2, n3);
                    ++n2;
                } while (n != n2);
            }
            adjustColumn(n3);
        }
    }
}

void DMSNumTable::clearComputeType(int row, int col)
{
    DMSNumTableItem *it = (DMSNumTableItem *)item(row, col);
    if (it)
        it->setComputeType(tag_ComputeRect());
}
