#include "mstable.h"
#include <qpainter.h>
#include <qbrush.h>
#include <iostream>

MSTable::MSTable(QWidget *parent, const char *name)
    : QWidget(parent, name), m_iRows(0), m_iCols(0), m_iCellWidth(30), m_iCellHeight(20), m_iMargin(1), m_pText(0),
      m_iAlign(AlignCenter), m_curr(-1, -1), m_bAutoSize(true)
{
}

MSTable::~MSTable()
{
    if (m_pText)
        delete[] m_pText;
}

void MSTable::setText(CellPos &pos, QString text)
{
    setText(pos.row, pos.col, text);
}

void MSTable::setSize(int rows, int cols)
{
    QString *text = new QString[rows * cols];
    if (m_pText) {
        int r = std::min(m_iRows, rows);
        int c = std::min(m_iCols, cols);
        for (int i = 0; i < r; i++) {
            for (int j = 0; j < c; j++)
                text[i * cols + j] = m_pText[i * m_iCols + j];
        }
        if (m_pText)
            delete[] m_pText;
    }
    m_pText = text;
    m_iRows = rows;
    m_iCols = cols;
    if (m_bAutoSize)
        resize(cols * m_iCellWidth, rows * m_iCellHeight);
    qDebug("resize :row=%d,clm=%d", m_iRows, m_iCols);
}

void MSTable::setCellSize(int w, int h)
{
    m_iCellWidth = std::max(0, w);
    m_iCellHeight = std::max(0, h);
}

void MSTable::setMargin(int margin)
{
    m_iMargin = std::max(0, margin);
}

void MSTable::mousePressEvent(QMouseEvent *e)
{
    updateCell(enterCell(e->pos()), true);
}

void MSTable::mouseReleaseEvent(QMouseEvent *e)
{
    updateCell(m_curr, false);
    emit cellClicked(enterCell(e->pos()));
}

void MSTable::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    CellPos pos(-1, -1);
    for (int i = 0; i < m_iRows; i++) {
        for (int j = 0; j < m_iCols; j++) {
            pos.row = i;
            pos.col = j;
            repaintCell(&p, pos);
        }
    }
}

QString MSTable::getText(CellPos pos)
{
    return getText(pos.row, pos.col);
}

QString MSTable::getText(int row, int col)
{
    if (row < m_iRows && row >= 0 && col < m_iCols && col >= 0)
        return m_pText[row * m_iCols + col];
    return "";
}

void MSTable::setText(int row, int col, QString text)
{
    if (row < m_iRows && row >= 0 && col < m_iCols && col >= 0) {
        m_pText[row * m_iCols + col] = text;
        updateCell(CellPos(row, col), false);
    }
}

void MSTable::updateCell(CellPos pos, bool curr)
{
    QPainter p(this);
    if (curr) {
        p.setPen(yellow);
        m_curr = pos;
    }
    repaintCell(&p, pos);
}

void MSTable::repaintCell(QPainter *p, CellPos &pos)
{
    if (pos.row >= 0 && pos.col >= 0) {
        p->fillRect(pos.col * m_iCellWidth, pos.row * m_iCellHeight, m_iCellWidth, m_iCellHeight,
                    QBrush(p->backgroundColor()));
        if (m_iMargin)
            p->drawRect(m_iCellWidth * pos.col, m_iCellHeight * pos.row, m_iCellWidth, m_iCellHeight);
        p->drawText(pos.col * m_iCellWidth + m_iMargin, m_iMargin + pos.row * m_iCellHeight,
                    m_iCellWidth - m_iMargin * 2, m_iCellHeight - m_iMargin * 2, m_iAlign,
                    m_pText[pos.col + pos.row * m_iCols]);
    }
}

void MSTable::mouseMoveEvent(QMouseEvent *e)
{
    updateCell(m_curr, false);
    updateCell(enterCell(e->pos()), true);
}

CellPos MSTable::enterCell(QPoint pt)
{
    CellPos pos(-1, -1);
    int row = pt.y() / m_iCellHeight;
    int col = pt.x() / m_iCellWidth;
    if (row >= 0 && row < m_iRows && col >= 0 && col < m_iCols) {
        pos.row = row;
        pos.col = col;
    }
    return pos;
}
