#ifndef SNINPUT_H
#define SNINPUT_H
#include <qframe.h>
#include <qstring.h>

class QLabel;
class QHBoxLayout;
class MyLineEdit;

// The digits in the three parts of a serial number
extern int LENGTH1;
extern int LENGTH2;
extern int LENGTH3;

class SnInput : public QFrame
{
    Q_OBJECT
public:
    SnInput(QWidget *parent = 0);
    ~SnInput();
    void setText(const QString &text);
    QString text() const;
    void setReadOnly(bool readOnly);

protected:
    bool eventFilter(QObject *o, QEvent *e);

private:
    MyLineEdit *m_edit1;
    MyLineEdit *m_edit2;
    MyLineEdit *m_edit3;
    QLabel *m_dash1;
    QLabel *m_dash2;
    QHBoxLayout *m_layout;
};

#endif
