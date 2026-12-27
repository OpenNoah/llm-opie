// MYComBox: a combo box that reports the Enter key.

#ifndef MYCOMBOX_H
#define MYCOMBOX_H

#include <qcombobox.h>

class MYComBox : public QComboBox
{
    Q_OBJECT
public:
    MYComBox(QWidget *parent = 0, const char *name = 0);
    ~MYComBox();

signals:
    void presseEnter();

protected:
    void keyPressEvent(QKeyEvent *e);
};

#endif
