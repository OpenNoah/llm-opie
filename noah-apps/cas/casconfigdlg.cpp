// The settings of cas.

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

bool CASConfigDlg::radianMode = true;
bool CASConfigDlg::configCheck = true;
bool CASConfigDlg::complexMode = false;
QString CASConfigDlg::digitsGIAC("6");

CASConfigDlg::CASConfigDlg(QString digits, bool radian, bool complex, int language, int period, QWidget *parent,
                           const char *name)
    : NMQDialog(parent, name, TRUE)
{
    setCaption(tr("设置"));
    setFixedSize(316, 210);
    clearWFlags(WStyle_ContextHelp);
    initUI(digits, radian, complex, language, period);
}

void CASConfigDlg::initUI(QString digits, bool radian, bool complex, int language, int period)
{
    m_box = new QGroupBox(tr(""), this);
    m_box->setGeometry(4, 4, 308, 156);
    m_box->setFont(QFont("times", 14));

    m_digitsBox = new QGroupBox(tr(""), this);
    m_digitsBox->setGeometry(184, 4, 128, 156);
    m_digitsBox->setFont(QFont("times", 14));

    m_angleGroup = new QButtonGroup(2, Horizontal, 0, this);
    m_angleGroup->setGeometry(9, 24, 110, 21);
    m_radian = new QRadioButton(tr("弧度"), this, "EnterBtn");
    m_radian->setGeometry(9, 24, 55, 21);
    m_radian->setChecked(radian);
    m_degree = new QRadioButton(tr("角度"), this, "EnterBtn");
    m_degree->setGeometry(64, 24, 55, 21);
    m_degree->setChecked(!radian);
    m_angleGroup->insert(m_radian);
    m_angleGroup->insert(m_degree);
    m_angleGroup->setRadioButtonExclusive(TRUE);

    m_numberGroup = new QButtonGroup(2, Horizontal, 0, this);
    m_numberGroup->setGeometry(9, 49, 110, 21);
    m_complex = new QRadioButton(tr("复数"), this, "EnterBtn");
    m_complex->setGeometry(9, 49, 55, 21);
    m_complex->setChecked(complex);
    m_real = new QRadioButton(tr("实数"), this, "EnterBtn");
    m_real->setGeometry(64, 49, 55, 21);
    m_real->setChecked(!complex);
    m_numberGroup->insert(m_complex);
    m_numberGroup->insert(m_real);
    m_numberGroup->setRadioButtonExclusive(TRUE);

    m_group = new QButtonGroup(3, Horizontal, 0, this);
    m_group->setGeometry(9, 74, 110, 21);
    m_chinese = new QRadioButton(tr("中英"), this, "EnterBtn");
    m_chinese->setGeometry(9, 74, 55, 21);
    m_english = new QRadioButton(tr("英英"), this, "EnterBtn");
    m_english->setGeometry(64, 74, 55, 21);
    m_allChinese = new QRadioButton(tr("中中"), this, "EnterBtn");
    m_allChinese->setGeometry(119, 74, 55, 21);
    if (language == 0) {
        m_chinese->setChecked(TRUE);
        m_english->setChecked(FALSE);
        m_allChinese->setChecked(FALSE);
    }
    if (language == 1) {
        m_chinese->setChecked(FALSE);
        m_english->setChecked(TRUE);
        m_allChinese->setChecked(FALSE);
    }
    if (language == 2) {
        m_chinese->setChecked(FALSE);
        m_english->setChecked(FALSE);
        m_allChinese->setChecked(TRUE);
    }
    m_group->insert(m_chinese);
    m_group->insert(m_english);
    m_group->insert(m_allChinese);
    m_group->setRadioButtonExclusive(TRUE);

    m_group = new QButtonGroup(4, Horizontal, 0, this);
    m_group->setGeometry(9, 99, 110, 21);
    m_primary = new QRadioButton(tr("小学"), this, "EnterBtn");
    m_primary->setGeometry(9, 99, 55, 21);
    m_junior = new QRadioButton(tr("初中"), this, "EnterBtn");
    m_junior->setGeometry(64, 99, 55, 21);
    m_senior = new QRadioButton(tr("高中"), this, "EnterBtn");
    m_senior->setGeometry(119, 99, 55, 21);
    m_university = new QRadioButton(tr("大学"), this, "EnterBtn");
    m_university->setGeometry(9, 124, 115, 21);
    if (period == 0) {
        m_primary->setChecked(TRUE);
        m_junior->setChecked(FALSE);
        m_senior->setChecked(FALSE);
        m_university->setChecked(FALSE);
    }
    if (period == 1) {
        m_primary->setChecked(FALSE);
        m_junior->setChecked(TRUE);
        m_senior->setChecked(FALSE);
        m_university->setChecked(FALSE);
    }
    if (period == 2) {
        m_primary->setChecked(FALSE);
        m_junior->setChecked(FALSE);
        m_senior->setChecked(TRUE);
        m_university->setChecked(FALSE);
    }
    if (period == 3) {
        m_primary->setChecked(FALSE);
        m_junior->setChecked(FALSE);
        m_senior->setChecked(FALSE);
        m_university->setChecked(TRUE);
    }
    m_group->insert(m_primary);
    m_group->insert(m_junior);
    m_group->insert(m_senior);
    m_group->insert(m_university);
    m_group->setRadioButtonExclusive(TRUE);

    m_digitsLabel = new QLabel(tr("有效位数"), this);
    m_digitsLabel->setFont(QFont("Times", 15));
    m_digitsLabel->setGeometry(199, 24, 110, 21);
    m_digitsEdit = new QLineEdit(tr(digits.latin1()), this);
    m_digitsEdit->setMaxLength(3);
    m_digitsEdit->setGeometry(199, 47, 70, 23);
    m_digitsEdit->end(TRUE);
    m_digitsEdit->setInputMethodEnable(FALSE);

    m_fuhao0 = new QPushButton(tr("0"), this, "Fuhao0");
    m_fuhao0->setGeometry(199, 100, 18, 20);
    m_fuhao1 = new QPushButton(tr("1"), this, "Fuhao1");
    m_fuhao1->setGeometry(219, 100, 18, 20);
    m_fuhao2 = new QPushButton(tr("2"), this, "Fuhao2");
    m_fuhao2->setGeometry(239, 100, 18, 20);
    m_fuhao3 = new QPushButton(tr("3"), this, "Fuhao3");
    m_fuhao3->setGeometry(259, 100, 18, 20);
    m_fuhao4 = new QPushButton(tr("4"), this, "Fuhao4");
    m_fuhao4->setGeometry(279, 100, 18, 20);
    m_fuhao5 = new QPushButton(tr("5"), this, "Fuhao5");
    m_fuhao5->setGeometry(199, 121, 18, 20);
    m_fuhao6 = new QPushButton(tr("6"), this, "Fuhao6");
    m_fuhao6->setGeometry(219, 121, 18, 20);
    m_fuhao7 = new QPushButton(tr("7"), this, "Fuhao7");
    m_fuhao7->setGeometry(239, 121, 18, 20);
    m_fuhao8 = new QPushButton(tr("8"), this, "Fuhao8");
    m_fuhao8->setGeometry(259, 121, 18, 20);
    m_fuhao9 = new QPushButton(tr("9"), this, "Fuhao9");
    m_fuhao9->setGeometry(279, 121, 18, 20);

    m_enterBtn = new QPushButton(tr("确定"), this, "EnterBtn");
    m_enterBtn->setGeometry(70, 169, 45, 26);
    m_enterBtn->setFont(QFont("times", 16));

    m_cancelBtn = new QPushButton(tr("取消"), this, "CancelBtn");
    m_cancelBtn->setGeometry(135, 169, 45, 26);
    m_cancelBtn->setFont(QFont("times", 16));

    m_deleteBtn = new QPushButton(tr("删除"), this, "deleteBtn");
    m_deleteBtn->setGeometry(200, 169, 45, 26);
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
    configCheck = configIsChanged();
    strcpy(m_digits, m_digitsEdit->text().ascii());
    radianMode = GetRadian();
    complexMode = GetComplex();
    digitsGIAC = m_digitsEdit->text();
    accept();
}

bool CASConfigDlg::configIsChanged()
{
    if (radianMode == GetRadian() && complexMode == GetComplex() && digitsGIAC == m_digitsEdit->text())
        return false;
    return true;
}

int CASConfigDlg::GetApprox()
{
    if (m_chinese->isChecked())
        return 0;
    if (m_english->isChecked())
        return 1;
    if (m_allChinese->isChecked())
        return 2;
#ifndef __mips__
    return 0;                   // vendor: no return; one is always checked
#endif
}

int CASConfigDlg::GetPeriod()
{
    if (m_primary->isChecked())
        return 0;
    if (m_junior->isChecked())
        return 1;
    if (m_senior->isChecked())
        return 2;
    if (m_university->isChecked())
        return 3;
#ifndef __mips__
    return 0;                   // vendor: no return; one is always checked
#endif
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

bool CASConfigDlg::GetRadian()
{
    return m_radian->isChecked();
}
