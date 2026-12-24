// A spin box with a button on each side.
#ifndef MYSPINBOX_H
#define MYSPINBOX_H

#include <qspinbox.h>

class MyButton;
class QLabel;
class QLineEdit;

class MySpinBox : public QSpinBox
{
    Q_OBJECT
public:
    MySpinBox( int minValue, int maxValue, int step, QWidget *parent = 0 );
    ~MySpinBox();

protected slots:
    void enableFocus();
    void textChanged();

protected:
    void resizeEvent( QResizeEvent *e );
    void focusOutEvent( QFocusEvent *e );
    void keyPressEvent( QKeyEvent *e );
    bool eventFilter( QObject *o, QEvent *e );

private:
    MyButton *m_right;
    MyButton *m_left;
    QLineEdit *m_edit;
    QLabel *m_top;              // the frame: four lines
    QLabel *m_leftLine;
    QLabel *m_bottom;
    QLabel *m_rightLine;
};

#endif
