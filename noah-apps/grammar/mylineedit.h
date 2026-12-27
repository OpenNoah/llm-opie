// MYLineEdit: an edit line that reports the Enter key.

#ifndef MYLINEEDIT_H
#define MYLINEEDIT_H

#include <qlineedit.h>

class MYLineEdit : public QLineEdit
{
    Q_OBJECT
public:
    MYLineEdit(QString text, QWidget *parent = 0, const char *name = 0);
    ~MYLineEdit();

signals:
    void presseEnter();

protected:
    void keyPressEvent(QKeyEvent *e);
};

#endif
