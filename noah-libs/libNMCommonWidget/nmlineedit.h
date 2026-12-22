/*
 * nmlineedit.h: QLineEdit that reports key releases as pressFunKey(key),
 * 204 bytes. Not libnm's NMLineEdit (a different class of the same name).
 */
#ifndef NMLINEEDIT_H
#define NMLINEEDIT_H

#include <qlineedit.h>

class NMLineEdit : public QLineEdit
{
    Q_OBJECT
public:
    NMLineEdit(QWidget *parent = 0, const char *name = 0);
    ~NMLineEdit();

signals:
    void pressFunKey(int key);

protected:
    bool event(QEvent *e);
};

#endif
