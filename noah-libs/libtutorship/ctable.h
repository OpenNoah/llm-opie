// A table that can be read only (libtutorship.so).
#ifndef CTABLE_H
#define CTABLE_H

#include <qtable.h>

class CTable : public QTable
{
    Q_OBJECT
public:
    CTable(QWidget *parent = 0, const char *name = 0);
    CTable(int rows, int cols, QWidget *parent = 0, const char *name = 0);

    void setReadOnly(bool b);

protected:
    void keyPressEvent(QKeyEvent *e);

private:
    bool readOnly;              // 328
};


#endif
