#include "nk2renfiledlg.h"

#include <iostream>

#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qpushbutton.h>

NK2RenFileDlg::NK2RenFileDlg(const QString& fileName, QWidget* parent, const char* name)
    : NMQDialog(parent, name, true, 0, false), m_fileName(fileName)
{
    setCaption(tr("保存"));
    setFont(QFont("times", 16, 50));
    setFixedSize(200, 90);
    clearWFlags(WStyle_Minimize);
    SetCustomButtons(0);
    initUI();
}

NK2RenFileDlg::~NK2RenFileDlg()
{
    if (m_pLabel)
        delete m_pLabel;
    m_pLabel = 0;
    if (m_pLineEdit)
        delete m_pLineEdit;
    m_pLineEdit = 0;
    if (m_pEnterBtn)
        delete m_pEnterBtn;
    m_pEnterBtn = 0;
    if (m_pCancelBtn)
        delete m_pCancelBtn;
    m_pCancelBtn = 0;
    std::cout << "NK2RenFileDlg::~NK2RenFileDlg()!!!" << std::endl;
}

void NK2RenFileDlg::initUI()
{
    setBackgroundColor(Qt::white);

    m_pLabel = new QLabel(tr("请输入文件名:"), this);
    m_pLabel->setFont(QFont("times", 14, 50));
    m_pLabel->setBackgroundColor(Qt::white);

    m_pLineEdit = new QLineEdit(m_fileName, this);
    m_pLineEdit->setMaxLength(16);
    m_pLineEdit->setFixedWidth(160);
    m_pLineEdit->setBackgroundColor(Qt::white);
    m_pLineEdit->setDefInputMethods(31, 0);

    m_pEnterBtn = new QPushButton(tr("确定"), this, "EnterBtn");
    m_pEnterBtn->setFixedSize(50, 21);
    m_pEnterBtn->setFont(QFont("times", 14, 50));

    m_pCancelBtn = new QPushButton(tr("取消"), this, "CancelBtn");
    m_pCancelBtn->setFixedSize(50, 21);
    m_pCancelBtn->setFont(QFont("times", 14, 50));

    QHBoxLayout* layout = new QHBoxLayout();
    layout->addSpacing(5);
    layout->addWidget(m_pLabel);

    QHBoxLayout* layout2 = new QHBoxLayout();
    layout2->addSpacing(15);
    layout2->addWidget(m_pLineEdit);

    QHBoxLayout* layout3 = new QHBoxLayout();
    layout3->addStretch();
    layout3->addWidget(m_pEnterBtn);
    layout3->addStretch();
    layout3->addWidget(m_pCancelBtn);
    layout3->addStretch();

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->addSpacing(10);
    mainLayout->addLayout(layout);
    mainLayout->addSpacing(5);
    mainLayout->addLayout(layout2);
    mainLayout->addSpacing(5);
    mainLayout->addLayout(layout3);
    mainLayout->addStretch();

    connect(m_pEnterBtn, SIGNAL(clicked()), this, SLOT(enterBtnClicked()));
    connect(m_pCancelBtn, SIGNAL(clicked()), this, SLOT(reject()));
}

QString NK2RenFileDlg::GetButtonImageSrc(WindowDecorationInterface::Button, int) const
{
    return QString("");
}

void NK2RenFileDlg::ButtonClicked(WindowDecorationInterface::Button)
{
}

void NK2RenFileDlg::enterBtnClicked()
{
    QString name = m_pLineEdit->text();
    emit renameFile(name);
    accept();
}
