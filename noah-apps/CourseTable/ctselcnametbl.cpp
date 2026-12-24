/*
 * ctselcnametbl.cpp: ctSelCNameTbl (see ctselcnametbl.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qheader.h>
#include "ctpublic.h"
#include "ctselcnametbl.h"

#define ROWS    5
#define COLUMNS 5

ctSelCNameTbl::ctSelCNameTbl(QWidget *parent, const char *name)
    : QTable(parent, name)
{
    m_column = m_row = -1;
    m_off = ctLoadPixmap("sel_off.png");
    m_on = ctLoadPixmap("sel_on.png");
    horizontalHeader()->hide();
    verticalHeader()->hide();
    setFixedSize(300, 175);
    setMargins(0, 0, 0, 0);
    setShowGrid(FALSE);
    setFrameShape(NoFrame);
    setSelectionMode(NoSelection);
    setVScrollBarMode(AlwaysOff);
    setHScrollBarMode(AlwaysOff);
    addCellInTable();
    connect(this, SIGNAL(currentChanged(int, int)), this, SLOT(setSelect()));
}

ctSelCNameTbl::~ctSelCNameTbl()
{
}

void ctSelCNameTbl::addCellInTable()
{
    int i;
    setNumCols(COLUMNS);
    setNumRows(ROWS);
    for (i = 0; i < ROWS; i++)
        setRowHeight(i, 34);
    for (i = 0; i < COLUMNS; i++)
        setColumnWidth(i, 60);
    UINT32 n = 0;
    for (UINT32 row = 0; row < ROWS; row++) {
        for (UINT32 column = 0; column < COLUMNS && n < CT_COURSES; column++, n++) {
            setPixmap(row, column, m_off);
            setText(row, column, tr(s_courses[n].latin1()));
        }
    }
}

/* Marks the cell of the course; the last but one if there is none. */
void ctSelCNameTbl::setSelected(const QString &course)
{
    int row, column;
    bool found = FALSE;
    if (tr(s_noCourse.latin1()) != course) {
        for (row = 0; row < ROWS; row++) {
            for (column = 0; column < COLUMNS; column++) {
                if (course == text(row, column))
                    found = TRUE;
                if (found || (row == 4 && column == 4))
                    goto end;
            }
        }
    }
end:
    if (found)
        setCurrentCell(row, column);
    else
        setCurrentCell(4, 3);
}

/* The last cell is empty: back to the one before. */
void ctSelCNameTbl::setSelect()
{
    int row = currentRow();
    int column = currentColumn();
    if (row == 4 && column == 4) {
        setCurrentCell(m_row, m_column);
        return;
    }
    setPixmap(m_row, m_column, m_off);
    setPixmap(row, column, m_on);
    m_row = row;
    m_column = column;
}

void ctSelCNameTbl::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    switch (e->key()) {
    case Key_Left:
    case Key_Up:
    case Key_Right:
    case Key_Down:
    case Key_Prior:
    case Key_Next:
        QTable::keyPressEvent(e);
        setSelect();
        break;
    case Key_Escape:
    case Key_Return:
    case Key_Enter:
        emit tblKeyPress(e->key());
        break;
    }
}