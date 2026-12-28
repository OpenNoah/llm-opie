// The window in which a question is written.

#include "casfunctiondlg.h"

#include <iostream>
#include <qcombobox.h>
#include <qfont.h>
#include <qgroupbox.h>
#include <qlineedit.h>
#include <qpushbutton.h>
#include <qtextcodec.h>
#include <string.h>

#include "casfunction.h"
#include "ccpicture.h"
#include "dmsdrawfunchelpdlg.h"
#include "nk2skinbutton.h"

#define GBK(s) QTextCodec::codecForName("GBK")->toUnicode(s)

#ifdef __mips__
#define COPY_TEXT(to, from) strcpy(to, from)        // vendor: no limit
#else
#define COPY_TEXT(to, from) qstrncpy(to, from, sizeof(to))
#endif

static const QString other[] = {
    "π", "∞", "=", ":=", "'", "<", ">", ";", "!", "$", "%",
};
static const QString photo[] = {
    "e", "i", "a", "b", "c", "m", "n",
};

CASFunctionDlg::CASFunctionDlg(QString text, QWidget *parent, const char *name, bool chinese)
    : NK2Dialog(parent, "mainwindow", 1, TRUE)
{
    setCaption(GBK("输入计算函数"));
    setFixedSize(320, 212);
    clearWFlags(WStyle_ContextHelp);
    initUI(text, chinese);
}

void CASFunctionDlg::initUI(QString text, bool chinese)
{
    initTitleWidgets();
    m_unused = 0;
    m_box = new QGroupBox(GBK(""), this);
    m_box->setGeometry(4, 31, 312, 156);
    m_box->setFont(QFont("times", 14));
    m_edit = new QLineEdit(GBK(text.latin1()), this);
    m_edit->setMaxLength(990);
    m_edit->setGeometry(4, 4, 312, 23);
    m_edit->end(TRUE);
    if (!chinese) {
        m_function = new CASFunction(this);
        m_function->setGeometry(106, 31, 200, 126);
        connect(m_function, SIGNAL(clickinput(QString)), this, SLOT(InputFunction(QString)));
    }

    m_fuhao7 = new QPushButton(GBK("7"), this, "Fuhao7");
    m_fuhao7->setGeometry(8, 35, 20, 20);
    m_fuhao8 = new QPushButton(GBK("8"), this, "Fuhao8");
    m_fuhao8->setGeometry(30, 35, 20, 20);
    m_fuhao9 = new QPushButton(GBK("9"), this, "Fuhao9");
    m_fuhao9->setGeometry(52, 35, 20, 20);
    m_fuhaoadd = new QPushButton(GBK("+"), this, "Fuhaoadd");
    m_fuhaoadd->setGeometry(74, 35, 20, 20);
    m_fuhao4 = new QPushButton(GBK("4"), this, "Fuhao4");
    m_fuhao4->setGeometry(8, 56, 20, 20);
    m_fuhao5 = new QPushButton(GBK("5"), this, "Fuhao5");
    m_fuhao5->setGeometry(30, 56, 20, 20);
    m_fuhao6 = new QPushButton(GBK("6"), this, "Fuhao6");
    m_fuhao6->setGeometry(52, 56, 20, 20);
    m_fuhaoDec = new QPushButton(GBK("-"), this, "FuhaoWec");
    m_fuhaoDec->setGeometry(74, 56, 20, 20);
    m_fuhao1 = new QPushButton(GBK("1"), this, "Fuhao1");
    m_fuhao1->setGeometry(8, 77, 20, 20);
    m_fuhao2 = new QPushButton(GBK("2"), this, "Fuhao2");
    m_fuhao2->setGeometry(30, 77, 20, 20);
    m_fuhao3 = new QPushButton(GBK("3"), this, "Fuhao3");
    m_fuhao3->setGeometry(52, 77, 20, 20);
    m_fuhaomul = new QPushButton(GBK("*"), this, "Fuhaomul");
    m_fuhaomul->setGeometry(74, 77, 20, 21);
    m_fuhao0 = new QPushButton(GBK("0"), this, "Fuhao0");
    m_fuhao0->setGeometry(8, 98, 20, 20);
    m_fuhaoDot = new QPushButton(GBK("."), this, "");
    m_fuhaoDot->setGeometry(30, 98, 20, 20);
    m_fuhaoDh = new QPushButton(GBK(","), this, "");
    m_fuhaoDh->setGeometry(52, 98, 20, 20);
    m_fuhaoDiv = new QPushButton(GBK("/"), this, "");
    m_fuhaoDiv->setGeometry(74, 98, 20, 20);
    m_fuhaoMlk = new QPushButton(GBK("["), this, "FuhaoWel");
    m_fuhaoMlk->setGeometry(8, 119, 20, 20);
    m_fuhaoMrk = new QPushButton(GBK("]"), this, "FuhaoWel");
    m_fuhaoMrk->setGeometry(30, 119, 20, 20);
    m_fuhaolk = new QPushButton(GBK("("), this, "Fuhaolk");
    m_fuhaolk->setGeometry(52, 119, 20, 20);
    m_fuhaork = new QPushButton(GBK(")"), this, "Fuhaork");
    m_fuhaork->setGeometry(74, 119, 20, 21);
    m_fuhaox = new QPushButton(GBK("x"), this, "");
    m_fuhaox->setGeometry(8, 140, 20, 20);
    m_fuhaoy = new QPushButton(GBK("y"), this, "");
    m_fuhaoy->setGeometry(30, 140, 20, 20);
    m_fuhaoz = new QPushButton(GBK("z"), this, "");
    m_fuhaoz->setGeometry(52, 140, 20, 20);
    m_fuhaoSpace = new QPushButton(GBK("^"), this, "Fuhaocf");
    m_fuhaoSpace->setGeometry(74, 140, 20, 20);
    m_photo = new QComboBox(FALSE, this);
    m_photo->setGeometry(8, 161, 42, 20);
    m_photo->setEditable(FALSE);
    int i;
    for (i = 0; i < 7; i++)
        m_photo->insertItem(GBK(photo[i].latin1()), i);
    m_photo->setCurrentItem(0);
    m_photo->setMaxCount(6);
    m_other = new QComboBox(FALSE, this);
    m_other->setGeometry(52, 161, 42, 20);
    m_other->setEditable(FALSE);
    for (i = 0; i < 11; i++)
        m_other->insertItem(GBK(other[i].latin1()), i);
    m_other->setCurrentItem(0);
    m_other->setMaxCount(10);

    m_enterBtn = new QPushButton(GBK("确定"), this, "EnterBtn");
    m_enterBtn->setGeometry(50, 191, 40, 21);
    m_enterBtn->setFont(QFont("times", 14));
    m_cancelBtn = new QPushButton(GBK("取消"), this, "CancelBtn");
    m_cancelBtn->setGeometry(130, 191, 40, 21);
    m_cancelBtn->setFont(QFont("times", 14));
    m_deleteBtn = new QPushButton(GBK("删除"), this, "deleteBtn");
    m_deleteBtn->setGeometry(210, 191, 40, 21);
    m_deleteBtn->setFont(QFont("times", 14));

    connect(m_enterBtn, SIGNAL(clicked()), this, SLOT(enterBtnClicked()));
    connect(m_cancelBtn, SIGNAL(clicked()), this, SLOT(reject()));
    connect(m_deleteBtn, SIGNAL(clicked()), this, SLOT(enterFuhaoDelClicked()));
    connect(m_fuhao0, SIGNAL(clicked()), this, SLOT(enterFuhao0Clicked()));
    connect(m_fuhao1, SIGNAL(clicked()), this, SLOT(enterFuhao1Clicked()));
    connect(m_fuhao2, SIGNAL(clicked()), this, SLOT(enterFuhao2Clicked()));
    connect(m_fuhao3, SIGNAL(clicked()), this, SLOT(enterFuhao3Clicked()));
    connect(m_fuhao4, SIGNAL(clicked()), this, SLOT(enterFuhao4Clicked()));
    connect(m_fuhao5, SIGNAL(clicked()), this, SLOT(enterFuhao5Clicked()));
    connect(m_fuhao6, SIGNAL(clicked()), this, SLOT(enterFuhao6Clicked()));
    connect(m_fuhao7, SIGNAL(clicked()), this, SLOT(enterFuhao7Clicked()));
    connect(m_fuhao8, SIGNAL(clicked()), this, SLOT(enterFuhao8Clicked()));
    connect(m_fuhao9, SIGNAL(clicked()), this, SLOT(enterFuhao9Clicked()));
    connect(m_fuhaoDot, SIGNAL(clicked()), this, SLOT(enterFuhaoDotClicked()));
    connect(m_fuhaoadd, SIGNAL(clicked()), this, SLOT(enterFuhaoaddClicked()));
    connect(m_fuhaoDec, SIGNAL(clicked()), this, SLOT(enterFuhaoDecClicked()));
    connect(m_fuhaomul, SIGNAL(clicked()), this, SLOT(enterFuhaomulClicked()));
    connect(m_fuhaoDiv, SIGNAL(clicked()), this, SLOT(enterFuhaoDivClicked()));
    connect(m_fuhaoSpace, SIGNAL(clicked()), this, SLOT(enterFuhaoSpaceClicked()));
    connect(m_fuhaolk, SIGNAL(clicked()), this, SLOT(enterFuhaolkClicked()));
    connect(m_fuhaork, SIGNAL(clicked()), this, SLOT(enterFuhaorkClicked()));
    connect(m_fuhaoMlk, SIGNAL(clicked()), this, SLOT(enterFuhaoMlkClicked()));
    connect(m_fuhaoMrk, SIGNAL(clicked()), this, SLOT(enterFuhaoMrkClicked()));
    connect(m_fuhaoDh, SIGNAL(clicked()), this, SLOT(enterFuhaoDhClicked()));
    connect(m_fuhaox, SIGNAL(clicked()), this, SLOT(enterFuhaoxClicked()));
    connect(m_fuhaoy, SIGNAL(clicked()), this, SLOT(enterFuhaoyClicked()));
    connect(m_fuhaoz, SIGNAL(clicked()), this, SLOT(enterFuhaozClicked()));
    connect(m_photo, SIGNAL(activated(int)), this, SLOT(InputOtherPhoto(int)));
    connect(m_other, SIGNAL(activated(int)), this, SLOT(InputOtherFuhao(int)));
}

void CASFunctionDlg::initTitleWidgets()
{
    static const char *names[] = { "ask" };
    static const char *titles[] = { "帮助" };
    for (int i = 0; i < 1; i++) {
        m_titleButtons[i] = new NK2SkinButton(customBar(), casPixmap(names[i]), casPixmap(QString(names[i]) + "_clk"),
                                              casPixmap(QString(names[i]) + "_gry"), GBK(titles[i]));
        connect(m_titleButtons[i], SIGNAL(clicked()), this, SLOT(procTitleButtonClicked()));
    }
}

void CASFunctionDlg::InputFunction(QString s)
{
    InsertLineEdit(GBK(s.latin1()));
    m_edit->cursorLeft(FALSE);
}

// The help for the function at the cursor
void CASFunctionDlg::procTitleButtonClicked()
{
    // vendor: made for more than one button
    int i;
    for (i = 0; i < 1; i++) {
        if (sender() == m_titleButtons[i])
            break;
    }
    if (i == 0) {
        char name[20];
        int pos = m_edit->cursorPosition();
        if (m_edit->text().length() > 1) {
            COPY_TEXT(m_text, m_edit->text().ascii());
            name[0] = 0;
            int start;
            int i = 0;
            bool found = false;
            for (; i < 100; i++) {
                if (IsCharAlpha1(m_text[i]) && (IsCharAlpha1(m_text[i + 1]) || IsCharDigit1(m_text[i + 1]))
                    && ((i > 0 && !IsCharAlpha1(m_text[i - 1]) && !IsCharDigit1(m_text[i - 1])) || i == 0)) {
                    if (i >= pos && found)
                        break;
                    found = true;
                    start = i;
                    i += 2;
                } else if (m_text[i] == 0) {
                    break;
                }
            }
            if (found) {
                for (i = start + 1; i < 100; i++) {
                    if (!IsCharAlpha1(m_text[i]) && !IsCharDigit1(m_text[i]))
                        break;
                }
#ifndef __mips__
                if (i < 100)                    // vendor: one past the end for a name that reaches it
#endif
                m_text[i] = 0;
                COPY_TEXT(name, m_text + start);
                DMSDrawFuncHelpDlg *dlg = new DMSDrawFuncHelpDlg(name, this);
                dlg->exec();
                delete dlg;
            }
        } else {
            strcpy(name, "allhelp");
            DMSDrawFuncHelpDlg *dlg = new DMSDrawFuncHelpDlg(name, this);
            dlg->exec();
            delete dlg;
        }
    }
}

void CASFunctionDlg::enterFuhao0Clicked()
{
    InsertLineEdit("0");
}

void CASFunctionDlg::enterFuhao1Clicked()
{
    InsertLineEdit("1");
}

void CASFunctionDlg::enterFuhao2Clicked()
{
    InsertLineEdit("2");
}

void CASFunctionDlg::enterFuhao3Clicked()
{
    InsertLineEdit("3");
}

void CASFunctionDlg::enterFuhao4Clicked()
{
    InsertLineEdit("4");
}

void CASFunctionDlg::enterFuhao5Clicked()
{
    InsertLineEdit("5");
}

void CASFunctionDlg::enterFuhao6Clicked()
{
    InsertLineEdit("6");
}

void CASFunctionDlg::enterFuhao7Clicked()
{
    InsertLineEdit("7");
}

void CASFunctionDlg::enterFuhao8Clicked()
{
    InsertLineEdit("8");
}

void CASFunctionDlg::enterFuhao9Clicked()
{
    InsertLineEdit("9");
}

void CASFunctionDlg::enterFuhaoDotClicked()
{
    InsertLineEdit(".");
}

void CASFunctionDlg::enterFuhaoxClicked()
{
    InsertLineEdit(GBK("x"));
}

void CASFunctionDlg::enterFuhaoyClicked()
{
    InsertLineEdit(GBK("y"));
}

void CASFunctionDlg::enterFuhaozClicked()
{
    InsertLineEdit(GBK("z"));
}

void CASFunctionDlg::enterFuhaoDhClicked()
{
    InsertLineEdit(GBK(","));
}

void CASFunctionDlg::enterFuhaoMlkClicked()
{
    InsertLineEdit(GBK("["));
}

void CASFunctionDlg::enterFuhaoMrkClicked()
{
    InsertLineEdit(GBK("]"));
}

void CASFunctionDlg::enterFuhaoaddClicked()
{
    InsertLineEdit("+");
}

void CASFunctionDlg::enterFuhaoDecClicked()
{
    InsertLineEdit("-");
}

void CASFunctionDlg::enterFuhaomulClicked()
{
    InsertLineEdit("*");
}

void CASFunctionDlg::enterFuhaoDivClicked()
{
    InsertLineEdit("/");
}

void CASFunctionDlg::enterFuhaoSpaceClicked()
{
    InsertLineEdit("^");
}

void CASFunctionDlg::enterFuhaolkClicked()
{
    InsertLineEdit("(");
}

void CASFunctionDlg::enterFuhaorkClicked()
{
    InsertLineEdit(")");
}

void CASFunctionDlg::InputOtherPhoto(int index)
{
    InsertLineEdit(GBK(photo[index].latin1()));
}

void CASFunctionDlg::InputOtherFuhao(int index)
{
    if (index == 0)
        InsertLineEdit(GBK("pi"));
    else if (index == 1)
        InsertLineEdit(GBK("inf"));
    else
        InsertLineEdit(GBK(other[index].latin1()));
}

CASFunctionDlg::~CASFunctionDlg()
{
}

void CASFunctionDlg::InsertLineEdit(QString s)
{
    m_edit->insert(s);
    m_edit->setFocus();
}

void CASFunctionDlg::enterFuhaoDelClicked()
{
    m_edit->backspace();
}

bool CASFunctionDlg::IsCharDigit1(char c)
{
    return c >= '0' && c <= '9';
}

bool CASFunctionDlg::IsCharAlpha1(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

void CASFunctionDlg::enterBtnClicked()
{
    accept();
}
