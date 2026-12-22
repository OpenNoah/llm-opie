#ifndef TVINPUTWND_H
#define TVINPUTWND_H

// TVInputWnd: the reader's "Find" dialog: a keyword line edit and OK (Enter). The last
// keyword is kept for the next time.

#include <nmqdialog.h>

class QLineEdit;

class TVInputWnd : public NMQDialog
{
    Q_OBJECT
public:
    TVInputWnd(QWidget *parent = 0, const char *name = 0);

    // Runs the dialog (modal, maximised); returns the keyword (blanks stripped), or a
    // null string when it was closed without one.
    static QString showWindow(QWidget *parent);

protected:
    void initUI();

private slots:
    void proceOkClicked();

private:
    QLineEdit *m_edit;
};

#endif
