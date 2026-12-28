#ifndef PSMAINWND_H
#define PSMAINWND_H

#include "nk2dialog.h"

class MacStyleButton;
class QCheckBox;

// 编程天地: the first window
class PSMainWnd : public NK2Dialog
{
    Q_OBJECT
public:
    PSMainWnd(QWidget *parent = 0, const char *name = 0);
    ~PSMainWnd();

private slots:
    void procExecIDE();
    void procStudy();
    void procSource();
    void procPlayHead();

private:
    void initUI();

    MacStyleButton *m_button[3];
    NK2SkinButton *m_play;
    QCheckBox *m_noPlay;
};

#endif
