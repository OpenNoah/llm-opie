// The settings of prg.

#include "casconfigdlg.h"

#include <iostream>
#include <qbuttongroup.h>
#include <qfont.h>
#include <qgroupbox.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qpushbutton.h>
#include <qradiobutton.h>
#include <string.h>

CASConfigDlg::CASConfigDlg(QString digits, bool radian, bool complex, bool approx, QWidget *parent, const char *name)
    : NMQDialog(parent, name, TRUE)
{
    setCaption(tr("设置"));
    setFixedSize(250, 160);
    clearWFlags(WStyle_ContextHelp);
    initUI(digits, radian, complex, approx);
}

void CASConfigDlg::initUI(QString digits, bool radian, bool complex, bool approx)
{
    m_box = new QGroupBox(tr(""), this);
    m_box->setGeometry(4, 4, 242, 121);
    m_box->setFont(QFont("times", 14));

    m_digitsBox = new QGroupBox(tr(""), this);
    m_digitsBox->setGeometry(124, 4, 121, 121);
    m_digitsBox->setFont(QFont("times", 14));

    m_angleGroup = new QButtonGroup(2, Horizontal, 0, this);
    m_angleGroup->setGeometry(9, 20, 110, 21);
    m_radian = new QRadioButton(tr("弧度"), this, "EnterBtn");
    m_radian->setGeometry(9, 20, 55, 21);
    m_radian->setChecked(radian);
    m_degree = new QRadioButton(tr("角度"), this, "EnterBtn");
    m_degree->setGeometry(64, 20, 55, 21);
    m_degree->setChecked(!radian);
    m_angleGroup->insert(m_radian);
    m_angleGroup->insert(m_degree);
    m_angleGroup->setRadioButtonExclusive(TRUE);

    m_numberGroup = new QButtonGroup(2, Horizontal, 0, this);
    m_numberGroup->setGeometry(9, 50, 110, 21);
    m_complex = new QRadioButton(tr("复数"), this, "EnterBtn");
    m_complex->setGeometry(9, 50, 55, 21);
    m_complex->setChecked(complex);
    m_real = new QRadioButton(tr("实数"), this, "EnterBtn");
    m_real->setGeometry(64, 50, 55, 21);
    m_real->setChecked(!complex);
    m_numberGroup->insert(m_complex);
    m_numberGroup->insert(m_real);
    m_numberGroup->setRadioButtonExclusive(TRUE);

    m_approxGroup = new QButtonGroup(2, Horizontal, 0, this);
    m_approxGroup->setGeometry(9, 80, 110, 21);
    m_approx = new QRadioButton(tr("中文"), this, "EnterBtn");
    m_approx->setGeometry(9, 80, 55, 21);
    m_approx->setChecked(approx);
    m_exact = new QRadioButton(tr("英文"), this, "EnterBtn");
    m_exact->setGeometry(64, 80, 55, 21);
    m_exact->setChecked(!approx);
    m_approxGroup->insert(m_approx);
    m_approxGroup->insert(m_exact);
    m_approxGroup->setRadioButtonExclusive(TRUE);

    m_digitsLabel = new QLabel(tr("有效位数"), this);
    m_digitsLabel->setGeometry(134, 20, 80, 21);
    m_digitsEdit = new QLineEdit(tr(digits.latin1()), this);
    m_digitsEdit->setMaxLength(3);
    m_digitsEdit->setGeometry(134, 43, 60, 23);
    m_digitsEdit->end(TRUE);
    m_digitsEdit->setInputMethodEnable(FALSE);

    m_fuhao0 = new QPushButton(tr("0"), this, "Fuhao0");
    m_fuhao0->setGeometry(134, 75, 18, 20);
    m_fuhao1 = new QPushButton(tr("1"), this, "Fuhao1");
    m_fuhao1->setGeometry(154, 75, 18, 20);
    m_fuhao2 = new QPushButton(tr("2"), this, "Fuhao2");
    m_fuhao2->setGeometry(174, 75, 18, 20);
    m_fuhao3 = new QPushButton(tr("3"), this, "Fuhao3");
    m_fuhao3->setGeometry(194, 75, 18, 20);
    m_fuhao4 = new QPushButton(tr("4"), this, "Fuhao4");
    m_fuhao4->setGeometry(214, 75, 18, 20);
    m_fuhao5 = new QPushButton(tr("5"), this, "Fuhao5");
    m_fuhao5->setGeometry(134, 96, 18, 20);
    m_fuhao6 = new QPushButton(tr("6"), this, "Fuhao6");
    m_fuhao6->setGeometry(154, 96, 18, 20);
    m_fuhao7 = new QPushButton(tr("7"), this, "Fuhao7");
    m_fuhao7->setGeometry(174, 96, 18, 20);
    m_fuhao8 = new QPushButton(tr("8"), this, "Fuhao8");
    m_fuhao8->setGeometry(194, 96, 18, 20);
    m_fuhao9 = new QPushButton(tr("9"), this, "Fuhao9");
    m_fuhao9->setGeometry(214, 96, 18, 20);

    m_enterBtn = new QPushButton(tr("确定"), this, "EnterBtn");
    m_enterBtn->setGeometry(45, 132, 40, 23);
    m_enterBtn->setFont(QFont("times", 16));

    m_cancelBtn = new QPushButton(tr("取消"), this, "CancelBtn");
    m_cancelBtn->setGeometry(105, 132, 40, 23);
    m_cancelBtn->setFont(QFont("times", 16));

    m_deleteBtn = new QPushButton(tr("删除"), this, "deleteBtn");
    m_deleteBtn->setGeometry(165, 132, 40, 23);
    m_deleteBtn->setFont(QFont("times", 16));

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
    connect(m_enterBtn, SIGNAL(clicked()), this, SLOT(enterBtnClicked()));
    connect(m_cancelBtn, SIGNAL(clicked()), this, SLOT(reject()));
    connect(m_deleteBtn, SIGNAL(clicked()), this, SLOT(DeleteClicked()));
}

void CASConfigDlg::enterFuhao0Clicked()
{
    m_digitsEdit->insert("0");
}

void CASConfigDlg::enterFuhao1Clicked()
{
    m_digitsEdit->insert("1");
}

void CASConfigDlg::enterFuhao2Clicked()
{
    m_digitsEdit->insert("2");
}

void CASConfigDlg::enterFuhao3Clicked()
{
    m_digitsEdit->insert("3");
}

void CASConfigDlg::enterFuhao4Clicked()
{
    m_digitsEdit->insert("4");
}

void CASConfigDlg::enterFuhao5Clicked()
{
    m_digitsEdit->insert("5");
}

void CASConfigDlg::enterFuhao6Clicked()
{
    m_digitsEdit->insert("6");
}

void CASConfigDlg::enterFuhao7Clicked()
{
    m_digitsEdit->insert("7");
}

void CASConfigDlg::enterFuhao8Clicked()
{
    m_digitsEdit->insert("8");
}

void CASConfigDlg::enterFuhao9Clicked()
{
    m_digitsEdit->insert("9");
}

void CASConfigDlg::enterBtnClicked()
{
    strcpy(m_digits, m_digitsEdit->text().ascii());
    accept();
}

bool CASConfigDlg::GetApprox()
{
    return m_approx->isChecked();
}

bool CASConfigDlg::GetRadian()
{
    return m_radian->isChecked();
}

CASConfigDlg::~CASConfigDlg()
{
    delete m_enterBtn;
    m_enterBtn = 0;
    delete m_cancelBtn;
    m_cancelBtn = 0;
}

void CASConfigDlg::DeleteClicked()
{
    m_digitsEdit->backspace();
}

bool CASConfigDlg::GetComplex()
{
    return m_complex->isChecked();
}
