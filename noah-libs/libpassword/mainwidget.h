// The window that asks for the password.
#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include <nmqdialog.h>
#include "common.h"

class QHBoxLayout;
class QLabel;
class QPushButton;
class QVBoxLayout;

namespace myLineEdit { class MyLineEdit; }

namespace mainWidget {

class MainWidget : public NMQDialog
{
    Q_OBJECT
public:
    // type: T_PasswordType. modal is not used.
    MainWidget( int type, QString password, QWidget *parent = 0, const char *name = 0,
                bool modal = TRUE, WFlags f = 0, bool dialog = TRUE );
    ~MainWidget();

protected:
    void resizeEvent( QResizeEvent *e );
    void keyPressEvent( QKeyEvent *e );

protected slots:
    void judgetEdit();

private:
    int m_tries;
    QString m_password;
    QLabel *m_label;
    QLabel *m_message;
    myLineEdit::MyLineEdit *m_edit;
    QPushButton *m_ok;
    QPushButton *m_cancel;
    QHBoxLayout *m_editBox;
    QHBoxLayout *m_buttonBox;
    QVBoxLayout *m_layout;
};

}

#endif
