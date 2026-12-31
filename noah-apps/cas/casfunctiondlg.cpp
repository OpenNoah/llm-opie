// The window of cas in which a question is written.

#include "casfunctiondlg.h"

#include <iostream>
#include <qbuttongroup.h>
#include <qcombobox.h>
#include <qfont.h>
#include <qlineedit.h>
#include <qpushbutton.h>
#include <qregexp.h>
#include <string.h>

#include "casfunction.h"
#include "casfunctionchn.h"
#include "casfunctionchnchn.h"
#include "primarycasfunction.h"
#include "primarycasfunctionchn.h"
#include "primarycasfunctionchnchn.h"
#include "juniorcasfunction.h"
#include "juniorcasfunctionchn.h"
#include "juniorcasfunctionchnchn.h"
#include "seniorcasfunction.h"
#include "seniorcasfunctionchn.h"
#include "seniorcasfunctionchnchn.h"
#include "ccpicture.h"
#include "dmsdrawfunchelpdlg.h"
#include "nk2skinbutton.h"

#ifdef __mips__
#define COPY_TEXT(to, from) strcpy(to, from)        // vendor: no limit
#else
#define COPY_TEXT(to, from) qstrncpy(to, from, sizeof(to))
#endif

int CASFunctionDlg::perHideOrShow;
int CASFunctionDlg::gLanguage;

#include "casfunctionnames.h"

static const QString primaryOther[] = {
    "π", "=", ":=", "<", ">", ";", "!", "%",
};
static const QString other[] = {
    "π", "∞", "=", ":=", "'", "<", ">", ";", "!", "$", "%",
};
static const QString photo[] = {
    "e", "i", "a", "b", "c", "m", "n",
};

CASFunctionDlg::CASFunctionDlg(QString text, QWidget *parent, const char *name, int language, int period)
    : NK2Dialog(parent, "mainwindow", 1, TRUE)
{
    setCaption(tr("输入计算函数"));
    setFixedSize(320, 212);
    clearWFlags(WStyle_ContextHelp);
    initUI(text, language, period);
}

void CASFunctionDlg::initUI(QString text, int language, int period)
{
    initTitleWidgets();
    m_unused = 0;
    m_edit = new QLineEdit(this);
    m_edit->setText(text);
    m_edit->setMaxLength(990);
    m_edit->setGeometry(4, 4, 312, 23);
    m_edit->end(TRUE);
    m_edit->setInputMethodEnable(FALSE);

    m_formulas = new QButtonGroup(tr(""), this);
    m_formulas->setGeometry(101, 31, 215, 151);
    m_formulas->hide();
    m_sqrt = new NK2SkinButton(m_formulas, casPixmap("sqrt"), casPixmap(QString("sqrt") + "_clk"),
                              casPixmap(QString("sqrt") + "_gry"), tr(""));
    m_sqrt->setGeometry(3, 2, 65, 45);
    m_sqrtN = new NK2SkinButton(m_formulas, casPixmap("sqrtN"), casPixmap(QString("sqrtN") + "_clk"),
                              casPixmap(QString("sqrtN") + "_gry"), tr(""));
    m_sqrtN->setGeometry(73, 2, 65, 45);
    m_an = new NK2SkinButton(m_formulas, casPixmap("an"), casPixmap(QString("an") + "_clk"),
                              casPixmap(QString("an") + "_gry"), tr(""));
    m_an->setGeometry(143, 2, 65, 45);
    m_logab = new NK2SkinButton(m_formulas, casPixmap("logab"), casPixmap(QString("logab") + "_clk"),
                              casPixmap(QString("logab") + "_gry"), tr(""));
    m_logab->setGeometry(3, 50, 65, 45);
    m_abs = new NK2SkinButton(m_formulas, casPixmap("abs"), casPixmap(QString("abs") + "_clk"),
                              casPixmap(QString("abs") + "_gry"), tr(""));
    m_abs->setGeometry(73, 50, 65, 45);
    m_vector = new NK2SkinButton(m_formulas, casPixmap("vector"), casPixmap(QString("vector") + "_clk"),
                              casPixmap(QString("vector") + "_gry"), tr(""));
    m_vector->setGeometry(143, 50, 65, 45);
    m_matrix = new NK2SkinButton(m_formulas, casPixmap("matrix"), casPixmap(QString("matrix") + "_clk"),
                              casPixmap(QString("matrix") + "_gry"), tr(""));
    m_matrix->setGeometry(3, 98, 75, 45);
    m_equation = new NK2SkinButton(m_formulas, casPixmap("equation"), casPixmap(QString("equation") + "_clk"),
                              casPixmap(QString("equation") + "_gry"), tr(""));
    m_equation->setGeometry(133, 98, 75, 45);
    m_showsFunctions = true;

    if (period == 0) {
        qDebug("xxxxxxxxxxxxxxxxxxxxx  %d", 1);
        if (language == 1) {
            m_primary = new PrimaryCASFunction(this);
            m_primary->setGeometry(148, 32, 200, 124);
            connect(m_primary, SIGNAL(clickinput(QString)), this, SLOT(InputFunction(QString)));
        } else if (language == 0) {
            m_primaryChn = new PrimaryCASFunctionChn(this);
            m_primaryChn->setGeometry(148, 32, 215, 124);
            connect(m_primaryChn, SIGNAL(clickinput(QString)), this, SLOT(InputFunction(QString)));
        } else if (language == 2) {
            m_primaryChnChn = new PrimaryCASFunctionChnChn(this);
            m_primaryChnChn->setGeometry(148, 32, 215, 124);
            connect(m_primaryChnChn, SIGNAL(clickinput(QString)), this, SLOT(InputFunction(QString)));
        }
        perHideOrShow = 0;
        gLanguage = language;

        m_fuhao7 = new QPushButton(tr("7"), this, "Fuhao7");
        m_fuhao7->setGeometry(8, 35, 40, 23);
        m_fuhao8 = new QPushButton(tr("8"), this, "Fuhao8");
        m_fuhao8->setGeometry(58, 35, 40, 23);
        m_fuhao9 = new QPushButton(tr("9"), this, "Fuhao9");
        m_fuhao9->setGeometry(108, 35, 40, 23);
        m_fuhaoadd = new QPushButton(tr("+"), this, "Fuhaoadd");
        m_fuhaoadd->setGeometry(158, 35, 40, 23);
        m_fuhao4 = new QPushButton(tr("4"), this, "Fuhao4");
        m_fuhao4->setGeometry(8, 59, 40, 23);
        m_fuhao5 = new QPushButton(tr("5"), this, "Fuhao5");
        m_fuhao5->setGeometry(58, 59, 40, 23);
        m_fuhao6 = new QPushButton(tr("6"), this, "Fuhao6");
        m_fuhao6->setGeometry(108, 59, 40, 23);
        m_fuhaoDec = new QPushButton(tr("-"), this, "FuhaoWec");
        m_fuhaoDec->setGeometry(158, 59, 40, 23);
        m_fuhao1 = new QPushButton(tr("1"), this, "Fuhao1");
        m_fuhao1->setGeometry(8, 83, 40, 23);
        m_fuhao2 = new QPushButton(tr("2"), this, "Fuhao2");
        m_fuhao2->setGeometry(58, 83, 40, 23);
        m_fuhao3 = new QPushButton(tr("3"), this, "Fuhao3");
        m_fuhao3->setGeometry(108, 83, 40, 23);
        m_fuhaomul = new QPushButton(tr("×"), this, "Fuhaomul");
        m_fuhaomul->setGeometry(158, 83, 40, 23);
        m_fuhao0 = new QPushButton(tr("0"), this, "Fuhao0");
        m_fuhao0->setGeometry(8, 107, 40, 23);
        m_fuhaoDot = new QPushButton(tr("."), this, "");
        m_fuhaoDot->setGeometry(58, 107, 40, 23);
        m_fuhaoDh = new QPushButton(tr(","), this, "");
        m_fuhaoDh->setGeometry(108, 107, 40, 23);
        m_fuhaoDiv = new QPushButton(tr("÷"), this, "");
        m_fuhaoDiv->setGeometry(158, 107, 40, 23);
        m_fuhaoMlk = new QPushButton(tr("["), this, "FuhaoWel");
        m_fuhaoMlk->setGeometry(8, 131, 40, 23);
        m_fuhaoMrk = new QPushButton(tr("]"), this, "FuhaoWel");
        m_fuhaoMrk->setGeometry(58, 131, 40, 23);
        m_fuhaolk = new QPushButton(tr("("), this, "Fuhaolk");
        m_fuhaolk->setGeometry(108, 131, 40, 23);
        m_fuhaork = new QPushButton(tr(")"), this, "Fuhaork");
        m_fuhaork->setGeometry(158, 131, 40, 23);
        m_fuhaox = new QPushButton(tr("x"), this, "");
        m_fuhaox->setGeometry(8, 155, 40, 23);
        m_fuhaoy = new QPushButton(tr("y"), this, "");
        m_fuhaoy->setGeometry(58, 155, 40, 23);
        m_fuhaoz = new QPushButton(tr("z"), this, "");
        m_fuhaoz->setGeometry(108, 155, 40, 23);
        m_other = new QComboBox(FALSE, this);
        m_other->setGeometry(158, 155, 40, 23);
        m_other->setEditable(FALSE);
        for (int i = 0; i < 8; i++)
            m_other->insertItem(tr(primaryOther[i].latin1()), i);
        m_other->setCurrentItem(0);
        m_other->setMaxCount(7);
    } else {
        if (period == 1) {
            qDebug("cccccccccccccccccccccccccc   %d", 1);
            if (language == 1) {
                m_junior = new JuniorCASFunction(this);
                m_junior->setGeometry(96, 31, 200, 126);
                connect(m_junior, SIGNAL(clickinput(QString)), this, SLOT(InputFunction(QString)));
            } else if (language == 0) {
                m_juniorChn = new JuniorCASFunctionChn(this);
                m_juniorChn->setGeometry(96, 31, 215, 126);
                connect(m_juniorChn, SIGNAL(clickinput(QString)), this, SLOT(InputFunction(QString)));
            } else if (language == 2) {
                m_juniorChnChn = new JuniorCASFunctionChnChn(this);
                m_juniorChnChn->setGeometry(96, 31, 215, 126);
                connect(m_juniorChnChn, SIGNAL(clickinput(QString)), this, SLOT(InputFunction(QString)));
            }
            perHideOrShow = 1;
            gLanguage = language;
        } else if (period == 2) {
            qDebug("gggggggggggggggggggggg   %d", 1);
            if (language == 1) {
                m_senior = new SeniorCASFunction(this);
                m_senior->setGeometry(96, 31, 200, 126);
                connect(m_senior, SIGNAL(clickinput(QString)), this, SLOT(InputFunction(QString)));
            } else if (language == 0) {
                m_seniorChn = new SeniorCASFunctionChn(this);
                m_seniorChn->setGeometry(96, 31, 215, 126);
                connect(m_seniorChn, SIGNAL(clickinput(QString)), this, SLOT(InputFunction(QString)));
            } else if (language == 2) {
                m_seniorChnChn = new SeniorCASFunctionChnChn(this);
                m_seniorChnChn->setGeometry(96, 31, 215, 126);
                connect(m_seniorChnChn, SIGNAL(clickinput(QString)), this, SLOT(InputFunction(QString)));
            }
            perHideOrShow = 2;
            gLanguage = language;
        } else if (period == 3) {
            qDebug("dddddddddddddddddddddd   %d", 1);
            if (language == 1) {
                m_function = new CASFunction(this);
                m_function->setGeometry(96, 31, 200, 126);
                connect(m_function, SIGNAL(clickinput(QString)), this, SLOT(InputFunction(QString)));
            } else if (language == 0) {
                m_functionChn = new CASFunctionChn(this);
                m_functionChn->setGeometry(96, 31, 215, 126);
                connect(m_functionChn, SIGNAL(clickinput(QString)), this, SLOT(InputFunction(QString)));
            } else if (language == 2) {
                m_functionChnChn = new CASFunctionChnChn(this);
                m_functionChnChn->setGeometry(96, 31, 215, 126);
                connect(m_functionChnChn, SIGNAL(clickinput(QString)), this, SLOT(InputFunction(QString)));
            }
            perHideOrShow = 3;
            gLanguage = language;
        }

        m_fuhao7 = new QPushButton(tr("7"), this, "Fuhao7");
        m_fuhao7->setGeometry(8, 35, 20, 20);
        m_fuhao8 = new QPushButton(tr("8"), this, "Fuhao8");
        m_fuhao8->setGeometry(30, 35, 20, 20);
        m_fuhao9 = new QPushButton(tr("9"), this, "Fuhao9");
        m_fuhao9->setGeometry(52, 35, 20, 20);
        m_fuhaoadd = new QPushButton(tr("+"), this, "Fuhaoadd");
        m_fuhaoadd->setGeometry(74, 35, 20, 20);
        m_fuhao4 = new QPushButton(tr("4"), this, "Fuhao4");
        m_fuhao4->setGeometry(8, 56, 20, 20);
        m_fuhao5 = new QPushButton(tr("5"), this, "Fuhao5");
        m_fuhao5->setGeometry(30, 56, 20, 20);
        m_fuhao6 = new QPushButton(tr("6"), this, "Fuhao6");
        m_fuhao6->setGeometry(52, 56, 20, 20);
        m_fuhaoDec = new QPushButton(tr("-"), this, "FuhaoWec");
        m_fuhaoDec->setGeometry(74, 56, 20, 20);
        m_fuhao1 = new QPushButton(tr("1"), this, "Fuhao1");
        m_fuhao1->setGeometry(8, 77, 20, 20);
        m_fuhao2 = new QPushButton(tr("2"), this, "Fuhao2");
        m_fuhao2->setGeometry(30, 77, 20, 20);
        m_fuhao3 = new QPushButton(tr("3"), this, "Fuhao3");
        m_fuhao3->setGeometry(52, 77, 20, 20);
        m_fuhaomul = new QPushButton(tr("*"), this, "Fuhaomul");
        m_fuhaomul->setGeometry(74, 77, 20, 21);
        m_fuhao0 = new QPushButton(tr("0"), this, "Fuhao0");
        m_fuhao0->setGeometry(8, 98, 20, 20);
        m_fuhaoDot = new QPushButton(tr("."), this, "");
        m_fuhaoDot->setGeometry(30, 98, 20, 20);
        m_fuhaoDh = new QPushButton(tr(","), this, "");
        m_fuhaoDh->setGeometry(52, 98, 20, 20);
        m_fuhaoDiv = new QPushButton(tr("/"), this, "");
        m_fuhaoDiv->setGeometry(74, 98, 20, 20);
        m_fuhaoMlk = new QPushButton(tr("["), this, "FuhaoWel");
        m_fuhaoMlk->setGeometry(8, 119, 20, 20);
        m_fuhaoMrk = new QPushButton(tr("]"), this, "FuhaoWel");
        m_fuhaoMrk->setGeometry(30, 119, 20, 20);
        m_fuhaolk = new QPushButton(tr("("), this, "Fuhaolk");
        m_fuhaolk->setGeometry(52, 119, 20, 20);
        m_fuhaork = new QPushButton(tr(")"), this, "Fuhaork");
        m_fuhaork->setGeometry(74, 119, 20, 21);
        m_fuhaox = new QPushButton(tr("x"), this, "");
        m_fuhaox->setGeometry(8, 140, 20, 20);
        m_fuhaoy = new QPushButton(tr("y"), this, "");
        m_fuhaoy->setGeometry(30, 140, 20, 20);
        m_fuhaoz = new QPushButton(tr("z"), this, "");
        m_fuhaoz->setGeometry(52, 140, 20, 20);
        m_fuhaoSpace = new QPushButton(tr("^"), this, "Fuhaocf");
        m_fuhaoSpace->setGeometry(74, 140, 20, 20);
        m_photo = new QComboBox(FALSE, this);
        m_photo->setGeometry(8, 161, 42, 20);
        m_photo->setEditable(FALSE);
        int i;
        for (i = 0; i < 7; i++)
            m_photo->insertItem(tr(photo[i].latin1()), i);
        m_photo->setCurrentItem(0);
        m_photo->setMaxCount(6);
        m_other = new QComboBox(FALSE, this);
        m_other->setGeometry(54, 161, 40, 20);
        m_other->setEditable(FALSE);
        for (i = 0; i < 11; i++)
            m_other->insertItem(tr(other[i].latin1()), i);
        m_other->setCurrentItem(0);
        m_other->setMaxCount(10);
    }

    m_enterBtn = new QPushButton(tr("确定"), this, "EnterBtn");
    m_enterBtn->setGeometry(50, 188, 45, 25);
    m_enterBtn->setFont(QFont("times", 14));

    m_cancelBtn = new QPushButton(tr("取消"), this, "CancelBtn");
    m_cancelBtn->setGeometry(130, 188, 45, 25);
    m_cancelBtn->setFont(QFont("times", 14));

    m_deleteBtn = new QPushButton(tr("删除"), this, "deleteBtn");
    m_deleteBtn->setGeometry(210, 188, 45, 25);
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
    if (period != 0)
        connect(m_fuhaoSpace, SIGNAL(clicked()), this, SLOT(enterFuhaoSpaceClicked()));
    connect(m_fuhaolk, SIGNAL(clicked()), this, SLOT(enterFuhaolkClicked()));
    connect(m_fuhaork, SIGNAL(clicked()), this, SLOT(enterFuhaorkClicked()));
    connect(m_fuhaoMlk, SIGNAL(clicked()), this, SLOT(enterFuhaoMlkClicked()));
    connect(m_fuhaoMrk, SIGNAL(clicked()), this, SLOT(enterFuhaoMrkClicked()));
    connect(m_fuhaoDh, SIGNAL(clicked()), this, SLOT(enterFuhaoDhClicked()));
    connect(m_fuhaox, SIGNAL(clicked()), this, SLOT(enterFuhaoxClicked()));
    connect(m_fuhaoy, SIGNAL(clicked()), this, SLOT(enterFuhaoyClicked()));
    connect(m_fuhaoz, SIGNAL(clicked()), this, SLOT(enterFuhaozClicked()));
    connect(m_sqrt, SIGNAL(clicked()), this, SLOT(enterSqrtClicked()));
    connect(m_sqrtN, SIGNAL(clicked()), this, SLOT(enterSqrtNClicked()));
    connect(m_an, SIGNAL(clicked()), this, SLOT(enterAnClicked()));
    connect(m_logab, SIGNAL(clicked()), this, SLOT(enterLogabClicked()));
    connect(m_abs, SIGNAL(clicked()), this, SLOT(enterAbsClicked()));
    connect(m_vector, SIGNAL(clicked()), this, SLOT(enterVectorClicked()));
    connect(m_matrix, SIGNAL(clicked()), this, SLOT(enterMatrixClicked()));
    connect(m_equation, SIGNAL(clicked()), this, SLOT(enterEquationClicked()));
    if (period != 0) {
        connect(m_photo, SIGNAL(activated(int)), this, SLOT(InputOtherPhoto(int)));
        connect(m_other, SIGNAL(activated(int)), this, SLOT(InputOtherFuhao(int)));
    } else {
        connect(m_other, SIGNAL(activated(int)), this, SLOT(InputPrimaryOtherFuhao(int)));
    }
    qDebug("guoguoguoguoguogugu");
}

void CASFunctionDlg::initTitleWidgets()
{
    static const char *titles[] = { "帮助", "公式输入" };
    static const char *names[] = { "ask", "change" };
    for (int i = 0; i < 2; i++) {
        m_titleButtons[i] = new NK2SkinButton(customBar(), casPixmap(names[i]), casPixmap(QString(names[i]) + "_clk"),
                                              casPixmap(QString(names[i]) + "_gry"), tr(titles[i]));
        connect(m_titleButtons[i], SIGNAL(clicked()), this, SLOT(procTitleButtonClicked()));
    }
}

// The first button: the help for the function at the cursor. The other one changes between the lists and the formulas.
void CASFunctionDlg::procTitleButtonClicked()
{
    int i;
    for (i = 0; i < 2; i++) {
        if (sender() == m_titleButtons[i])
            break;
    }
    qDebug("i = %d", i);
    if (i == 0) {
        QString example;
        int pos = m_edit->cursorPosition();
        qDebug("cur is   %d\n", pos);
        if (m_edit->text().length() > 1) {
            {
                QString s = m_edit->text();
                if (s.utf8().length() != s.length()) {
                    // The Chinese characters around the cursor; behind other characters the last ones before the cursor, at
                    // the start of the line the first ones
                    QString word;
                    QString back;
                    QChar c = s.at(pos);
                    if (pos == s.length()) {
                        while (c.unicode() < 256 && pos > 0) {
                            pos--;
                            c = s.at(pos);
                        }
                        while (c.unicode() >= 256 && pos >= 0) {
                            back += c;
                            pos--;
                            if (pos >= 0)
                                c = s.at(pos);
                        }
                        for (int k = back.length() - 1; k >= 0; k--)
                            word += back.at(k);
                    } else if (pos == 0) {
                        while (c.unicode() < 256 && pos < s.length()) {
                            pos++;
                            c = s.at(pos);
                        }
                        while (c.unicode() >= 256 && pos < s.length()) {
                            word += c;
                            pos++;
                            if (pos <= s.length())
                                c = s.at(pos);
                        }
                    } else {
                        c = s.at(pos);
                        QChar before = s.at(pos - 1);
                        if (c.unicode() < 256) {
                            while (before.unicode() < 256 && pos > 1) {
                                pos--;
                                before = s.at(pos - 1);
                            }
                            if (before.unicode() < 256) {
                                word += QString("allhelp");
                            } else {
                                while (before.unicode() >= 256 && pos > 0) {
                                    back += before;
                                    pos--;
                                    if (pos > 0)
                                        before = s.at(pos - 1);
                                }
                                for (int k = back.length() - 1; k >= 0; k--)
                                    word += back.at(k);
                            }
                        } else if (before.unicode() >= 256) {
                            int n = pos;
                            while (before.unicode() >= 256 && n > 0) {
                                back += before;
                                n--;
                                if (n > 0)
                                    before = s.at(n - 1);
                            }
                            for (int k = back.length() - 1; k >= 0; k--)
                                word += back.at(k);
                            while (c.unicode() >= 256 && pos < s.length()) {
                                word += c;
                                pos++;
                                if (pos <= s.length())
                                    c = s.at(pos);
                            }
                        } else {
                            // vendor: looks before the cursor although the word begins at the cursor
                            while (before.unicode() < 256 && pos > 1) {
                                pos--;
                                before = s.at(pos - 1);
                            }
                            if (before.unicode() < 256) {
                                word += QString("allhelp");
                            } else {
                                while (before.unicode() >= 256 && pos > 0) {
                                    back += before;
                                    pos--;
                                    if (pos > 0)
                                        before = s.at(pos - 1);
                                }
                                for (int k = back.length() - 1; k >= 0; k--)
                                    word += back.at(k);
                            }
                        }
                    }
                    for (int k = 0; k < FUNCTION_NAMES; k++)
                        word = word.replace(QRegExp(chineseNames[k]), englishNames[k]);
                    if (word.utf8().length() != word.length())
                        word.replace(0, word.length(), "allhelp");
                    COPY_TEXT(m_text, word.ascii());
#ifdef __mips__
                    m_text[strlen(word.ascii())] = 0;
#endif
                    char name[20];
                    name[0] = 0;
                    COPY_TEXT(name, m_text);
                    qDebug("tt buffer  :%s,%s,%s", example.latin1(), name, m_text);
                    DMSDrawFuncHelpDlg *dlg = new DMSDrawFuncHelpDlg(example, name, this);
                    dlg->showMaximized();
                    dlg->exec();
                    delete dlg;
                } else {
                    qDebug("BBBBBBBBBBBBBBBb   %s\n", s.latin1());
                    COPY_TEXT(m_text, s.ascii());
#ifdef __mips__
                    m_text[strlen(s.ascii())] = 0;
#endif
                    qDebug("ccccccccccccccc    %s", m_text);
                    char name[20];
                    name[0] = 0;
                    int start;
#ifndef __mips__
                    start = 0;                      // vendor: not set, but printed
#endif
                    bool found = false;
                    int k;
                    for (k = 0; k < strlen(m_text); k++) {
                        if (IsCharAlpha1(m_text[k]) && (IsCharAlpha1(m_text[k + 1]) || IsCharDigit1(m_text[k + 1]))
                            && ((k > 0 && !IsCharAlpha1(m_text[k - 1]) && !IsCharDigit1(m_text[k - 1])) || k == 0)) {
                            if (k >= pos && found)
                                break;
                            found = true;
                            start = k;
                            k += 2;
                        } else if (m_text[k] == 0) {
                            break;
                        }
                    }
                    qDebug("------------- %s,   %d,   %s\n", m_text, start, name);
                    if (found) {
                        for (k = start + 1; k < 100; k++) {
                            if (!IsCharAlpha1(m_text[k]) && !IsCharDigit1(m_text[k]))
                                break;
                        }
                        qDebug("m_pString1 is :%s,%d,%d", m_text, k, start);
#ifndef __mips__
                        if (k < 100)                    // vendor: one past the end for a name that reaches it
#endif
                        m_text[k] = 0;
                        qDebug("m_pString1+j is :%s", m_text + start);
                        COPY_TEXT(name, m_text + start);
                        qDebug("tt buffer  :%s,%s,%s", example.latin1(), name, m_text);
                    } else {
                        strcpy(name, "allhelp");
                    }
                    DMSDrawFuncHelpDlg *dlg = new DMSDrawFuncHelpDlg(example, name, this);
                    dlg->showMaximized();
                    dlg->exec();
                    delete dlg;
                }
            }
            if (example.length() != 0)
                m_edit->setText(example);
        } else {
            char name[20];
            strcpy(name, "allhelp");
            DMSDrawFuncHelpDlg *dlg = new DMSDrawFuncHelpDlg(example, name, this);
            dlg->showMaximized();
            dlg->exec();
            delete dlg;
        }
    } else {
        qDebug("fffffffffffffffffffffffffffffffff");
        if (m_showsFunctions) {
            qDebug("111111111  %d", perHideOrShow);
            if (perHideOrShow != 0) {
                QWidget *lists;
                if (perHideOrShow == 1) {
                    if (gLanguage == 1)
                        lists = m_junior;
                    else if (gLanguage == 0)
                        lists = m_juniorChn;
                    else if (gLanguage == 2)
                        lists = m_juniorChnChn;
                    else
                        lists = m_functionChnChn;
                } else if (perHideOrShow == 2) {
                    if (gLanguage == 1)
                        lists = m_senior;
                    else if (gLanguage == 0)
                        lists = m_seniorChn;
                    else if (gLanguage == 2)
                        lists = m_seniorChnChn;
                    else
                        lists = m_functionChnChn;
                } else if (perHideOrShow == 3) {
                    if (gLanguage == 1)
                        lists = m_function;
                    else if (gLanguage == 0)
                        lists = m_functionChn;
                    else if (gLanguage == 2)
                        lists = m_functionChnChn;
                    else
                        lists = m_functionChnChn;
                } else {
                    lists = m_functionChnChn;
                }
                lists->hide();
                m_formulas->show();
            }
        } else {
            qDebug("222222222  %d", perHideOrShow);
            if (perHideOrShow != 0) {
                QWidget *lists;
                if (perHideOrShow == 1) {
                    if (gLanguage == 1)
                        lists = m_junior;
                    else if (gLanguage == 0)
                        lists = m_juniorChn;
                    else if (gLanguage == 2)
                        lists = m_juniorChnChn;
                    else
                        lists = m_functionChnChn;
                } else if (perHideOrShow == 2) {
                    if (gLanguage == 1)
                        lists = m_senior;
                    else if (gLanguage == 0)
                        lists = m_seniorChn;
                    else if (gLanguage == 2)
                        lists = m_seniorChnChn;
                    else
                        lists = m_functionChnChn;
                } else if (perHideOrShow == 3) {
                    if (gLanguage == 1)
                        lists = m_function;
                    else if (gLanguage == 0)
                        lists = m_functionChn;
                    else if (gLanguage == 2)
                        lists = m_functionChnChn;
                    else
                        lists = m_functionChnChn;
                } else {
                    lists = m_functionChnChn;
                }
                lists->show();
                m_formulas->hide();
            }
        }
        m_showsFunctions = !m_showsFunctions;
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
    InsertLineEdit(tr("x"));
}

void CASFunctionDlg::enterFuhaoyClicked()
{
    InsertLineEdit(tr("y"));
}

void CASFunctionDlg::enterFuhaozClicked()
{
    InsertLineEdit(tr("z"));
}

void CASFunctionDlg::enterFuhaoDhClicked()
{
    InsertLineEdit(tr(","));
}

void CASFunctionDlg::enterFuhaoMlkClicked()
{
    InsertLineEdit(tr("["));
}

void CASFunctionDlg::enterFuhaoMrkClicked()
{
    InsertLineEdit(tr("]"));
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

void CASFunctionDlg::enterSqrtClicked()
{
    InsertLineEdit("sqrt(a)");
}

void CASFunctionDlg::enterSqrtNClicked()
{
    InsertLineEdit("(a)^(1/n)");
}

void CASFunctionDlg::enterAnClicked()
{
    InsertLineEdit("a^n");
}

void CASFunctionDlg::enterLogabClicked()
{
    InsertLineEdit("logb(a,b)");
}

void CASFunctionDlg::enterAbsClicked()
{
    InsertLineEdit("abs(x)");
}

void CASFunctionDlg::enterVectorClicked()
{
    InsertLineEdit("[a,b]");
}

void CASFunctionDlg::enterMatrixClicked()
{
    InsertLineEdit("[[A],[B]]");
}

void CASFunctionDlg::enterEquationClicked()
{
    InsertLineEdit("solve([f(x,y)=0,g(x,y)=0],[x,y])");
}

void CASFunctionDlg::InputOtherPhoto(int index)
{
    InsertLineEdit(tr(photo[index].latin1()));
}

void CASFunctionDlg::InputPrimaryOtherFuhao(int index)
{
    if (index == 0)
        InsertLineEdit(tr("pi"));
    else
        InsertLineEdit(tr(primaryOther[index].latin1()));
}

void CASFunctionDlg::InputOtherFuhao(int index)
{
    if (index == 0)
        InsertLineEdit(tr("pi"));
    else if (index == 1)
        InsertLineEdit(tr("inf"));
    else
        InsertLineEdit(tr(other[index].latin1()));
}

void CASFunctionDlg::InputFunction(QString s)
{
    InsertLineEdit(s);
    m_edit->cursorLeft(FALSE);
}

void CASFunctionDlg::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    if (e->key() == Key_F2)
        return;
    if (e->key() == Key_F3)
        return;
    if (e->key() == Key_F4)
        return;
    if (e->key() == Key_F5)
        return;
    if (e->key() == Key_F9)
        return;
    if (e->key() == Key_F10)
        return;
    if (e->key() == Key_Menu)
        return;
    NK2Dialog::keyPressEvent(e);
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
