#ifndef DMSDRAWFUNCHELPDLG_H
#define DMSDRAWFUNCHELPDLG_H

#include "nk2dialog.h"

class QTextBrowser;

// The help: the text for one function, or for "allhelp" that about the program. The name of the class is that of the
// drawing board (../libdms).
class DMSDrawFuncHelpDlg : public NK2Dialog
{
    Q_OBJECT
public:
    DMSDrawFuncHelpDlg(char *function, QWidget *parent = 0, const char *name = 0);
    ~DMSDrawFuncHelpDlg();

    int FindFunction(char *function);

private:
    QTextBrowser *m_browser;        // +236
    int           m_unused[25];     // +240
};

#endif // DMSDRAWFUNCHELPDLG_H
