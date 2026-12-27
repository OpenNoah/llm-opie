#ifndef MYVALIDATOR_H
#define MYVALIDATOR_H
#include <qvalidator.h>

class MyValidator : public QIntValidator
{
public:
    MyValidator(int bottom, int top, QWidget *parent);
    ~MyValidator();
    virtual State validate(QString &input, int &pos) const;

private:
    int m_top;
    int m_bottom;
};

#endif
