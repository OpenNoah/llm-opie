// CSAdvanced: the advanced search: book name, ISBN and full text (the results match all
// the non-empty fields).
//
// Reconstructed from the ChineseSearch binary. Function names are the vendor's (dynamic
// symbols); member and parameter names ours.

#ifndef CSADVANCED_H
#define CSADVANCED_H

#include "nk2window.h"
#include "cspublic.h"

class QFrame;
class QLineEdit;
class QPushButton;

class CSAdvanced : public NK2Window
{
    Q_OBJECT
public:
    CSAdvanced(QWidget *parent = 0, const char *name = 0);
    ~CSAdvanced();

    // Shows the advanced search (modal, maximized).
    static void showWindow(QWidget *parent);

private slots:
    void procSearch();

protected:
#ifdef NOAH_HOST_RESIZE
    virtual void resizeEvent(QResizeEvent *e);
#endif
    virtual void keyPressEvent(QKeyEvent *e);

private:
    void initUI();
    bool checkInput();

    QFrame *m_frame;
    QLineEdit *m_name;
    QLineEdit *m_isbn;
    QLineEdit *m_text;
    QPushButton *m_btnSearch;
};

#endif
