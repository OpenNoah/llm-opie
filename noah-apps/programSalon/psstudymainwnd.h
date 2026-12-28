#ifndef PSSTUDYMAINWND_H
#define PSSTUDYMAINWND_H

#include "nk2dialog.h"

class MacStyleButton;

// 编程学院: lessons
class PSStudyMainWnd : public NK2Dialog
{
    Q_OBJECT
public:
    PSStudyMainWnd(QWidget *parent = 0, const char *name = 0);
    ~PSStudyMainWnd();

private slots:
    void procClassroom();
    void procDissertation();

private:
    void initUI();

    MacStyleButton *m_button[2];
};

#endif
