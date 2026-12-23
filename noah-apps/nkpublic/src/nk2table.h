// NK2Table: QTable that can ignore the keyboard. An older version than the VL* apps' copy
// (no pressEsc()/pressEnter() signals).
//
// Reconstructed from bin/dms.
#ifndef NK2TABLE_H
#define NK2TABLE_H

#include <qtable.h>

class NK2Table : public QTable
{
    Q_OBJECT
public:
    NK2Table(QWidget *parent = 0, const char *name = 0);
    NK2Table(int numRows, int numCols, QWidget *parent = 0, const char *name = 0);
    ~NK2Table();

protected:
    void keyPressEvent(QKeyEvent *e);

public:
    bool m_ignoreKeys;
};

#endif
