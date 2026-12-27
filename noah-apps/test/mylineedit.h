#ifndef MYLINEEDIT_H
#define MYLINEEDIT_H
#include <qlineedit.h>

class MyValidator;

class MyLineEdit : public QLineEdit
{
    Q_OBJECT
public:
    MyLineEdit(QWidget *parent = 0);
    ~MyLineEdit();

private:
    MyValidator *m_validator;
};

#endif
