// The greeting: one line of text.
#ifndef GREETINGSETTING_H
#define GREETINGSETTING_H

#include <nmqdialog.h>

class NMPushButton;
class QLabel;
class QLineEdit;

class GreetingSetting : public NMQDialog
{
    Q_OBJECT
public:
    GreetingSetting( QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE );
    ~GreetingSetting();

protected:
    bool eventFilter( QObject *o, QEvent *e );

public slots:
    void clickedOk();
    void reject();

private:
    void loadConfig();

    void *m_unused1;
    QLabel *m_label;
    QLineEdit *m_edit;
    void *m_unused2[3];
    NMPushButton *m_ok;
    NMPushButton *m_cancel;
};

#endif
