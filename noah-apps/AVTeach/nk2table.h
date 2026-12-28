#ifndef NK2TABLE_H
#define NK2TABLE_H

#include <qtable.h>
#include <qevent.h>

class NK2Table : public QTable
{
    Q_OBJECT
public:
    NK2Table(QWidget* parent = 0, const char* name = 0);

    NK2Table(int numRows, int numCols, QWidget* parent = 0,
             const char* name = 0);
    ~NK2Table() {}

signals:
    void pressEsc();
    void pressEnter();

protected:
    void keyPressEvent(QKeyEvent*);

public:
    /* +328 — the first own member (sizeof(QTable) = 328 probed). The
     * ctor clears it; keyPressEvent passes keys to QTable only while it
     * is 0. vleCellSet::initValue sets it to 1 directly (so the member
     * is public), making that table swallow every key after the
     * Escape/Enter signals. */
    bool m_flag328;
};

#endif /* NK2TABLE_H */