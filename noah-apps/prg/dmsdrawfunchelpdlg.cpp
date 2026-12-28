// The help of prg.

#include "dmsdrawfunchelpdlg.h"

#include <qfont.h>
#include <qpushbutton.h>
#include <qtextbrowser.h>
#include <string.h>

#include "cashelptext.h"
#include "cctableview.h"

DMSDrawFuncHelpDlg::DMSDrawFuncHelpDlg(char *function, QWidget *parent, CCTableView *table, const char *name)
    : NK2Dialog(parent, "mainwindow", 1, TRUE)
{
    qDebug("DMSDrawFuncHelpDlg111111111111\n");
    QFont f(font());
    f.setPointSize(15);
    setFont(f);
#ifdef NOAH_HOST_PORT
    resize(320, 214);
#else
    setFixedSize(320, 240);
#endif
    setCaption(tr("帮助"));
    m_browser = new QTextBrowser(this, "line");
    m_browser->setGeometry(0, 0, 320, 185);
    char text[6000];
#ifndef __mips__
    text[0] = 0;            // vendor: not set for any other function
#endif
    if (strcmp(function, "allhelp") == 0) {
        text[0] = 0;
        strcat(text, all_help);
    }
    m_browser->setText(tr(text));
    m_example1 = new QPushButton(tr("复制例1"), this, "exp1");
    m_example1->setGeometry(10, 188, 60, 25);
    m_example1->setFont(QFont("times", 14));
    m_example2 = new QPushButton(tr("复制例2"), this, "exp2");
    m_example2->setGeometry(90, 188, 60, 25);
    m_example2->setFont(QFont("times", 14));
    m_example3 = new QPushButton(tr("复制例3"), this, "exp1");
    m_example3->setGeometry(170, 188, 60, 25);
    m_example3->setFont(QFont("times", 14));
    m_example4 = new QPushButton(tr("复制例4"), this, "exp2");
    m_example4->setGeometry(250, 188, 60, 25);
    m_example4->setFont(QFont("times", 14));
    connect(m_example1, SIGNAL(clicked()), table, SLOT(copyEx1()));
    connect(m_example1, SIGNAL(clicked()), this, SLOT(copyEx1()));
    connect(m_example2, SIGNAL(clicked()), table, SLOT(copyEx2()));
    connect(m_example2, SIGNAL(clicked()), this, SLOT(copyEx2()));
    connect(m_example3, SIGNAL(clicked()), table, SLOT(copyEx3()));
    connect(m_example3, SIGNAL(clicked()), this, SLOT(copyEx3()));
    connect(m_example4, SIGNAL(clicked()), table, SLOT(copyEx4()));
    connect(m_example4, SIGNAL(clicked()), this, SLOT(copyEx4()));
    clearWFlags(WStyle_ContextHelp);
}

DMSDrawFuncHelpDlg::~DMSDrawFuncHelpDlg()
{
    delete m_browser;
    m_browser = 0;
}

void DMSDrawFuncHelpDlg::copyEx4()
{
    accept();
}

void DMSDrawFuncHelpDlg::copyEx3()
{
    accept();
}

void DMSDrawFuncHelpDlg::copyEx2()
{
    accept();
}

void DMSDrawFuncHelpDlg::copyEx1()
{
    accept();
}
