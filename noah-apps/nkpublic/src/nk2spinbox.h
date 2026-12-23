// NK2SpinBox: a QSpinBox with NK2 skin buttons ("left"/"right" pictures) at its sides in
// place of the up/down buttons.
//
// Reconstructed from the HandBookcase binary (the VLE app has the same class).

#ifndef NK2SPINBOX_H
#define NK2SPINBOX_H

#include <qspinbox.h>

class NK2SkinButton;

class NK2SpinBox : public QSpinBox
{
    Q_OBJECT
public:
    NK2SpinBox(QWidget *parent = 0, const char *name = 0);
    NK2SpinBox(int minValue, int maxValue, int step = 1, QWidget *parent = 0,
               const char *name = 0);
    ~NK2SpinBox();

protected slots:
    void enableFocus();
    void textChanged();

protected:
    void initUI();
    void updateDisplay();
    void keyPressEvent(QKeyEvent *e);
    void resizeEvent(QResizeEvent *e);
    void focusOutEvent(QFocusEvent *e);

private:
    NK2SkinButton *m_btnLeft;   // steps down
    NK2SkinButton *m_btnRight;  // steps up
};

#endif // NK2SPINBOX_H
