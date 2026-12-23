/* vlcedittable.h: vlcEditTable, a table to type in; Enter and Escape are signals. */
#ifndef VLCEDITTABLE_H
#define VLCEDITTABLE_H

#include <qtable.h>

class vlcEditTable : public QTable
{
    Q_OBJECT
public:
    vlcEditTable(int rows, int cols, QWidget* parent = 0, char* name = 0);
    ~vlcEditTable();

    bool event(QEvent*);

signals:
    void pressEscKey();
    void pressEnterKey();

protected:
    void keyPressEvent(QKeyEvent*);

private:
    int m_rows;      /* +328 */
    int m_cols;      /* +332 */
};

#endif /* VLCEDITTABLE_H */
