#ifndef MYSPINBOX_H
#define MYSPINBOX_H

#include <qspinbox.h>

class MyButton;
class QLineEdit;

// A spin box with a picture button on each side of the number.
class MySpinBox : public QSpinBox
{
    Q_OBJECT
public:
    MySpinBox(int minValue, int maxValue, int step, QWidget *parent);
    ~MySpinBox();

protected:
    void keyPressEvent(QKeyEvent *e);
    void focusOutEvent(QFocusEvent *e);
    void resizeEvent(QResizeEvent *e);

protected slots:
    void enableFocus();
    void textChanged();

private:
    MyButton *m_up;
    MyButton *m_down;
    QLineEdit *m_edit;
};

#endif
