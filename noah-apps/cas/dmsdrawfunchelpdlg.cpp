// The help of cas.

#include "dmsdrawfunchelpdlg.h"

#include <iostream>
#include <qfont.h>
#include <qpushbutton.h>
#include <qregexp.h>
#include <qtextbrowser.h>
#include <string.h>

#include "cashelptext.h"
#include "casfunctionnames.h"

DMSDrawFuncHelpDlg::DMSDrawFuncHelpDlg(QString &target, char *function, QWidget *parent, const char *name)
    : NK2Dialog(parent, "mainwindow", 1, TRUE)
{
    clearWFlags(WStyle_ContextHelp);
    m_target = &target;
    m_text1 = "";
    m_text2 = "";
    qDebug("str is   :%s", function);
    QFont f(font());
    f.setPointSize(15);
    setFont(f);
#ifdef NOAH_HOST_PORT
    resize(320, 214);
#else
    setFixedSize(320, 240);
#endif
    setCaption(tr("帮助"));
    m_example1 = new QPushButton(tr("复制例 1"), this, "exp1");
    m_example1->setGeometry(65, 183, 70, 28);
    m_example1->setFont(QFont("times", 15));
    m_example2 = new QPushButton(tr("复制例 2"), this, "exp2");
    m_example2->setGeometry(180, 183, 70, 28);
    m_example2->setFont(QFont("times", 15));
    connect(m_example1, SIGNAL(clicked()), this, SLOT(copyEx1()));
    connect(m_example2, SIGNAL(clicked()), this, SLOT(copyEx2()));
    m_browser = new QTextBrowser(this, "line");
    m_browser->setGeometry(0, 0, 320, 210);

    int n = FindFunction(function);
    char text[3800];
    if (strcmp(function, "allhelp") == 0 || n > 174) {
        text[0] = 0;
        strcat(text, all_help);
    } else {
#ifndef NOAH_HOST_PORT
        setFixedSize(320, 240);
#endif
        m_browser->setGeometry(0, 0, 320, 180);
        int begin, end;
        if (n != 0) {
            begin = shelpNum[n - 1];
            end = shelpNum[n];
        } else {
            begin = 0;
            end = shelpNum[0];
        }
        text[0] = 0;
        if (n == 109 || n == 110 || n == 173) {             // minus, mod, union: between the arguments
            for (int i = begin; i < end; i++) {
                if (i == begin) {
                    strcat(text, hanshu);
                    strcat(text, shelp[n]);
                    strcat(text, shelpExp[begin]);
                    strcat(text, "\n");
                } else if (i == begin + 1) {
                    strcat(text, yongtu);
                    strcat(text, shelpExp[i]);
                    strcat(text, "\n");
                } else if (i == begin + 2) {
                    strcat(text, lizi);
                    m_text1 += shelpExp[i];
                    strcat(text, shelpExp[begin + 2]);
                    strcat(text, "\n");
                } else {
                    strcat(text, "      ");
                    strcat(text, shelpExp[i]);
                    m_text2 += shelpExp[i];
                    strcat(text, "\n");
                }
            }
        } else if (n == 86 || n == 136 || n == 151) {       // intersect, rsolve, submat: longer lines
            for (int i = begin; i < end; i++) {
                if (i == begin) {
                    strcat(text, hanshu);
                    strcat(text, "\n");
                    strcat(text, shelp[n]);
                    strcat(text, shelpExp[begin]);
                    strcat(text, "\n");
                } else if (i == begin + 1) {
                    strcat(text, yongtu);
                    strcat(text, shelpExp[i]);
                    strcat(text, "\n");
                } else if (i == begin + 2) {
                    strcat(text, lizi);
                    strcat(text, "\n");
                    strcat(text, shelp[n]);
                    m_text1 += shelp[n];
                    strcat(text, shelpExp[begin + 2]);
                    m_text1 += shelpExp[begin + 2];
                    strcat(text, "\n");
                } else {
                    strcat(text, shelp[n]);
                    m_text2 += shelp[n];
                    strcat(text, shelpExp[i]);
                    m_text2 += shelpExp[i];
                    strcat(text, "\n");
                }
            }
        } else {
            for (int i = begin; i < end; i++) {
                if (i == begin) {
                    strcat(text, hanshu);
                    strcat(text, shelp[n]);
                    strcat(text, shelpExp[begin]);
                    strcat(text, "\n");
                } else if (i == begin + 1) {
                    strcat(text, yongtu);
                    strcat(text, shelpExp[i]);
                    strcat(text, "\n");
                } else if (i == begin + 2) {
                    strcat(text, lizi);
                    strcat(text, shelp[n]);
                    m_text1 += shelp[n];
                    strcat(text, shelpExp[begin + 2]);
                    m_text1 += shelpExp[begin + 2];
                    strcat(text, "\n");
                } else {
                    strcat(text, "      ");
                    strcat(text, shelp[n]);
                    m_text2 += shelp[n];
                    strcat(text, shelpExp[i]);
                    m_text2 += shelpExp[i];
                    strcat(text, "\n");
                }
            }
        }
    }
    m_browser->setText(tr(text));
}

// The number in shelp, by halves. For a name that is not there it is that of a neighbour.
int DMSDrawFuncHelpDlg::FindFunction(char *function)
{
    qDebug("DMSDrawFuncHelpDlg");
    QString s(function);
    QString english("");
    if (s.utf8().length() != s.length()) {
        for (int i = 0; i < FUNCTION_NAMES; i++)
            english = s.replace(QRegExp(chineseNames[i]), englishNames[i]);
        function = (char *)english.latin1();
    }
    qDebug("bb1=", s.latin1());
    qDebug("str=", function);
    int low = 0;
    int high = 176;
    int middle;
    while (low < high) {
        middle = (low + high) / 2;
        int r = strcmp(tr(function).lower().latin1(), tr(shelp[middle]).lower().latin1());
        if (r < 0)
            high = middle;
        else if (r == 0)
            break;
        else
            low = middle + 1;
    }
    return middle;
}

DMSDrawFuncHelpDlg::~DMSDrawFuncHelpDlg()
{
    delete m_browser;
    m_browser = 0;
}

void DMSDrawFuncHelpDlg::copyEx1()
{
    *m_target = m_text1;
    accept();
}

void DMSDrawFuncHelpDlg::copyEx2()
{
    *m_target = m_text2;
    accept();
}
