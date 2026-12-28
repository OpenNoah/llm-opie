#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include "nk2renfiledlg.h"

#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <qfile.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpe/qpeapplication.h>

QString g_pPath(getenv("OPIEDIR"));
QString PicPath = g_pPath + "/pics/np1000/shorthand/";
char invalidChar[9] = { '/', '\\', ':', '*', '?', '"', '<', '>', '|' };

NK2RenFileDlg::NK2RenFileDlg(QString &fileName, QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar), m_fileName(fileName)
{
    std::cout << "NK2RenFileDlg::NK2RenFileDlg()!!!" << std::endl;
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    setCaption(tr("保存"));
    qt_vendor_reserved = TRUE;
    setFont(QFont("times", 16));
    clearWFlags(WStyle_ContextHelp | WStyle_Minimize);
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
}

void NK2RenFileDlg::initUI()
{
    NOAH_VIEW_SCALED(this)
    setBackgroundPixmap(QPixmap(PicPath + "save_name.png"));
    m_pLabel = new QLabel(tr("请输入文件名:"), this);
    m_pLabel->setBackgroundOrigin(ParentOrigin);
    m_pLabel->setBackgroundPixmap(QPixmap(PicPath + "save_name.png"));
    m_pLabel->setGeometry(8, 16, 150, 20);
    m_pLineEdit = new QLineEdit(m_fileName, this);
    m_pLineEdit->setMaxLength(12);
    m_pLineEdit->setFrame(FALSE);
    m_pLineEdit->setGeometry(18, 43, 218, 24);
    m_pLineEdit->setSelection(0, m_fileName.length());
    m_pLineEdit->setCursorPosition(m_fileName.length());
    m_pLineEdit->setDefInputMethods(31, 0);
    m_pEnterBtn = new QPushButton(tr("确定"), this, "EnterBtn");
    m_pEnterBtn->setFont(QFont("noah", 12));
    m_pEnterBtn->setGeometry(245, 43, 40, 24);
    connect(m_pEnterBtn, SIGNAL( clicked() ), this, SLOT( enterBtnClicked() ));
    showMaximized();
}

QString NK2RenFileDlg::getFileName() const
{
    return m_pLineEdit->text();
}

bool NK2RenFileDlg::getFileState() const
{
    return m_newFile;
}

void NK2RenFileDlg::enterBtnClicked()
{
    if (m_pLineEdit->text() == "") {
        QString text = tr("文件名不能为空,\n请输入文件名");
        QMessageBox box(tr("提示"), text, QMessageBox::Information, QMessageBox::Yes, 0, 0, this);
        box.setButtonText(QMessageBox::Yes, tr("确定"));
        QTimer::singleShot(2000, &box, SLOT( reject() ));
        box.exec();
    } else {
        QString name = m_pLineEdit->text();
        int i;
        for (i = 0; i < 9; i++)
            if (name.contains(invalidChar[i]) > 0)
                break;
        if (i < 9) {
            QString text = tr("文件名不包含\"\\/:*?\"<>|\"\n字符请从新输入文件名");
            m_pLineEdit->clear();
            QMessageBox box(tr("提示"), text, QMessageBox::Information, QMessageBox::Yes, 0, 0, this);
            box.setButtonText(QMessageBox::Yes, tr("确定"));
            QTimer::singleShot(2000, &box, SLOT( reject() ));
            box.exec();
        } else
            judgeFileName();
    }
}

void NK2RenFileDlg::judgeFileName()
{
    QString name = getFileName() + ".shd";
    printf("file name is %s\n", qstrdup(QTextCodec::codecForName("gb2312")->fromUnicode(name)));
    if (QFile::exists(name)) {
        QString text = tr("确定要覆盖文件\n") + name + "?";
        QMessageBox box(tr("提示"), text, QMessageBox::Information, QMessageBox::Yes, QMessageBox::No, 0, this);
        box.setButtonText(QMessageBox::Yes, tr("是"));
        box.setButtonText(QMessageBox::No, tr("否"));
        switch (box.exec()) {
        case QMessageBox::Yes:
            m_newFile = false;
            accept();
            break;
        default:
            break;
        }
    } else {
        m_newFile = true;
        accept();
    }
}

void NK2RenFileDlg::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    int key = e->key();
    if (key == Key_Escape)
        close();
    else if (key == Key_Return || key == Key_Enter)
        enterBtnClicked();
    else
        QDialog::keyPressEvent(e);
}
