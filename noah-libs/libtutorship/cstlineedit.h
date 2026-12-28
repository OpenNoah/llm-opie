// A line of text that shows its frame only while it has the focus (libtutorship.so).
#ifndef CSTLINEEDIT_H
#define CSTLINEEDIT_H

#include <qlineedit.h>

class CSTLineEdit : public QLineEdit
{
    Q_OBJECT
public:
    CSTLineEdit(QWidget *parent, const char *name = 0);
    CSTLineEdit(const QString &text, QWidget *parent, const char *name = 0);
    ~CSTLineEdit();

    void setFocusEnable(bool b);

signals:
    void doubleClicked();

protected:
    void focusInEvent(QFocusEvent *e);
    void focusOutEvent(QFocusEvent *e);
    void mouseDoubleClickEvent(QMouseEvent *e);

private:
    bool focusEnabled;          // 204
};

#endif
