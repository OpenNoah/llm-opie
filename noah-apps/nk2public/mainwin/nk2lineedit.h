#ifndef NK2LINEEDIT_H
#define NK2LINEEDIT_H

// NK2LineEdit: a QLineEdit that reports focus changes, double clicks and key
// presses as signals. The state that belongs to the NK2Window of this directory.

#include <qlineedit.h>
#include <qstring.h>

class NK2LineEdit : public QLineEdit
{
    Q_OBJECT
public:
    NK2LineEdit(QWidget *parent = 0, const char *name = 0);
    NK2LineEdit(const QString &text, QWidget *parent = 0, const char *name = 0);
    ~NK2LineEdit();

signals:
    void focusIn();
    void focusOut();
    void doubleClicked();
    void keyPressed(QKeyEvent *e);

protected:
    virtual void keyPressEvent(QKeyEvent *e);
    virtual void mouseDoubleClickEvent(QMouseEvent *e);
    virtual void focusInEvent(QFocusEvent *e);
    virtual void focusOutEvent(QFocusEvent *e);
};

#endif // NK2LINEEDIT_H
