// Dialog: save a file under a name.

#include <iostream>     // vendor: not used

#include <qcombobox.h>
#include <qdir.h>
#include <qimage.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qpixmap.h>
#include <qpushbutton.h>

#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "global.h"
#include "nk2savefiledlg.h"
#include "nmqdialog.h"
#include "qpeapplication.h"
#include "windowdecorationinterface.h"
#include <qpe/noahrootfs.h>

QImage qembed_findImage_utility(const char *name);

void NK2SaveFileDlg::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Qt::Key_Enter)
        enterBtnClicked();
}

void NK2SaveFileDlg::enterBtnClicked()
{
    QString str = m_248->currentText();
    if (str == "" || str.length() == 0) {
        QMessageBox::information(0, tr("警告"), tr("文件名不能为空!"));
    } else {
        m_236 = m_232->currentItem();
        bool legal = false;
        if ((int)str.length() > 0) {
            QChar c = str.at(0);
            // a Chinese character, a letter, a digit or an underscore
            if (c.unicode() >= 128 || c == '_' || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'))
                legal = true;
        }
        if (legal) {
            if (str.right(4).lower() != QString(".dms")) {
                QString ext = m_224->currentText();
                ext.remove(0, 1);
                str += ext;
            }
            if (QFile::exists(QString(PathDirectory[m_236]) + "/" + str)) {
                int n = QMessageBox::warning(this, tr("替换文件"), tr("确实要覆盖同名文\n件:") + str + "?", tr("是(Y)"), tr("否(N)"), QString(0), 1);
                switch (n) {
                case 0:
                    remove(NOAH_PATH_C((QString(PathDirectory[m_236]) + "/" + str).latin1()));
                    break;
                case 1:
                    return;
                }
            }
            m_216 = QString(PathDirectory[m_236]) + "/" + str;
            QDir dir(PathDirectory[m_236]);
            if (!dir.exists())
                dir.mkdir(QString(PathDirectory[m_236]));
            renameFile(str);
            accept();
        } else {
            QMessageBox::information(0, tr("警告"), tr("请输入合法的文件名称!!!"));
        }
    }
}

NK2SaveFileDlg::NK2SaveFileDlg(QString &str, QWidget *parent, const char *name)
    : NMQDialog(parent, name, true, 0, true), m_216(str)
{
    setCaption(tr("保存"));
    setFont(QFont("times", 16, 50));
    clearWFlags(WStyle_Minimize);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    SetCustomButtons(0);
    initUI();
}

void NK2SaveFileDlg::initUI()
{
    QPixmap pixmap;
    pixmap.convertFromImage(qembed_findImage_utility("saveback"));
    setBackgroundPixmap(pixmap);
    setFixedSize(320, 240);
    m_212 = new QLabel(tr("  文件名:"), this);
    m_212->setFixedWidth(70);
    m_212->setBackgroundOrigin(ParentOrigin);
    m_212->setBackgroundPixmap(pixmap);
    m_248 = new QComboBox(true, this);
    m_248->setFixedWidth(180);
    m_248->setFocus();
    m_220 = new QLabel(tr("保存类型:"), this);
    m_220->setFixedWidth(70);
    m_220->setBackgroundOrigin(ParentOrigin);
    m_220->setBackgroundPixmap(pixmap);
    m_224 = new QComboBox(this);
    m_224->setFixedSize(180, 27);
    {
        QString textName(TextName);
        m_224->insertItem(textName);
    }
    m_224->setCurrentItem(0);
    m_228 = new QLabel(tr("  保存在:"), this);
    m_228->setFixedWidth(70);
    m_228->setBackgroundOrigin(ParentOrigin);
    m_228->setBackgroundPixmap(pixmap);
    m_232 = new QComboBox(this);
    m_232->setFixedSize(180, 27);
    QString str9(tr(PathName[0]));
    m_232->insertItem(str9);
    m_232->setCurrentItem(0);
    QString total, avail;
    if (Global::Np1000_getSdSize(total, avail)) {
        str9 = tr(PathName[1]);
        m_232->insertItem(str9);
    }
    m_236 = 0;
    m_240 = new QPushButton(tr("确定"), this, "EnterBtn");
    m_240->setFixedSize(50, 21);
    m_240->setFont(QFont("times", 14, 50));
    m_244 = new QPushButton(tr("取消"), this, "CancelBtn");
    m_244->setFixedSize(50, 21);
    m_244->setFont(QFont("times", 14, 50));
    QHBoxLayout *layout = new QHBoxLayout();
    layout->addSpacing(10);
    layout->addWidget(m_212);
    layout->addWidget(m_248);
    layout->addSpacing(5);
    layout->addWidget(m_240);
    layout->addSpacing(10);
    QHBoxLayout *layout2 = new QHBoxLayout();
    layout2->addSpacing(5);
    layout2->addWidget(m_220);
    layout2->addWidget(m_224);
    layout2->addWidget(m_244);
    layout->addSpacing(10);
    QHBoxLayout *layout3 = new QHBoxLayout();
    layout3->addSpacing(10);
    layout3->addWidget(m_228);
    layout3->addWidget(m_232);
    layout3->addStretch();
    QVBoxLayout *layout4 = new QVBoxLayout(this);
    layout4->addSpacing(10);
    layout4->addLayout(layout);
    layout4->addSpacing(5);
    layout4->addLayout(layout2);
    layout4->addSpacing(5);
    layout4->addLayout(layout3);
    layout4->addStretch();
    connect(m_240, SIGNAL(clicked()), this, SLOT(enterBtnClicked()));
    connect(m_244, SIGNAL(clicked()), this, SLOT(reject()));
    connect(m_232, SIGNAL(activated ( int)), this, SLOT(PathDirChanged(int)));
    PathDirChanged(0);
}

NK2SaveFileDlg::~NK2SaveFileDlg()
{
    Global::hideInputMethod();
    if (m_212)
        delete m_212;
    m_212 = 0;
    if (m_240)
        delete m_240;
    m_240 = 0;
    if (m_244)
        delete m_244;
    m_244 = 0;
}

void NK2SaveFileDlg::PathDirChanged(int n)
{
    initFileNameComboBox(QString(PathDirectory[n]), "*.dms");
}

void NK2SaveFileDlg::initFileNameComboBox(QString path, QString filter)
{
    m_248->clear();
    QDir dir;
    dir.setPath(path);
    if (dir.exists()) {
        QStringList list = dir.entryList(filter, QDir::Files | QDir::NoSymLinks, QDir::Name);
        for (int i = 0; i < (int)list.count(); i++)
            m_248->insertItem(list[i]);
        m_248->setCurrentItem(-1);
    }
}

void MyLineEdit::keyPressEvent(QKeyEvent *e)
{
}

MyLineEdit::MyLineEdit(QString str, QWidget *parent, const char *name)
    : QLineEdit(str, parent, name)
{
}

QString NK2SaveFileDlg::GetButtonImageSrc(WindowDecorationInterface::Button button, int n) const
{
    return QString("");
}

void NK2SaveFileDlg::ButtonClicked(WindowDecorationInterface::Button button)
{
}
