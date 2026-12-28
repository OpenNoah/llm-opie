// The help.

#include "dmsdrawfunchelpdlg.h"

#include <iostream>
#include <qfont.h>
#include <qmessagebox.h>
#include <qtextbrowser.h>
#include <qtextcodec.h>
#include <string.h>

#include "cashelptext.h"

#define HELP(i) (*shelpExp)[i]

#define GBK(s) QTextCodec::codecForName("GBK")->toUnicode(s)

DMSDrawFuncHelpDlg::DMSDrawFuncHelpDlg(char *function, QWidget *parent, const char *name)
    : NK2Dialog(parent, "mainwindow", 1, TRUE)
{
    clearWFlags(WStyle_ContextHelp);
    QFont f(font());
    f.setPointSize(14);
    setFont(f);
    setFixedSize(320, 210);
    setCaption(GBK("帮助"));
    m_browser = new QTextBrowser(this, "line");
    m_browser->setGeometry(0, 0, 320, 210);
#ifdef __mips__
    char text[3400];                // vendor: all_help has 3597 bytes and overwrites the return address
#else
    char text[8000];
#endif
    if (strcmp(function, "allhelp") == 0) {
        text[0] = 0;
        strcat(text, all_help);
    } else {
        setFixedSize(320, 150);
        m_browser->setGeometry(0, 0, 320, 150);
        int n = FindFunction(function);
        int begin = 0;
        if (n != 0)
            begin = shelpNum[n - 1];
        int end = shelpNum[n];
        text[0] = 0;
        if (n == 99 || n == 103) {                                      // parfrac, polynom
            for (int i = begin; i < end; i++) {
                if (i == begin) {
                    strcat(text, changliang);
                    strcat(text, shelp[n]);
                    strcat(text, HELP(begin));
                    strcat(text, "\n");
                } else if (i == begin + 1) {
                    strcat(text, yongtu);
                    strcat(text, HELP(i));
                    strcat(text, "\n");
                } else if (i == begin + 2) {
                    strcat(text, lizi);
                    strcat(text, HELP(i));
                    strcat(text, "\n");
                } else {
                    strcat(text, "      ");
                    strcat(text, HELP(i));
                    strcat(text, "\n");
                }
            }
        } else if (n == 94 || n == 95 || n == 74 || n == 147) {         // minus, mod, intersect, union: between the arguments
            for (int i = begin; i < end; i++) {
                if (i == begin) {
                    strcat(text, hanshu);
                    strcat(text, shelp[n]);
                    strcat(text, HELP(begin));
                    strcat(text, "\n");
                } else if (i == begin + 1) {
                    strcat(text, yongtu);
                    strcat(text, HELP(i));
                    strcat(text, "\n");
                } else if (i == begin + 2) {
                    strcat(text, lizi);
                    strcat(text, HELP(i));
                    strcat(text, "\n");
                } else {
                    strcat(text, "      ");
                    strcat(text, HELP(i));
                    strcat(text, "\n");
                }
            }
        } else {
            for (int i = begin; i < end; i++) {
                if (i == begin) {
                    strcat(text, hanshu);
                    strcat(text, shelp[n]);
                    strcat(text, HELP(begin));
                    strcat(text, "\n");
                } else if (i == begin + 1) {
                    strcat(text, yongtu);
                    strcat(text, HELP(i));
                    strcat(text, "\n");
                } else if (i == begin + 2) {
                    strcat(text, lizi);
                    strcat(text, shelp[n]);
                    strcat(text, HELP(i));
                    strcat(text, "\n");
                } else {
                    strcat(text, "      ");
                    strcat(text, shelp[n]);
                    strcat(text, HELP(i));
                    strcat(text, "\n");
                }
            }
        }
    }
    m_browser->setText(GBK(text));
}

// The number in shelp, by halves. For a name that is not there it is that of a neighbour.
int DMSDrawFuncHelpDlg::FindFunction(char *function)
{
    int low = 0;
    int high = 149;
    int middle;
    while (low < high) {
        middle = (low + high) / 2;
        int r = strcmp(GBK(function).lower().latin1(), GBK(shelp[middle]).lower().latin1());
        if (r < 0)
            high = middle;
        else if (r == 0)
            return middle;
        else
            low = middle + 1;
    }
    QMessageBox::warning(this, GBK("提示"), GBK("找不到函数！"), GBK("确定"));
    return middle;
}

DMSDrawFuncHelpDlg::~DMSDrawFuncHelpDlg()
{
    delete m_browser;
    m_browser = 0;
}
