#ifndef CELLPOS_H
#define CELLPOS_H

// Row and column of a cell of MSTable
struct CellPos
{
    CellPos(int r = -1, int c = -1) { row = r; col = c; }
    int row;
    int col;
};

#endif
