#ifndef NK2MULTILINEEDIT_H
#define NK2MULTILINEEDIT_H

#include <qmultilineedit.h>
#include <qevent.h>

class NK2MultiLineEdit : public QMultiLineEdit
{
    Q_OBJECT
public:

    NK2MultiLineEdit(QWidget* parent = 0, const char* name = 0);
    ~NK2MultiLineEdit();

protected:
    void paintEvent(QPaintEvent *);
    void keyPressEvent(QKeyEvent *);
    void mousePressEvent(QMouseEvent *);
    void mouseDoubleClickEvent(QMouseEvent *);
    void focusInEvent(QFocusEvent *);
    void focusOutEvent(QFocusEvent *);

signals:
    void focusIn();
    void focusOut();
    void doubleClicked();
    void clicked();
    void keyPressed(QKeyEvent*);

private:
    char m_flag328;   /* +328 — the first (only) own member (sizeof(QMultiLineEdit)
                       * = 328 probed) — set to 1 in the ctor; the vendor's
                       * meaning unknowable (the dead class) */
};

#endif /* NK2MULTILINEEDIT_H */