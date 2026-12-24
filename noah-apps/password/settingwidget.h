// The window to set (type 0), delete (1) or change (2) a password, field by field.
#ifndef SETTINGWIDGET_H
#define SETTINGWIDGET_H

#include <nmqwidget.h>

class MyLineEdit;
class NMPushButton;
class QHBoxLayout;
class QLabel;

class settingWidget : public NMQWidget
{
    Q_OBJECT
public:
    settingWidget( int type, QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~settingWidget();

signals:
    void signalFreshWindow( int );
    void signalProcessPsw( int, QString, QString, QString );

protected:
    bool eventFilter( QObject *o, QEvent *e );

protected slots:
    void slotOkClicked();
    void slotCancelClicked();
    void slotFreshWindow( int step );

private:
    void initialize();

    QLabel *m_passwordLabel;
    MyLineEdit *m_password;
    QLabel *m_confirmLabel;
    MyLineEdit *m_confirm;
    QLabel *m_oldLabel;
    MyLineEdit *m_old;
    QLabel *m_newLabel;
    MyLineEdit *m_new;
    QLabel *m_newConfirmLabel;
    MyLineEdit *m_newConfirm;
    QLabel *m_deleteLabel;
    MyLineEdit *m_delete;
    NMPushButton *m_ok;
    NMPushButton *m_cancel;
    int m_type;
    int m_step;
    QWidget *m_buttons;
    QHBoxLayout *m_layout;
};

#endif
