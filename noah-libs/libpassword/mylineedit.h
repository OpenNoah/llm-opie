// The input field for a password.
#ifndef MYLINEEDIT_H
#define MYLINEEDIT_H

#include <qframe.h>
#include <qlineedit.h>

class QHBoxLayout;

namespace lineValidator { class MyValidator; }

namespace myLineEdit {

class MyLineEdit : public QFrame
{
    Q_OBJECT
public:
    MyLineEdit( QWidget *parent );
    ~MyLineEdit();
    QString text() const { return m_edit->text(); }
    void clear() { m_edit->clear(); }

public slots:
    void setText( const QString &text ) { m_edit->setText( text ); }

private:
    QLineEdit *m_edit;
    QHBoxLayout *m_layout;
    lineValidator::MyValidator *m_validator;
};

}

#endif
