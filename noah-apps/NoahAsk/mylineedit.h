// MyLineEdit: a line with a text in it until something is typed.

#ifndef MYLINEEDIT_H
#define MYLINEEDIT_H

#include <qlineedit.h>

class MyLineEdit : public QLineEdit
{
    Q_OBJECT
public:
    MyLineEdit(QWidget *parent = 0, const char *name = 0);
    MyLineEdit(const QString &hint, QWidget *parent = 0, const char *name = 0);
    ~MyLineEdit();

    virtual void setText(const QString &hint);

signals:
    void doubleClicked();

protected:
    void focusInEvent(QFocusEvent *e);
    void focusOutEvent(QFocusEvent *e);
    void mouseDoubleClickEvent(QMouseEvent *e);

private:
    QString m_hint;
};

#endif
