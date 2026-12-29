// NK2SpinBox: a QSpinBox with its buttons at the sides, "left" (down) and "right" (up). The
// state that belongs to the NK2Window of this directory: Qt's own buttons, moved and drawn anew.

#ifndef NK2SPINBOX_H
#define NK2SPINBOX_H

#include <qspinbox.h>

class NK2SpinBox : public QSpinBox
{
    Q_OBJECT
public:
    NK2SpinBox(QWidget *parent = 0, const char *name = 0);
    NK2SpinBox(int minValue, int maxValue, int step = 1, QWidget *parent = 0,
               const char *name = 0);
    ~NK2SpinBox();

    void initUI();

protected slots:
    void enableFocus();
    void textChanged();

protected:
    void updateButtonSymbols();
    void keyPressEvent(QKeyEvent *e);
    void resizeEvent(QResizeEvent *e);
    void focusOutEvent(QFocusEvent *e);
};

#endif // NK2SPINBOX_H
