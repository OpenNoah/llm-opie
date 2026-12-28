#ifndef DMSDRAWFUNCHELPDLG_H
#define DMSDRAWFUNCHELPDLG_H

#include <iostream>

#include "nk2dialog.h"

class CCTableView;
class QPushButton;
class QTextBrowser;

// The help of prg, with four examples that go into the table. The name and the unused members are those of the class
// of the drawing board (noah-libs/libdms).
class DMSDrawFuncHelpDlg : public NK2Dialog
{
    Q_OBJECT
public:
    DMSDrawFuncHelpDlg(char *function, QWidget *parent = 0, CCTableView *table = 0, const char *name = 0);
    ~DMSDrawFuncHelpDlg();

private slots:
    void copyEx1();
    void copyEx2();
    void copyEx3();
    void copyEx4();

private:
    QTextBrowser *m_browser;        // +236
    int           m_unused[25];     // +240
    QPushButton  *m_example1;       // +340
    QPushButton  *m_example2;       // +344
    QPushButton  *m_example3;       // +348
    QPushButton  *m_example4;       // +352
    CCTableView  *m_table;          // +356, never set
};

#endif // DMSDRAWFUNCHELPDLG_H
