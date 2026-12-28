#ifndef PSSOURCEMAINWND_H
#define PSSOURCEMAINWND_H

#include "nk2dialog.h"

class MacStyleButton;

// 源码宝典: sample programs
class PSSourceMainWnd : public NK2Dialog
{
    Q_OBJECT
public:
    PSSourceMainWnd(QWidget *parent = 0, const char *name = 0);
    ~PSSourceMainWnd();

private slots:
    void procGuide();
    void procLibrary();

private:
    void initUI();

    MacStyleButton *m_button[2];
};

#endif
