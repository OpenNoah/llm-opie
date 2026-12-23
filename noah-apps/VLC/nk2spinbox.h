#ifndef NK2SPINBOX_H
#define NK2SPINBOX_H

#include <qspinbox.h>
#include <qevent.h>

class NK2SkinButton;

class NK2SpinBox : public QSpinBox
{
    Q_OBJECT
public:
    /* the INLINE ctor (no vendor symbol — the five inlined clones are
     * dead copies; the machine: the QSpinBox base + the vptr trio +
     * initUI) */
    NK2SpinBox(int minValue, int maxValue, int step = 1,
               QWidget* parent = 0, const char* name = 0);
    NK2SpinBox(QWidget* parent = 0, const char* name = 0);
    ~NK2SpinBox();

protected slots:
    void enableFocus();
    void textChanged();

protected:
    void initUI();
    void updateDisplay();
    void keyPressEvent(QKeyEvent*);
    void resizeEvent(QResizeEvent*);
    void focusOutEvent(QFocusEvent*);

private:
    NK2SkinButton* m_btnLeft;   /* +256 — the left skin button */
    NK2SkinButton* m_btnRight;  /* +260 — the right skin button */
};

#endif /* NK2SPINBOX_H */