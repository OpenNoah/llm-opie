/* vlctable.cpp: vlcTable. See vlctable.h. */

#include "vlctable.h"
#include "nk2messagebox.h"
#include <qheader.h>
#include <qlabel.h>
#include <qpainter.h>

void vlcTable::setTabelHeadBeginText(QString str)
{
    m_corner->setText(str);
}

void vlcTable::currentChangedFun(int row, int)
{
    if (m_row == row)
        return;
    setCurrentCell(row, -2);
    for (int i = 0; i < m_cols; i++) {
        updateCell(m_row, i);
        updateCell(row, i);
    }
    m_row = row;
}

int vlcTable::insertRow()
{
    m_rows = numRows();
    m_rows++;
    setNumRows(m_rows);
    currentChangedFun(m_rows - 1, 0);
    return m_rows - 1;
}

/* The cursor keys go around at both ends. */
void vlcTable::moveTable(int key)
{
    int row;
    if (key == Key_Escape) {
        emit pressEscKey();
        return;
    }
    if (key == Key_Enter) {
        emit pressEnterKey();
        return;
    }
    if (key != Key_Left && key != Key_Up && key != Key_Down && key != Key_Right)
        return;
    m_rows = numRows();
    if (key == Key_Left || key == Key_Up) {
        if (m_row == 0)
            row = m_rows - 1;
        else
            row = m_row - 1;
    }
    if (key == Key_Right || key == Key_Down) {
        if (m_row == m_rows - 1)
            row = 0;
        else
            row = m_row + 1;
    }
    currentChangedFun(row, 0);
}

void vlcTable::keyPressEvent(QKeyEvent* e)
{
    moveTable(e->key());
}

vlcTable::~vlcTable()
{
}

vlcTable::vlcTable(int rows, int cols, int align, QWidget* parent, char* name)
    : QTable(parent, name), m_align(align), m_colorCol(-1)
{
    m_row = -1;
    if (rows > 1024)
        m_rows = 1024;
    else
        m_rows = rows;
    if (cols > 16)
        m_cols = 16;
    else
        m_cols = cols;
    if (m_cols <= 0 || m_rows <= 0)
        return;
    m_fg = foregroundColor();
    m_bg = backgroundColor();
    setNumRows(m_rows);
    setNumCols(m_cols);
    m_corner = new QLabel(this);
    m_corner->setGeometry(2, 2, 30, horizontalHeader()->height() - 2);
    connect(this, SIGNAL(currentChanged (int,int)), this, SLOT(currentChangedFun (int,int)));
    currentChangedFun(0, 0);
}

vlcTable::vlcTable(int rows, int cols, int align, int colorCol, QWidget* parent, char* name)
    : QTable(parent, name), m_align(align), m_colorCol(colorCol)
{
    m_row = -1;
    if (rows > 1024)
        m_rows = 1024;
    else
        m_rows = rows;
    if (cols > 16)
        m_cols = 16;
    else
        m_cols = cols;
    if (m_cols <= 0 || m_rows <= 0)
        return;
    m_fg = foregroundColor();
    m_bg = backgroundColor();
    setNumRows(m_rows);
    setNumCols(m_cols);
    m_corner = new QLabel(this);
    m_corner->setGeometry(2, 2, 30, horizontalHeader()->height() - 2);
    connect(this, SIGNAL(currentChanged (int,int)), this, SLOT(currentChangedFun (int,int)));
    currentChangedFun(0, 0);
}

vlcTable::vlcTable(int rows, int cols, QWidget* parent, char* name)
    : QTable(parent, name), m_align(AlignCenter), m_colorCol(-1)
{
    m_row = -1;
    if (rows > 1024)
        m_rows = 1024;
    else
        m_rows = rows;
    if (cols > 16)
        m_cols = 16;
    else
        m_cols = cols;
    if (m_cols <= 0 || m_rows <= 0)
        return;
    m_fg = foregroundColor();
    m_bg = backgroundColor();
    setNumRows(m_rows);
    setNumCols(m_cols);
    m_corner = new QLabel(this);
    m_corner->setGeometry(2, 2, 30, horizontalHeader()->height() - 2);
    connect(this, SIGNAL(currentChanged (int,int)), this, SLOT(currentChangedFun (int,int)));
    currentChangedFun(0, 0);
}

/* The current row is inverted. */
void vlcTable::paintCell(QPainter* p, int row, int col, const QRect& cr, bool selected)
{
    QTable::paintCell(p, row, col, cr, selected);
    if (!p)
        return;
    QRect r(QPoint(0, 0), cr.size());
    QBrush oldBrush = p->brush();
    QPen oldPen = p->pen();
    if (col == m_colorCol) {
        QRgb rgb = text(row, col).toInt();
        p->setBrush(QColor((rgb >> 16) & 0xff, (rgb & 0xff00) >> 8, rgb & 0xff));
        p->setPen(m_bg);
        p->drawRect(r.x() + 1, r.y() + 1, r.width() - 2, r.height() - 2);
    } else if (row == currentRow()) {
        p->setBrush(m_fg);
        p->setPen(m_bg);
        p->drawRect(r.x() + 1, r.y() + 1, r.width() - 2, r.height() - 2);
    } else {
        p->setBrush(m_bg);
        p->setPen(m_bg);
        p->drawRect(r.x() + 1, r.y() + 1, r.width() - 2, r.height() - 2);
        p->setPen(m_fg);
    }
    p->drawText(r, m_align, text(row, col));
    p->setBrush(oldBrush);
    p->setPen(oldPen);
    if (row == currentRow())
        setCurrentCell(row, -2);
}

bool vlcTable::searchOneCell(int col, QString str)
{
    if (str.isNull() || str.isEmpty())
        return false;
    if (col > m_cols)
        return false;
    if (col == m_cols)
        return false;
    m_rows = numRows();
    int i;
    for (i = 0; i < m_rows; i++) {
        if (text(i, col) == str)
            break;
    }
    if (i == m_rows)
        return false;
    currentChangedFun(i, 0);
    return true;
}

bool vlcTable::deleteAll()
{
    if (!NK2MessageBox::query("", tr("\xc4\xfa\xca\xc7\xb7\xf1\xc8\xb7\xb6\xa8\xc9\xbe\xb3\xfd\xb1\xed\xd6\xd0\xcb\xf9\xd3\xd0\xbc\xc7\xc2\xbc\xc4\xda\xc8\xdd?"), tr("\xca\xc7"), tr("\xb7\xf1"), this, 0))   /* 您是否确定删除表中所有记录内容?, 是, 否 */
        return false;
    m_rows = 0;
    setNumRows(m_rows);
    return true;
}

bool vlcTable::deleteRow(int row)
{
    m_rows = numRows();
    if (m_rows == 0)
        return false;
    if (!NK2MessageBox::query("", tr("\xc4\xfa\xca\xc7\xb7\xf1\xc8\xb7\xb6\xa8\xc9\xbe\xb3\xfd\xd6\xb8\xb6\xa8\xb5\xc4\xbc\xc7\xc2\xbc\xc4\xda\xc8\xdd?"), tr("\xca\xc7"), tr("\xb7\xf1"), this, 0))   /* 您是否确定删除指定的记录内容?, 是, 否 */
        return false;
    for (int i = row; i < m_rows - 1; i++) {
        for (int j = 0; j < m_cols; j++)
            QTable::setText(i, j, text(i + 1, j));
    }
    m_rows--;
    if (m_rows == 0) {
        setNumRows(0);
        return true;
    }
    if (m_row == m_rows)
        currentChangedFun(m_row - 1, 0);
    setNumRows(m_rows);
    return true;
}
