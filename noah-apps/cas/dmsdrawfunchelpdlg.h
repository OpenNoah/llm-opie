#ifndef DMSDRAWFUNCHELPDLG_H
#define DMSDRAWFUNCHELPDLG_H

#include "nk2dialog.h"

#include <qstring.h>

class QPushButton;
class QTextBrowser;

// The help of cas: the text for one function with two examples to copy, or the text about the program. The name of
// the class is that of the drawing board (noah-libs/libdms).
class DMSDrawFuncHelpDlg : public NK2Dialog
{
    Q_OBJECT
public:
    // The example that is chosen goes into target
    DMSDrawFuncHelpDlg(QString &target, char *function, QWidget *parent = 0, const char *name = 0);
    ~DMSDrawFuncHelpDlg();

    int FindFunction(char *function);

private slots:
    void copyEx1();
    void copyEx2();

private:
    QTextBrowser *m_browser;        // +236
    int           m_unused[25];     // +240
    QPushButton  *m_example1;       // +340
    QPushButton  *m_example2;       // +344
    QString       m_text1;          // +348
    QString       m_text2;          // +352
    QString      *m_target;         // +356
};

#endif // DMSDRAWFUNCHELPDLG_H
