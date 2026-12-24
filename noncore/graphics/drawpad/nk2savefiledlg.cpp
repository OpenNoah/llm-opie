#include "nk2savefiledlg.h"

#include "mycombobox.h"
#include "qembed.h"

#include <iostream>

#include <qpe/global.h>
#include <qpe/qpeapplication.h>

#include <qlabel.h>
#include <qlayout.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include <qregexp.h>

const char* TextName[] = { "*.bmp", "*.png", "*.jpg" };

MyLineEdit::MyLineEdit(const QString& text, QWidget* parent, const char* name)
    : QLineEdit(text, parent, name)
{
}

void MyLineEdit::keyPressEvent(QKeyEvent* e)
{
    std::cout << "-----fjkdfjfk:-------" << std::endl;
    if (e->key() == Key_Enter)
        std::cout << "-----fjkdfjfk: Enter---" << std::endl;
    if (e->key() == Key_Return)
        std::cout << "-----fjkdfjfk: 4100---" << std::endl;
    if (e->key() == Key_Return)
        std::cout << "-----fjkdfjfk: return---" << std::endl;
}

NK2SaveFileDlg::NK2SaveFileDlg(QString& fileName, QString format, QWidget* parent, const char* name)
    : NMQDialog(parent, name, true, 0, true), m_fileName(fileName), m_format(format)
{
    setCaption(tr("保存"));
    setFont(QFont("times", 16, 50));
    clearWFlags(WStyle_Minimize);
    clearWFlags(WStyle_ContextHelp);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    SetCustomButtons(0);
    initUI();
}

NK2SaveFileDlg::~NK2SaveFileDlg()
{
    Global::hideInputMethod();
    if (m_pNameLabel)
        delete m_pNameLabel;
    m_pNameLabel = 0;
    if (m_pLineEdit)
        delete m_pLineEdit;
    m_pLineEdit = 0;
    if (m_pEnterBtn)
        delete m_pEnterBtn;
    m_pEnterBtn = 0;
    if (m_pCancelBtn)
        delete m_pCancelBtn;
    m_pCancelBtn = 0;
}

void NK2SaveFileDlg::initUI()
{
    QPixmap back;
    back.convertFromImage(qembed_findImage_utility("saveback"));
    setBackgroundPixmap(back);
    setFixedSize(320, 240);

    m_pNameLabel = new QLabel(tr(" 文件名:"), this);
    m_pNameLabel->setFixedWidth(70);
    m_pNameLabel->setBackgroundOrigin(ParentOrigin);
    m_pNameLabel->setBackgroundPixmap(back);

    m_pLineEdit = new QLineEdit(m_fileName, this);
    m_pLineEdit->setMaxLength(16);
    m_pLineEdit->setFixedWidth(180);
    m_pLineEdit->setBackgroundColor(Qt::red);
    m_pLineEdit->setDefInputMethods(14363, 1);
    m_pLineEdit->setFocus();

    m_pTypeLabel = new QLabel(tr("保存类型:"), this);
    m_pTypeLabel->setFixedWidth(70);
    m_pTypeLabel->setBackgroundOrigin(ParentOrigin);
    m_pTypeLabel->setBackgroundPixmap(back);

    m_pTypeBox = new MyComboBox(this);
    m_pTypeBox->setFixedSize(180, 27);
    for (int i = 0; i < 3; i++) {
        QString text(TextName[i]);
        m_pTypeBox->insertItem(text);
    }
    if ("BMP" == m_format)
        m_pTypeBox->setCurrentItem(0);
    else if ("PNG" == m_format)
        m_pTypeBox->setCurrentItem(1);
    else if ("JPG" == m_format || "JPEG" == m_format)
        m_pTypeBox->setCurrentItem(2);
    else
        m_pTypeBox->setCurrentItem(0);

    m_pEnterBtn = new QPushButton(tr("确定"), this, "EnterBtn");
    m_pEnterBtn->setFixedSize(50, 21);
    m_pEnterBtn->setFont(QFont("noah", 14, 50));
    m_pEnterBtn->setBackgroundPixmap(*m_pEnterBtn->parentWidget()->backgroundPixmap());
    m_pEnterBtn->setBackgroundOrigin(ParentOrigin);

    m_pCancelBtn = new QPushButton(tr("取消"), this, "CancelBtn");
    m_pCancelBtn->setFixedSize(50, 21);
    m_pCancelBtn->setFont(QFont("noah", 14, 50));
    m_pCancelBtn->setBackgroundPixmap(*m_pCancelBtn->parentWidget()->backgroundPixmap());
    m_pCancelBtn->setBackgroundOrigin(ParentOrigin);

    QHBoxLayout* layout = new QHBoxLayout();
    layout->addSpacing(10);
    layout->addWidget(m_pNameLabel);
    layout->addWidget(m_pLineEdit);
    layout->addSpacing(5);
    layout->addWidget(m_pEnterBtn);
    layout->addSpacing(10);

    QHBoxLayout* layout2 = new QHBoxLayout();
    layout2->addSpacing(5);
    layout2->addWidget(m_pTypeLabel);
    layout2->addWidget(m_pTypeBox);
    layout2->addWidget(m_pCancelBtn);
    layout->addSpacing(10);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->addSpacing(10);
    mainLayout->addLayout(layout);
    mainLayout->addSpacing(5);
    mainLayout->addLayout(layout2);
    mainLayout->addStretch();

    connect(m_pEnterBtn, SIGNAL(clicked()), this, SLOT(enterBtnClicked()));
    connect(m_pCancelBtn, SIGNAL(clicked()), this, SLOT(reject()));
}

QString NK2SaveFileDlg::GetButtonImageSrc(WindowDecorationInterface::Button, int) const
{
    return QString("");
}

void NK2SaveFileDlg::ButtonClicked(WindowDecorationInterface::Button)
{
}

void NK2SaveFileDlg::enterBtnClicked()
{
    QString name = m_pLineEdit->text();
    QRegExp reg("[!*?#,.]");
    bool legal = false;
    if (!(name == "" || name.length() == 0 || name.contains(reg))) {
        if ((int)name.length() > 0) {
            QChar c = name.at(0);
            // a Chinese character, a letter, a digit or an underscore
            if (c.unicode() >= 128 || c == '_' || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'))
                legal = true;
        }
    }
    if (!legal) {
        QMessageBox::information(0, tr("警告"), tr("请输入合法的文件名称!!!"));
        return;
    }
    if (name.find(".") == -1) {
        QString type = m_pTypeBox->currentText();
        type.remove(0, 1);
        name += type;
    }
    emit renameFile(name);
    accept();
}

void NK2SaveFileDlg::keyPressEvent(QKeyEvent* e)
{
    switch (e->key()) {
    case Key_Enter:
        enterBtnClicked();
        break;
    case Key_Escape:
        if (isActiveWindow())
            reject();
        break;
    }
}
