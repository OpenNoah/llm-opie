/* vlctable.h: vlcTable, a read-only table whose cursor is a whole row. */
#ifndef VLCTABLE_H
#define VLCTABLE_H

#include <qcolor.h>
#include <qtable.h>

class QLabel;

class vlcTable : public QTable
{
    Q_OBJECT
public:
    vlcTable(int rows, int cols, int align, QWidget* parent = 0, char* name = 0);
    /* The cells of column colorCol have a colour as their text (a number) and show it. */
    vlcTable(int rows, int cols, int align, int colorCol, QWidget* parent = 0, char* name = 0);
    vlcTable(int rows, int cols, QWidget* parent = 0, char* name = 0);
    ~vlcTable();

    void moveTable(int key);
    bool searchOneCell(int col, QString str);     /* goes to the row with str */

public slots:
    void currentChangedFun(int row, int col);
    bool deleteRow(int row);
    bool deleteAll();
    void setTabelHeadBeginText(QString str);      /* the corner's text */
    int  insertRow();                             /* returns the new row */

signals:
    void currentChanged(int, int);
    void pressEscKey();
    void pressEnterKey();

protected:
    void keyPressEvent(QKeyEvent*);
    void paintCell(QPainter* p, int row, int col, const QRect& cr, bool selected);

private:
    int     m_align;         /* +328 */
    int     m_colorCol;      /* +332 -1: none */
    int     m_rows;          /* +336 */
    int     m_cols;          /* +340 */
    QColor  m_c344, m_c352;  /* +344 not used */
    int     m_row;           /* +360 the cursor */
    QColor  m_fg;            /* +364 */
    QColor  m_bg;            /* +372 */
    QLabel* m_corner;        /* +380 */
};

#endif /* VLCTABLE_H */
