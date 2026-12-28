// A table that can be read only, and tips with the full text of its cells (libqview.so).
#ifndef CTABLE_H
#define CTABLE_H

#include <qtable.h>
#include <qtooltip.h>

class CTable : public QTable
{
    Q_OBJECT
public:
    CTable(QWidget *parent = 0, const char *name = 0);
    CTable(int rows, int cols, QWidget *parent = 0, const char *name = 0);
    ~CTable();

    void setReadOnly(bool b);

protected:
    void keyPressEvent(QKeyEvent *e);

private:
    bool readOnly;              // 328
};

class TableToolTip : public QToolTip
{
public:
    TableToolTip(QTable *t, QToolTipGroup *group = 0);

    void showTip(int row, int col);
    void showTip(const QPoint &pos);

protected:
    void maybeTip(const QPoint &pos);

private:
    QTable *table;              // 12
};

#endif
