/* One of the four fields of the activation code: the cursor goes on to the neighbour. */
#ifndef REGINPUTEDIT_H
#define REGINPUTEDIT_H

#include <qlineedit.h>

class CRegInputEdit : public QLineEdit
{
    Q_OBJECT

public:
    CRegInputEdit(QWidget *parent, CRegInputEdit *prev = 0, CRegInputEdit *next = 0);

    void setNext(CRegInputEdit *next) { m_next = next; }

protected:
    void keyPressEvent(QKeyEvent *e);

private:
    CRegInputEdit *m_prev;
    CRegInputEdit *m_next;
};

#endif
