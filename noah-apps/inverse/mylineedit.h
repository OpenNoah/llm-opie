#ifndef MYLINEEDIT_H
#define MYLINEEDIT_H

#include <qlineedit.h>

class QLabel;

// A line edit that shows "<-输入标题" at its right end while it is empty.
class MyLineEdit : public QLineEdit
{
    Q_OBJECT
public:
    MyLineEdit(QWidget *parent);
    ~MyLineEdit();

protected:
    void focusInEvent(QFocusEvent *e);
    void focusOutEvent(QFocusEvent *e);
    void resizeEvent(QResizeEvent *e);
    bool eventFilter(QObject *o, QEvent *e);

private:
    QLabel *m_clue;
};

#endif
